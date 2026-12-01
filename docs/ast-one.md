# layer 1
>What ast-one does:
    takes a c/c++ file collects the useful information from it using an ast
    & produces a JSON report

>What problem it solves:
    it lets us treat code programmatically, so we can analyze it later
    it goes through the code & collects useful information like functions,
    variables, classes, structs, enums, namespaces, source location, & compiler diagnostics, in one structured output

>What it doesn't do *yet*:
    It only analyzes one translation unit at a time, does not build a project-wide index, does not perform cross-translation-unit analysis, and does not compile the source into an executable or run the program. It also only collects the declaration types that have been implemented in the AST collector.

# layer 2
Input: The user provides one source file, along with optional compiler arguments, a build directory, or a JSON output path

Argument parsing: parseArguments() reads the command-line arguments, validates them, and stores the settings in Options

Language detection and compiler configuration: The application determines whether the file is C or C++ and prepares the appropriate compiler arguments, unless the user provides their own or supplies a compilation database

Clang setup: The application creates a CompilationDatabase and passes the selected source file to ClangTool

AST construction: Clang parses the source file and creates an Abstract Syntax Tree (AST)

AST collection: AnalysisAction, AnalysisConsumer, and AstCollector work together to traverse the AST and collect declarations

Diagnostic collection: CollectingDiagnosticConsumer captures compiler messages, including warnings and errors

Result generation: The collected information is stored in AnalysisResult

JSON output: makeOutput() organizes the results into a JSON object, and writeJson() prints it to the terminal or saves it to a file

# layer 3
## 1-33: Dependencies and included libraries

We use Clang and LLVM instead of building our own C/C++ parser because parsing these languages requires handling complex language rules, syntax, types, declarations, preprocessing, and compiler semantics.

Clang already provides this functionality through its frontend and AST libraries. LLVM provides supporting utilities that Clang uses and that our application also uses directly.

What does each library provide?
Library	Purpose in ast-one
clang/AST/ASTConsumer.h	Provides the ASTConsumer interface used to receive and process a translation unit's AST.
clang/AST/ASTContext.h	Provides access to information about the AST, language settings, and source manager.
clang/AST/Decl.h	Provides declaration classes such as functions, variables, namespaces, and enums.
clang/AST/DeclCXX.h	Provides C++-specific declaration information, including C++ record declarations.
clang/AST/RecursiveASTVisitor.h	Allows us to recursively traverse AST nodes.
clang/Basic/Diagnostic.h	Provides compiler diagnostic information.
clang/Basic/SourceManager.h	Provides source file and location information.
clang/Frontend/ASTConsumers.h	Provides AST consumer-related functionality.
clang/Frontend/CompilerInstance.h	Provides access to the Clang compiler instance.
clang/Frontend/FrontendAction.h	Provides the frontend action interface used to connect our analysis to Clang.
clang/Tooling/CompilationDatabase.h	Allows us to load compiler commands from compile_commands.json.
clang/Tooling/Tooling.h	Provides ClangTool, which runs the analysis on the selected source file.
llvm/ADT/SmallString.h	Provides a small-string utility used when formatting diagnostics.
llvm/ADT/StringRef.h	Provides LLVM's lightweight string reference type.
llvm/Support/CommandLine.h	Provides LLVM command-line utilities; this header is included but its functionality is not directly used in the current implementation.
llvm/Support/FormatVariadic.h	Provides formatting utilities used when generating JSON output.
llvm/Support/JSON.h	Provides JSON objects, arrays, and serialization.
llvm/Support/Path.h	Provides filesystem path utilities.
llvm/Support/raw_ostream.h	Provides LLVM output streams for printing messages and JSON.

The standard C++ headers provide additional functionality:
- <algorithm>: transformations such as converting file extensions to lowercase.
- <cctype>: character operations such as tolower().
- <cstdint>: fixed-width integer types.
- <filesystem>: file and directory operations.
- <fstream>: writing JSON output to files.
- <map>: storing declaration counts.
- <memory>: managing objects through smart pointers.
- <optional>: optional-value support.
- <string>: string handling.
- <system_error>: error-code handling.
- <utility>: utility operations such as moving values.
- <vector>: storing compiler arguments, declarations, and other collections.

