#include "clang/AST/ASTConsumer.h"
#include "clang/AST/ASTContext.h"
#include "clang/AST/Decl.h"
#include "clang/AST/DeclCXX.h"
#include "clang/AST/RecursiveASTVisitor.h"
#include "clang/Basic/Diagnostic.h"
#include "clang/Basic/SourceManager.h"
#include "clang/Frontend/ASTConsumers.h"
#include "clang/Frontend/CompilerInstance.h"
#include "clang/Frontend/FrontendAction.h"
#include "clang/Tooling/CompilationDatabase.h"
#include "clang/Tooling/Tooling.h"

#include "llvm/ADT/SmallString.h"
#include "llvm/ADT/StringRef.h"
#include "llvm/Support/CommandLine.h"
#include "llvm/Support/FormatVariadic.h"
#include "llvm/Support/JSON.h"
#include "llvm/Support/Path.h"
#include "llvm/Support/raw_ostream.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

namespace {

namespace fs = std::filesystem;

/*
project comments for first commit
what does it accept as an input:
    C or C++ source file
    explicit clang compiler argument
    an option for json output
    c17 & c++20 by default

what does it produce as an output:
    input source file path
    programming language detected
    analysis status
    AST availability
    
    declarations found, including functions, 
    variables, parameters, classes, structs, 
    unions, enums, namespaces, and typedefs

    declaration counts by category
    source locations (file, line, column, & offset)
    compiler diagnostics, including warnings & err's

does it compile or execute the source program:
    no, it does not compile the source program into an executable 
    or run the program
    it uses clangs tooling libraries to parse the source code & construct an ast
    for static analysis

does it build a project wide index:
    no, not yet, It analyzes only the declarations 
    belonging to the specified source file. 
    Although it can read a compile_commands.json 
    file to obtain compiler settings,
     it does not use that database to index the entire project

Why is it limited to analyzing one translation unit:
    It is limited to one translation unit because the 
    program is specifically designed (soo far)
    as a single-file AST analyzer.

    The code enforces this limitation in several ways:
    - The argument parser requires exactly one source file.
    - It creates a Sources vector containing only the specified source file.
    - It passes that single-file vector to clang::tooling::ClangTool.
    - The AST collector traverses the translation 
    unit using TraverseDecl(Context.getTranslationUnitDecl()).

*/


struct Options {
  std::string SourceFile;
  std::string BuildDirectory;
  std::string JsonOutput;
  std::vector<std::string> CompilerArgs;
  bool Help = false;
  bool Version = false;
};

struct AnalysisResult {
  std::string Input;
  std::string Language = "unknown";
  bool ASTAvailable = false;
  bool HadError = false;
  std::vector<std::string> ToolMessages;
  llvm::json::Array Declarations;
  llvm::json::Array Diagnostics;
  std::map<std::string, unsigned> Counts{
      {"functions", 0}, {"variables", 0}, {"parameters", 0},
      {"classes", 0}, {"structs", 0}, {"unions", 0},
      {"enums", 0}, {"namespaces", 0}, {"typedefs", 0}};
};

void printUsage(llvm::raw_ostream &OS, llvm::StringRef Program) {
  OS << "Usage:\n"
     << "  " << Program << " [options] <source-file> [-- <clang-args...>]\n"
     << "  " << Program << " -p <build-dir> [options] <source-file>\n\n"
     << "Single-file Clang AST analysis. No project index is required.\n\n"
     << "Options:\n"
     << "  -p <dir>          Read compile_commands.json from <dir>\n"
     << "  --json <path>     Write JSON to <path> instead of stdout\n"
     << "  -h, --help        Show this help\n"
     << "  --version         Show version\n\n"
     << "Examples:\n"
     << "  " << Program << " file.c -- -x c -std=c17\n"
     << "  " << Program << " file.cpp -- -x c++ -std=c++20 -Iinclude\n"
     << "  " << Program << " -p build file.cpp\n\n"
     << "Compiler arguments after '--' are Clang flags only; do not include\n"
     << "the compiler executable name or source filename.\n";
}

bool parseArguments(int argc, const char **argv, Options &Opts,
                    std::string &Error) {
  bool InCompilerArgs = false;

  for (int I = 1; I < argc; ++I) {
    const std::string Arg = argv[I];
    if (InCompilerArgs) {
      Opts.CompilerArgs.push_back(Arg);
      continue;
    }

    if (Arg == "--") {
      InCompilerArgs = true;
      continue;
    }
    if (Arg == "-h" || Arg == "--help") {
      Opts.Help = true;
      continue;
    }
    if (Arg == "--version") {
      Opts.Version = true;
      continue;
    }
    if (Arg == "-p" || Arg == "--build-path") {
      if (I + 1 >= argc) {
        Error = Arg + " requires a directory";
        return false;
      }
      Opts.BuildDirectory = argv[++I];
      continue;
    }
    if (Arg == "--json") {
      if (I + 1 >= argc) {
        Error = "--json requires an output path";
        return false;
      }
      Opts.JsonOutput = argv[++I];
      continue;
    }
    if (!Arg.empty() && Arg[0] == '-') {
      Error = "unknown option: " + Arg;
      return false;
    }
    if (!Opts.SourceFile.empty()) {
      Error = "exactly one source file must be supplied";
      return false;
    }
    Opts.SourceFile = Arg;
  }

  if (!Opts.BuildDirectory.empty() && !Opts.CompilerArgs.empty()) {
    Error = "use either -p <build-dir> or explicit compiler arguments after '--', not both";
    return false;
  }
  if (!Opts.Help && !Opts.Version && Opts.SourceFile.empty()) {
    Error = "no source file supplied";
    return false;
  }
  return true;
}

std::string inferLanguageFlag(const std::string &Path) {
  std::string Extension = fs::path(Path).extension().string();
  std::transform(Extension.begin(), Extension.end(), Extension.begin(),
                 [](unsigned char C) { return static_cast<char>(std::tolower(C)); });
  if (Extension == ".c")
    return "c";
  return "c++";
}

std::vector<std::string> defaultCompilerArgs(const std::string &Path) {
  const std::string Language = inferLanguageFlag(Path);
  if (Language == "c")
    return {"-x", "c", "-std=c17"};
  return {"-x", "c++", "-std=c++20"};
}

llvm::json::Object basicLocation(const clang::SourceManager &SM,
                                 clang::SourceLocation Loc,
                                 bool UseExpansion = true) {
  llvm::json::Object Result;
  if (Loc.isInvalid())
    return Result;

  const clang::SourceLocation FileLoc =
      UseExpansion ? SM.getExpansionLoc(Loc) : SM.getSpellingLoc(Loc);
  if (FileLoc.isInvalid())
    return Result;

  const clang::PresumedLoc Presumed = SM.getPresumedLoc(FileLoc);
  std::string File;
  unsigned Line = 0;
  unsigned Column = 0;

  if (Presumed.isValid()) {
    File = Presumed.getFilename();
    Line = Presumed.getLine();
    Column = Presumed.getColumn();
  } else {
    File = SM.getFilename(FileLoc).str();
    const clang::FileID FID = SM.getFileID(FileLoc);
    const unsigned Offset = SM.getFileOffset(FileLoc);
    Line = SM.getLineNumber(FID, Offset);
    Column = SM.getColumnNumber(FID, Offset);
  }

  Result["file"] = File;
  Result["line"] = static_cast<int64_t>(Line);
  Result["column"] = static_cast<int64_t>(Column);
  Result["offset"] = static_cast<int64_t>(SM.getFileOffset(FileLoc));
  Result["is_main_file"] = SM.isWrittenInMainFile(FileLoc);
  return Result;
}

llvm::json::Object sourceLocation(const clang::SourceManager &SM,
                                  clang::SourceLocation Loc) {
  llvm::json::Object Result = basicLocation(SM, Loc);
  if (Loc.isInvalid())
    return Result;
  Result["spelling"] = basicLocation(SM, SM.getSpellingLoc(Loc), false);
  Result["expansion"] = basicLocation(SM, SM.getExpansionLoc(Loc), true);
  return Result;
}

class AstCollector : public clang::RecursiveASTVisitor<AstCollector> {
public:
  AstCollector(clang::ASTContext &Context, AnalysisResult &Result)
      : Context(Context), Result(Result), SM(Context.getSourceManager()) {}