## 35-65: Namespaces and data structures

We need a way to organize the application's information and keep different types of data separate.

For example, the options provided by the user should not be mixed with the declarations and diagnostics discovered during analysis.

What does it accept as input?

The structures themselves do not directly accept command-line input. They provide storage for information collected by other parts of the application.

What does it produce as output?

It provides the data structures that the rest of the application reads and modifies.

`namespace {` anonymous namespace restricts the visibility of the functions, classes, and variables inside it to this source file.

This prevents naming conflicts with other source files if the project grows 
( I saw this in a youtube video)

```c
struct Options {
  std::string SourceFile;
  std::string BuildDirectory;
  std::string JsonOutput;
  std::vector<std::string> CompilerArgs;
  bool Help = false;
  bool Version = false;
};
```
Stores the settings provided by the user.
- SourceFile: the source file being analyzed.
- BuildDirectory: the directory containing the compilation database.
- JsonOutput: the destination for the JSON report.
- CompilerArgs: additional Clang compiler arguments.
- Help: whether the user requested help.
- Version: whether the user requested the version.
This structure is populated by parseArguments() and later used by runAnalysis().

```c
struct AnalysisResult {
  std::string Input;
  std::string Language = "unknown";
  bool ASTAvailable = false;
  bool HadError = false;
  std::vector<std::string> ToolMessages;
  llvm::json::Array Declarations;
  llvm::json::Array Diagnostics;
  std::map<std::string, unsigned> Counts;
};
```
Stores everything discovered during the analysis.
- Input: the absolute path of the source file.
- Language: the language being analyzed.
- ASTAvailable: whether Clang successfully provided an AST to the consumer.
- HadError: whether compiler errors or fatal diagnostics occurred.
- ToolMessages: additional messages from the tooling process.
- Declarations: the declarations collected from the AST.
- Diagnostics: compiler messages and their associated information.
- Counts: the number of declarations collected in each category.
This structure is shared between the AST collector, diagnostic consumer, and JSON generation functions.

## 68-144: Command-line interface and validation

The application needs to know which source file to analyze, where to find compiler settings, and where to save its output.

It also needs to prevent invalid or conflicting arguments from being passed into the analysis workflow.

What does it accept as input?

The command-line arguments passed to the program through argc and argv.

Supported options include:
Argument	Purpose
source-file	Required source file to analyze.
-p or --build-path	Directory containing compile_commands.json.
--json	File path where JSON output should be saved.
--help or -h	Displays usage instructions.
--version	Displays the application version.
--	Separates ast-one arguments from Clang compiler arguments.

What functions exist here?

1. printUsage()

Prints the program's usage instructions, available options, and examples.

It is called when the user requests help or when invalid arguments are supplied.

2. parseArguments()

Reads and processes the command-line arguments.

It:
- Stores the source file in Options.
- Detects optional arguments.
- Collects Clang compiler arguments after --.
- Rejects unknown options.
- Ensures exactly one source file is provided.
- Prevents using a compilation database and explicit compiler arguments simultaneously.
- Checks that a source file was supplied unless help or version was requested.
What does it produce as output?

It modifies the Options structure and returns a boolean indicating whether the arguments were successfully parsed.

If parsing fails, it stores an error message in the Error string.

How does it interact with the rest of the application?

main() calls parseArguments() before starting the analysis.

If parsing succeeds, the populated Options structure is passed to runAnalysis().

## 147-160: Language detection and default settings

This section determines the language of the input file and prepares default compiler arguments when the user does not provide their own.

Why does it exist?

Clang needs to know which language standard and language mode to use when parsing a source file.

C and C++ have different syntax and language rules, so the correct mode must be selected.


## 163-207: Source location tracking

This section retrieves and organizes source location information for declarations and compiler diagnostics.

Knowing what a declaration is does not tell us where it came from.

Source locations allow users and other tools to identify exactly where a function, variable, or other declaration appears in the source code.

This is also important for connecting compiler diagnostics to the lines where problems occurred.

What does it accept as input?

A Clang SourceManager and a SourceLocation.

The SourceManager contains information about source files and their locations.

1. basicLocation()

Extracts basic location information.

It retrieves:
- File name.
- Line number.
- Column number.
- File offset.
- Whether the location belongs to the main source file.
It also supports choosing between expansion and spelling locations.

2. sourceLocation()

Builds on basicLocation() and adds both spelling and expansion location information.
- Spelling location: where the original source text was written.
- Expansion location: where the source location appears after macro expansion is taken into account.
This is useful when declarations or diagnostics involve macros.

## 210-323: AST traversal and declaration extraction

This is where ast-one actually examines the AST and collects information about declarations in the source file.

An ASTContext and an AnalysisResult reference.

The ASTContext provides access to the translation unit's AST and source manager.

What class exists here?

```c++
class AstCollector :
    public clang::RecursiveASTVisitor<AstCollector>
```

How does it traverse the AST?

The collect() function starts the traversal:
```c++
void collect() {
  TraverseDecl(Context.getTranslationUnitDecl());
}
```

Visitor function	Declaration collected
VisitFunctionDecl()	Functions
VisitVarDecl()	Variables
VisitParmVarDecl()	Function parameters
VisitCXXRecordDecl()	C++ classes, structs, and unions
VisitRecordDecl()	C structs and unions
VisitNamespaceDecl()	Namespaces
VisitTypedefNameDecl()	Typedefs and type aliases
VisitEnumDecl()	Enums and their enumerators

For each accepted declaration, the collector creates a JSON object containing information such as:
- Declaration kind.
- Name.
- Type, when applicable.
- Source location.
- Enumerators, for enums.
It adds these objects to AnalysisResult.Declarations and updates the appropriate category in AnalysisResult.Counts.

How does it interact with the rest of the application?

AnalysisConsumer creates an AstCollector and calls collect() after receiving the translation unit AST.

The collector then writes its results directly into the shared AnalysisResult.

## 326-362: Clang frontend integration

This section connects ast-one's custom analysis code to Clang's frontend.

It defines how Clang should create the AST consumer and what should happen when a translation unit has been processed.

Clang handles the parsing and AST construction, but we need to tell Clang what to do with the resulting AST.

These classes provide the connection between Clang's frontend and our own AST collection logic.

What does it accept as input?

Clang provides the compiler instance and AST context through its frontend interfaces.

The classes also receive a reference to AnalysisResult, which stores the analysis results.

What classes exist here?

1. AnalysisConsumer

Inherits from clang::ASTConsumer.

Its main responsibility is to receive the completed translation unit AST.

The HandleTranslationUnit() function:
- Marks the AST as available.
- Determines whether the language is C or C++.
- Creates an AstCollector.
- Starts AST traversal.
2. AnalysisAction

Inherits from clang::ASTFrontendAction.

Its responsibility is to create the custom AST consumer through CreateASTConsumer().

Clang uses this action to connect the frontend processing to our analysis.

3. AnalysisActionFactory

Inherits from clang::tooling::FrontendActionFactory.

Its create() function creates an AnalysisAction.

This allows ClangTool to obtain the frontend action it needs to run.

What does it produce as output?

These classes do not directly produce JSON output.

Instead, they make sure Clang invokes our AST collection logic and that the collected information is stored in AnalysisResult.

## 366-428: Diagnostic collection

This section captures and organizes compiler diagnostics produced while Clang analyzes the source file.

When Clang encounters problems or important information during parsing, it produces diagnostics.

We want to capture those messages and include them in the JSON report instead of relying only on terminal output.

What does it accept as input?

Clang provides a diagnostic severity level and a Diagnostic object containing information about the message.

What functions and classes exist here?

1. severityName()

Converts Clang's diagnostic severity levels into readable strings.

Supported levels include:
- Ignored.
- Note.
- Remark.
- Warning.
- Error.
- Fatal.
2. CollectingDiagnosticConsumer

Inherits from clang::DiagnosticConsumer.

Its HandleDiagnostic() function is called when Clang produces a diagnostic.

It:
- Formats the diagnostic message.
- Determines its severity.
- Retrieves its source location when available.
- Stores the diagnostic in AnalysisResult.Diagnostics.
- Marks AnalysisResult.HadError if an error or fatal diagnostic occurs.
- Prints non-ignored diagnostic messages to standard error.