  void collect() { TraverseDecl(Context.getTranslationUnitDecl()); }

  bool VisitFunctionDecl(clang::FunctionDecl *D) {
    if (!include(D) || D->isImplicit())
      return true;
    add("FunctionDecl", D->getQualifiedNameAsString(),
        D->getReturnType().getAsString(), D->getLocation(), "functions");
    return true;
  }

  bool VisitVarDecl(clang::VarDecl *D) {
    if (!include(D) || D->isImplicit() || llvm::isa<clang::ParmVarDecl>(D))
      return true;
    add("VarDecl", D->getQualifiedNameAsString(), D->getType().getAsString(),
        D->getLocation(), "variables");
    return true;
  }

  bool VisitParmVarDecl(clang::ParmVarDecl *D) {
    if (!include(D) || D->isImplicit())
      return true;
    add("ParmVarDecl", D->getNameAsString(), D->getType().getAsString(),
        D->getLocation(), "parameters");
    return true;
  }

  bool VisitCXXRecordDecl(clang::CXXRecordDecl *D) {
    if (!include(D) || D->isImplicit())
      return true;

    const clang::TagTypeKind Tag = D->getTagKind();
    std::string CountKey = "classes";
    if (Tag == clang::TTK_Struct)
      CountKey = "structs";
    else if (Tag == clang::TTK_Union)
      CountKey = "unions";

    add("CXXRecordDecl", D->getQualifiedNameAsString(), "", D->getLocation(),
        CountKey);
    return true;
  }