A collection of JSON diagnostic objects containing:
- Severity.
- Message.
- Source location, when available.
- Compiler flag, when available.
It also updates the error state in AnalysisResult.

## 431-479: JSON generation and file writing

This section converts the collected analysis results into JSON and determines where that JSON should be written.

Why does it exist?

The AST collector and diagnostic consumer gather information, but other software needs a structured format to consume those results.

JSON provides a consistent format that can be read by scripts, applications, and other development tools.

What does it accept as input?

makeOutput() accepts:
- An AnalysisResult.
- The Clang tooling exit code.
writeJson() accepts:
- A JSON object.
- An optional output file path.
What functions exist here?

1. makeOutput()

Builds the final JSON object.

It includes:
- Input file.
- Programming language.
- Analysis status.
- Tool exit code.
- AST availability.
- Collected declarations.
- Declaration counts.
- Diagnostics.
- Tool messages, when present.
It also determines the analysis status:
- success: an AST is available and no compiler errors were recorded.
- partial: an AST is available, but compiler errors were recorded.
- error: an AST is not available.
2. writeJson()

Serializes the JSON object using LLVM's JSON utilities.

If no output path is provided, the JSON is printed to standard output.

If an output path is provided, it writes the JSON to that file.

If the output file cannot be opened or written successfully, it prints an error message and returns false.

What does it produce as output?

A formatted JSON report.

## 482-530: Main analysis workflow

It takes the validated user settings, configures Clang, runs the analysis, generates the JSON report, and determines the application's exit code.

What does it accept as input?

A populated Options structure containing:
- Source file.
- Optional build directory.
- Optional JSON output path.
- Optional compiler arguments.
What happens inside this function?
1. The source file path is converted into an absolute path.
2. The application checks that the source file exists and is a regular file.
3. An AnalysisResult is created.
4. If a build directory is supplied, the compilation database is loaded.
5. Otherwise, the application uses explicit compiler arguments or generates default arguments.
6. A ClangTool is created with a source list containing exactly one source file.
7. A CollectingDiagnosticConsumer is created and registered.
8. An AnalysisActionFactory is created.
9. ClangTool runs the analysis.
10. The final results are converted into JSON.
11. The JSON is printed or saved.
12. The function returns an exit code.
What does it produce as output?

A JSON report and an integer exit code.

The current exit code behavior is:
Exit code	Meaning
0	Analysis completed without compiler errors or Clang tool failure.
1	Compiler errors occurred or Clang returned a nonzero status.
2	Invalid input file, compilation database problem, argument-related failure, or JSON output writing failure.

## 535-553: Application entry point

This section contains main(), which is where execution of ast-one begins.

Why does it exist?

Every executable C++ application needs an entry point.

main() is responsible for receiving the command-line arguments and deciding whether to display help, display the version, or start the actual analysis.

What does it accept as input?
- argc: the number of command-line arguments.
- argv: the array containing the actual argument strings.
What does it produce as output?

An integer exit code returned to the operating system.

What happens inside main()?
1. An Options object is created.
2. An error string is created.
3. parseArguments() processes the user's arguments.
4. If parsing fails, the error and usage instructions are printed.
5. If help was requested, usage instructions are displayed.
6. If the version was requested, the application version is displayed.
7. Otherwise, runAnalysis() is called.


# layer 4
## dependencies
CMake 3.20+                 configures & generates the build system
C++17 compiler              compiles the ast-one source code
llvm development packages   Provides LLVM headers, libraries, and CMake configuration.
Clang development package   Provides Clang AST, frontend, and tooling functionality

If the installed LLVM/Clang configuration provides the clang-cpp target, ast-one links against that monolithic Clang library.

Otherwise, it links against individual Clang libraries, including clangTooling, clangFrontend, clangAST, and others.

## testing
What do they verify?

That syntax errors are detected and compiler diagnostics are captured and included in the JSON output.

cmake -S . -B build
cmake --build build

ctest --test-dir build --output-on-failure

python3 tests/test_cli.py --binary build/ast-one

PASS test_valid_c
PASS test_valid_cpp
PASS test_missing_and_present_include
PASS test_invalid_source
PASS test_nonexistent_source
PASS test_compilation_database
6 tests passed

# layer 5
the next thing we'll need to do is load entire directories