  bool VisitRecordDecl(clang::RecordDecl *D) {
    if (llvm::isa<clang::CXXRecordDecl>(D) || !include(D) || D->isImplicit())
      return true;

    std::string CountKey = "structs";
    if (D->getTagKind() == clang::TTK_Union)
      CountKey = "unions";
    add("RecordDecl", D->getQualifiedNameAsString(), "", D->getLocation(),
        CountKey);
    return true;
  }

  bool VisitNamespaceDecl(clang::NamespaceDecl *D) {
    if (!include(D) || D->isImplicit())
      return true;
    add("NamespaceDecl", D->getQualifiedNameAsString(), "", D->getLocation(),
        "namespaces");
    return true;
  }

  bool VisitTypedefNameDecl(clang::TypedefNameDecl *D) {
    if (!include(D) || D->isImplicit())
      return true;
    add("TypedefNameDecl", D->getQualifiedNameAsString(),
        D->getUnderlyingType().getAsString(), D->getLocation(), "typedefs");
    return true;
  }

  bool VisitEnumDecl(clang::EnumDecl *D) {
    if (!include(D) || D->isImplicit())
      return true;

    llvm::json::Object Entry;
    Entry["kind"] = "EnumDecl";
    Entry["name"] = D->getQualifiedNameAsString();
    Entry["location"] = sourceLocation(SM, D->getLocation());
    llvm::json::Array Enumerators;
    for (const clang::EnumConstantDecl *Constant : D->enumerators())
      Enumerators.push_back(Constant->getNameAsString());
    Entry["enumerators"] = std::move(Enumerators);
    Result.Declarations.push_back(std::move(Entry));
    ++Result.Counts["enums"];
    return true;
  }

private:
  bool include(const clang::Decl *D) const {
    if (!D || D->getLocation().isInvalid())
      return false;
    return SM.isWrittenInMainFile(SM.getExpansionLoc(D->getLocation()));
  }

  void add(llvm::StringRef Kind, llvm::StringRef Name, llvm::StringRef Type,
           clang::SourceLocation Location, llvm::StringRef CountKey) {
    llvm::json::Object Entry;
    Entry["kind"] = Kind.str();
    Entry["name"] = Name.str();
    if (!Type.empty())
      Entry["type"] = Type.str();
    Entry["location"] = sourceLocation(SM, Location);
    Result.Declarations.push_back(std::move(Entry));
    ++Result.Counts[CountKey.str()];
  }

  clang::ASTContext &Context;
  AnalysisResult &Result;
  const clang::SourceManager &SM;
};

class AnalysisConsumer : public clang::ASTConsumer {
public:
  explicit AnalysisConsumer(AnalysisResult &Result) : Result(Result) {}

  void HandleTranslationUnit(clang::ASTContext &Context) override {
    Result.ASTAvailable = true;
    Result.Language = Context.getLangOpts().CPlusPlus ? "c++" : "c";
    AstCollector Collector(Context, Result);
    Collector.collect();
  }

private:
  AnalysisResult &Result;
};

class AnalysisAction : public clang::ASTFrontendAction {
public:
  explicit AnalysisAction(AnalysisResult &Result) : Result(Result) {}

  std::unique_ptr<clang::ASTConsumer>
  CreateASTConsumer(clang::CompilerInstance &, llvm::StringRef) override {
    return std::make_unique<AnalysisConsumer>(Result);
  }

private:
  AnalysisResult &Result;
};

class AnalysisActionFactory : public clang::tooling::FrontendActionFactory {
public:
  explicit AnalysisActionFactory(AnalysisResult &Result) : Result(Result) {}

  std::unique_ptr<clang::FrontendAction> create() override {
    return std::make_unique<AnalysisAction>(Result);
  }

private:
  AnalysisResult &Result;
};

std::string severityName(clang::DiagnosticsEngine::Level Level) {
  using LevelType = clang::DiagnosticsEngine::Level;
  switch (Level) {
  case LevelType::Ignored:
    return "ignored";
  case LevelType::Note:
    return "note";
  case LevelType::Remark:
    return "remark";
  case LevelType::Warning:
    return "warning";
  case LevelType::Error:
    return "error";
  case LevelType::Fatal:
    return "fatal";
  }
  return "unknown";
}

class CollectingDiagnosticConsumer : public clang::DiagnosticConsumer {
public:
  explicit CollectingDiagnosticConsumer(AnalysisResult &Result)
      : Result(Result) {}

  void HandleDiagnostic(clang::DiagnosticsEngine::Level Level,
                        const clang::Diagnostic &Info) override {
    clang::DiagnosticConsumer::HandleDiagnostic(Level, Info);

    llvm::SmallString<256> Message;
    Info.FormatDiagnostic(Message);
    const std::string Severity = severityName(Level);
    const std::string Text = Message.str().str();

    llvm::json::Object Entry;
    Entry["severity"] = Severity;
    Entry["message"] = Text;
    if (Info.hasSourceManager() && Info.getLocation().isValid())
      Entry["location"] = sourceLocation(Info.getSourceManager(),
                                         Info.getLocation());
    if (!Info.getFlagValue().empty())
      Entry["flag"] = Info.getFlagValue().str();
    Result.Diagnostics.push_back(std::move(Entry));

    if (Level == clang::DiagnosticsEngine::Error ||
        Level == clang::DiagnosticsEngine::Fatal)
      Result.HadError = true;

    if (Level != clang::DiagnosticsEngine::Ignored) {
      if (Info.hasSourceManager() && Info.getLocation().isValid()) {
        const llvm::json::Object Loc =
            basicLocation(Info.getSourceManager(), Info.getLocation());
        const auto File = Loc.getString("file");
        const auto Line = Loc.getInteger("line");
        const auto Column = Loc.getInteger("column");
        if (File && Line && Column)
          llvm::errs() << *File << ':' << *Line << ':' << *Column << ": ";
      }
      llvm::errs() << Severity << ": " << Text << '\n';
    }
  }

private:
  AnalysisResult &Result;
};

llvm::json::Object makeOutput(AnalysisResult &Result, int ToolExitCode) {
  llvm::json::Object Root;
  Root["input"] = Result.Input;
  Root["language"] = Result.Language;

  std::string Status = "error";
  if (Result.ASTAvailable)
    Status = Result.HadError ? "partial" : "success";
  Root["status"] = Status;
  Root["tool_exit_code"] = ToolExitCode;

  llvm::json::Object AST;
  AST["available"] = Result.ASTAvailable;
  AST["declarations"] = std::move(Result.Declarations);
  llvm::json::Object Counts;
  for (const auto &KV : Result.Counts)
    Counts[KV.first] = static_cast<int64_t>(KV.second);
  AST["counts"] = std::move(Counts);
  Root["ast"] = std::move(AST);

  Root["diagnostics"] = std::move(Result.Diagnostics);
  if (!Result.ToolMessages.empty()) {
    llvm::json::Array Messages;
    for (const std::string &Message : Result.ToolMessages)
      Messages.push_back(Message);
    Root["tool_messages"] = std::move(Messages);
  }
  return Root;
}

bool writeJson(llvm::json::Object Root, const std::string &Path) {
  std::string Buffer;
  llvm::raw_string_ostream OS(Buffer);
  OS << llvm::formatv("{0:2}", llvm::json::Value(std::move(Root)));
  OS << '\n';
  OS.flush();

  if (Path.empty()) {
    llvm::outs() << Buffer;
    return true;
  }

  std::ofstream Output(Path, std::ios::binary);
  if (!Output) {
    llvm::errs() << "ast-one: cannot write JSON output: " << Path << '\n';
    return false;
  }
  Output << Buffer;
  return static_cast<bool>(Output);
}

int runAnalysis(const Options &Opts) {
  std::error_code EC;
  const fs::path SourcePath = fs::absolute(Opts.SourceFile, EC);
  if (EC || !fs::exists(SourcePath) || !fs::is_regular_file(SourcePath)) {
    llvm::errs() << "ast-one: source file does not exist or is not a regular file: "
                 << Opts.SourceFile << '\n';
    return 2;
  }

  AnalysisResult Result;
  Result.Input = SourcePath.string();

  std::unique_ptr<clang::tooling::CompilationDatabase> Database;
  std::string DatabaseError;
  if (!Opts.BuildDirectory.empty()) {
    Database = clang::tooling::CompilationDatabase::loadFromDirectory(
        Opts.BuildDirectory, DatabaseError);
    if (!Database) {
      llvm::errs() << "ast-one: cannot load compilation database from '"
                   << Opts.BuildDirectory << "': " << DatabaseError << '\n';
      return 2;
    }
  } else {
    std::vector<std::string> Args = Opts.CompilerArgs;
    if (Args.empty())
      Args = defaultCompilerArgs(Opts.SourceFile);
    Database = std::make_unique<clang::tooling::FixedCompilationDatabase>(
        fs::current_path().string(), Args);
  }

  std::vector<std::string> Sources{SourcePath.string()};
  clang::tooling::ClangTool Tool(*Database, Sources);
  CollectingDiagnosticConsumer DiagnosticConsumer(Result);
  Tool.setDiagnosticConsumer(&DiagnosticConsumer);
  Tool.setPrintErrorMessage(false);

  AnalysisActionFactory Factory(Result);
  const int ToolExitCode = Tool.run(&Factory);

  if (ToolExitCode != 0 && !Result.HadError && Result.ToolMessages.empty())
    Result.ToolMessages.push_back("ClangTool returned a non-zero status");

  llvm::json::Object Output = makeOutput(Result, ToolExitCode);
  if (!writeJson(std::move(Output), Opts.JsonOutput))
    return 2;

  if (Result.HadError || ToolExitCode != 0)
    return 1;
  return 0;
}

} // namespace

int main(int argc, const char **argv) {
  Options Opts;
  std::string Error;
  if (!parseArguments(argc, argv, Opts, Error)) {
    llvm::errs() << "ast-one: " << Error << "\n\n";
    printUsage(llvm::errs(), argv[0]);
    return 2;
  }

  if (Opts.Help) {
    printUsage(llvm::outs(), argv[0]);
    return 0;
  }
  if (Opts.Version) {
    llvm::outs() << "ast-one 0.1.0\n";
    return 0;
  }

  return runAnalysis(Opts);
}
