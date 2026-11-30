**C/C++ STATIC ANALYSIS\
& PROVENANCE EXPLORER**

Sequential implementation blueprint

> 379 implementation checkpoints • build sub-checkpoints • one
> deliverable per checkpoint • reference implementations • novelty
> targets

Prepared from the supplied master checklist\
29 November 2026

# How to use this blueprint

This document keeps the original checklist in its original sequence.
Every original checkbox becomes one implementation checkpoint. Each
checkpoint has concrete build sub-checkpoints, exactly one acceptance
deliverable, reference implementations, and a novelty target.

The deliverable is the exit criterion for that checkbox. A checkpoint is
not complete because code exists; it is complete when the stated
deliverable is produced and its tests pass.

The references are implementation points to inspect, reuse, compare
against, or learn from. "Reference" does not automatically mean "copy
source code." Prefer calling a library/framework API or using a separate
tool when that avoids merging incompatible intermediate representations.

## Novelty scale

  -----------------------------------------------------------------------
  **Level**                           **Meaning**
  ----------------------------------- -----------------------------------
  N0 --- Adopt/reuse                  The core capability is already
                                      implemented by Clang/LLVM or
                                      another established project. Reuse
                                      it; novelty is not expected.

  N1 --- Integration engineering      The algorithm is known. Our work is
                                      a robust adapter, C/C++ model,
                                      source mapping, configuration, test
                                      coverage or product integration.

  N2 --- Domain adaptation / system   A meaningful custom layer combines
  contribution                        existing analyses or improves their
                                      behavior for a defined C/C++
                                      investigation problem. Claim only
                                      what benchmarks demonstrate.

  N3 --- Research candidate           A potentially new
                                      analysis/semantics or evaluation
                                      result. This is a research target,
                                      not a novelty claim; do a prior-art
                                      review and controlled comparison
                                      first.
  -----------------------------------------------------------------------

Important: N3 does not mean the idea is already novel. It means the item
is worth investigating as a possible research contribution. Novelty must
be checked against papers, tools, patents where relevant, and
experimentally compared against existing implementations.

## Architecture guardrails before implementation

-   Keep Clang/LLVM as the compiler-facing foundation: compilation
    commands, AST, types, source locations and LLVM IR.

-   Choose one primary memory/interprocedural engine after a
    compatibility spike: SVF or PhASAR. Do not maintain multiple
    competing points-to engines as equal sources of truth in the initial
    design.

-   Keep the project-owned provenance schema independent of the chosen
    backend. The backend adapter should translate facts; the query layer
    and UI should not depend on SVFIR or PhASAR-specific classes.

-   Use Clang Static Analyzer, Infer, IKOS, CodeQL, Nyx and other tools
    as references, integrations or comparative baselines where
    appropriate---not as a pile of overlapping engines.

-   Keep certainty explicit: must / may / unknown / unresolved. "No flow
    found" must not be presented as "flow proven impossible."

-   Keep analysis semantics separate from visualization. A graph layout
    must never decide whether a data-flow relationship exists.

-   Pin compiler/framework versions, record licenses and dependency
    notices, and make version compatibility a tested deliverable.

## Compatibility spike --- required before choosing the analysis engine

The upstream compatibility picture changes frequently. The source
research for this blueprint found SVF documentation advertising LLVM
21/22 support, while LLVM 23.1.6 is the current LLVM release as of 29
November 2026. PhASAR release notes also warn that API/ABI compatibility
is not guaranteed between releases. Therefore, do not commit to a
backend based on feature lists alone.

-   Build the same tiny Clang/LLVM IR fixture with each candidate
    backend using a pinned toolchain.

-   Run the five representative tests: simple alias, pointer-to-pointer
    store, field-sensitive pointer, cross-function global, and
    function-pointer target.

-   Compare build friction, available facts, analysis output, run time,
    extension APIs, and license constraints.

-   Select one primary backend and document what capabilities remain
    custom work.

> **Gate deliverable: A checked-in backend decision record containing
> exact compiler/framework versions, build logs, benchmark outputs,
> license notes and a chosen integration boundary.**

# Reference implementation catalogue

Each checkpoint cites one or more IDs below. Use the source repository
and version documentation as the ground truth before adding a
dependency. Licenses and supported compiler versions must be rechecked
at the exact version pinned by the project.

R01 Clang LibTooling --- Build standalone tools on Clang AST/frontend
infrastructure.
[https://clang.llvm.org/docs/LibTooling.html]{.underline}

R02 Clang JSON Compilation Database --- Recover the actual compile
command, working directory, and translation-unit input.
[https://clang.llvm.org/docs/JSONCompilationDatabase.html]{.underline}

R03 Clang AST / SourceManager --- AST, types, declarations, macro-aware
source locations.
[https://clang.llvm.org/docs/IntroductionToTheClangAST.html]{.underline}

R04 LLVM Language Reference --- LLVM IR operations, memory operations,
calls, casts, GEP, PHI nodes.
[https://llvm.org/docs/LangRef.html]{.underline}

R05 LLVM MemorySSA --- Memory definitions, uses, phi nodes, and clobber
queries within a function.
[https://llvm.org/docs/MemorySSA.html]{.underline}

R06 LLVM Alias Analysis --- Alias/mod-ref interface and
must/may/no-alias concepts.
[https://llvm.org/docs/AliasAnalysis.html]{.underline}

R07 SVF --- Points-to, field/context sensitivity, memory SSA, call
graph, and value-flow infrastructure; verify LLVM compatibility and GPL
obligations. [https://github.com/SVF-tools/SVF]{.underline}

R08 PhASAR --- LLVM-based C++ framework for custom interprocedural
data-flow analyses, IFDS/IDE, call graphs, and points-to information;
pin versions and verify current LLVM support.
[https://github.com/secure-software-engineering/phasar]{.underline}

R09 Clang Static Analyzer --- Path-sensitive symbolic execution, checker
APIs, CTU and taint-related analysis.
[https://clang.llvm.org/docs/ClangStaticAnalyzer.html]{.underline}

R10 Clang FlowSensitive Dataflow --- Reusable CFG data-flow framework
for custom lattices and transfer functions.
[https://clang.llvm.org/doxygen/dir_da2f14e2a7f786e7c0c602f23188c367.html]{.underline}

R11 Infer --- Independent C/C++ memory-safety, ownership, lifetime and
taint-analysis reference/baseline.
[https://github.com/facebook/infer]{.underline}

R12 IKOS --- Abstract interpretation and numerical domains for
range/overflow analysis.
[https://github.com/NASA-SW-VnV/ikos]{.underline}

R13 Joern Code Property Graph --- Unified syntax, control-flow and
data-flow graph representation and query-oriented architecture.
[https://docs.joern.io/code-property-graph/]{.underline}

R14 Frama-C Scope --- Definition/use navigation and forward/backward
data-dependency exploration.
[https://www.frama-c.com/fc-plugins/scope.html]{.underline}

R15 Frama-C Dive --- Interactive visualization of value, memory and
dependency information; experimental plugin.
[https://www.frama-c.com/fc-plugins/dive.html]{.underline}

R16 CodeChecker --- Build capture, analyzer orchestration, incremental
analysis, finding storage, triage and reports.
[https://github.com/Ericsson/codechecker]{.underline}

R17 SARIF 2.1.0 --- Standard format for static-analysis findings and
result interchange.
[https://www.oasis-open.org/standard/sarif-v2-1-0/]{.underline}

R18 Cytoscape.js --- Interactive graph rendering, graph traversal,
selection, filtering and layout. [https://js.cytoscape.org/]{.underline}

R19 Monaco Editor --- Source viewer/editor component with syntax
highlighting and location navigation.
[https://github.com/microsoft/monaco-editor]{.underline}

R20 NIST Juliet C/C++ 1.3 --- Large CWE-oriented test corpus; useful for
detector testing, not a complete ground-truth provenance benchmark.
[https://samate.nist.gov/SARD/test-suites/112National]{.underline}

R21 SV-COMP --- Verification benchmark categories including memory
safety, reachability and integer overflow.
[https://sv-comp.sosy-lab.org/]{.underline}

R22 Z3 --- SMT solver for selected path constraints, ranges and
feasibility queries. [https://github.com/Z3Prover/z3]{.underline}

R23 CBMC --- Bounded model checking for independent checks on selected
C/C++ properties. [https://www.cprover.org/cbmc/]{.underline}

R24 KLEE --- Symbolic execution and test generation for supported LLVM
bitcode workflows. [https://klee-se.org/]{.underline}

R25 clangd Indexing --- Cross-file symbol index, references,
declarations, definitions and background indexing.
[https://clangd.llvm.org/design/indexing]{.underline}

R26 LLVM Testing Guide / lit / FileCheck --- Regression test
organization and stable textual output checking.
[https://llvm.org/docs/TestingGuide.html]{.underline}

R27 Nyx repository --- Baseline to compare against; treat published
limitations and implementation as a test target, not unquestioned truth.
[https://github.com/nyx-sec/nyx]{.underline}

R28 Goblint --- Thread-modular C analysis and concurrency-analysis
reference; not a drop-in full C++ engine.
[https://github.com/goblint/analyzer]{.underline}

R29 Cppcheck --- Independent C/C++ static-analysis baseline and
bug-pattern catalogue. [https://github.com/danmar/cppcheck]{.underline}

R30 Clang-Tidy --- Reusable AST-based checks and style/bug/security
checks in the Clang ecosystem.
[https://clang.llvm.org/extra/clang-tidy/]{.underline}

R31 clangd / Language Server Protocol --- IDE/editor integration, symbol
navigation and compiler-context reuse.
[https://clangd.llvm.org/]{.underline}

R32 LLVM Passes --- LLVM pass integration and analyses over LLVM IR.
[https://llvm.org/docs/WritingAnLLVMPass.html]{.underline}

# 1. Project ingestion and C/C++ frontend

18 checkpoints • Original source lines 1--21

## Project loading and compilation context

### **1.001 Load individual C and C++ source files \[N0\]**

*Original checklist line 2*

**BUILD SUB-CHECKPOINTS**

-   Provide a single-file mode that constructs or accepts an explicit
    Clang compile command for that file.

-   Parse through ClangTool and expose AST/diagnostics without requiring
    a project index.

-   Test one C file, one C++ file, missing include paths and an invalid
    source.

> **DELIVERABLE:** A single-file analysis command that emits a parsed
> AST/source-location summary and compiler diagnostics.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **1.002 Load entire project directories \[N0\]**

*Original checklist line 3*

**BUILD SUB-CHECKPOINTS**

-   Discover project roots, compilation databases and supported build
    metadata before falling back to source-file discovery.

-   Build a project manifest separating TUs, headers, generated sources
    and external dependencies.

-   Test a multi-directory project with headers, generated files and
    duplicate build configurations.

> **DELIVERABLE:** A project manifest listing discovered translation
> units, headers, build configurations and per-file parse status.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **1.003 Support compile_commands.json compilation databases \[N0\]**

*Original checklist line 4*

**BUILD SUB-CHECKPOINTS**

-   Use Clang Tooling's CompilationDatabase API to load each command's
    working directory, source file and argument vector.

-   Validate paths, missing files, duplicate commands and multiple
    configurations; retain original and normalized commands.

-   Test generated databases, response files, relative paths and
    malformed entries.

> **DELIVERABLE:** A validated compilation-database loader that produces
> a normalized command manifest and diagnostics for malformed/missing
> entries.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **1.004 Recover actual compiler arguments \[N0\]**

*Original checklist line 5*

**BUILD SUB-CHECKPOINTS**

-   Preserve language mode, target, include order, macros, sysroot,
    forced includes and response-file arguments.

-   Normalize only non-semantic output flags and paths; retain the exact
    effective command for reproducibility.

-   Compare the frontend invocation against a real project build and
    flag unsupported options.

> **DELIVERABLE:** A reproducible compile-command record preserving all
> semantically relevant compiler flags.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **1.005 Handle include directories and header files \[N0\]**

*Original checklist line 6*

**BUILD SUB-CHECKPOINTS**

-   Pass project/system include paths to Clang in original search order
    and distinguish generated, project and system headers.

-   Track header dependencies so header edits invalidate consuming
    translation units.

-   Test nested includes, shadowing, include guards and
    generated/missing headers.

> **DELIVERABLE:** A tested frontend capability for: Handle include
> directories and header files.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **1.006 Handle compiler definitions and conditional compilation \[N0\]**

*Original checklist line 7*

**BUILD SUB-CHECKPOINTS**

-   Run preprocessing with each translation unit's exact macro
    definitions/undefinitions.

-   Keep different build configurations separate rather than merging
    mutually exclusive branches into one program.

-   Test two macro configurations and verify both expansion and spelling
    locations.

> **DELIVERABLE:** A tested frontend capability for: Handle compiler
> definitions and conditional compilation.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **1.007 Support different C and C++ language standards \[N0\]**

*Original checklist line 8*

**BUILD SUB-CHECKPOINTS**

-   Read the effective C/C++ standard mode from each compile command and
    configure Clang accordingly.

-   Record extensions and reject/flag unsupported modes rather than
    silently downgrading.

-   Test standard-specific C and C++ constructs under multiple standard
    versions.

> **DELIVERABLE:** A tested frontend capability for: Support different C
> and C++ language standards.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **1.008 Support common compiler configurations, initially Clang and GCC \[N0\]**

*Original checklist line 9*

**BUILD SUB-CHECKPOINTS**

-   Use Clang as the initial semantic frontend and accept GCC commands
    only where flags/extensions are compatible.

-   Classify GCC-only behavior as translated, unsupported or
    approximate; do not claim full GCC semantic equivalence.

-   Run the same fixture through GCC and Clang and report frontend
    divergences.

> **DELIVERABLE:** A tested frontend capability for: Support common
> compiler configurations, initially Clang and GCC.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **1.009 Identify translation units \[N0\]**

*Original checklist line 10*

**BUILD SUB-CHECKPOINTS**

-   Derive translation units from compile commands, allowing multiple
    commands/configurations for one source file.

-   Assign stable TU IDs from canonical source path plus relevant
    compile configuration.

-   Ensure headers are dependencies/indexed inputs, not automatically
    independent TUs.

> **DELIVERABLE:** A tested frontend capability for: Identify
> translation units.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **1.010 Resolve declarations and definitions \[N0\]**

*Original checklist line 11*

**BUILD SUB-CHECKPOINTS**

-   Use Clang canonical declarations and redeclaration chains to connect
    declarations with their definitions.

-   Record linkage, visibility, namespace and type signatures.

-   Test forward declarations, overloads, inline functions and
    out-of-line definitions.

> **DELIVERABLE:** A tested frontend capability for: Resolve
> declarations and definitions.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **1.011 Resolve functions across source files \[N0\]**

*Original checklist line 12*

**BUILD SUB-CHECKPOINTS**

-   Resolve cross-file functions using canonical
    declarations/definitions and linkage-aware symbol identities.

-   Use clangd-style indexing or a compact project index for references
    and call-site lookup.

-   Test header-declared functions, static/internal linkage and
    duplicate symbols.

> **DELIVERABLE:** A project-ingestion command that discovers and parses
> the requested C/C++ inputs.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **1.012 Resolve types, structures, classes, and enumerations \[N0\]**

*Original checklist line 13*

**BUILD SUB-CHECKPOINTS**

-   Extract canonical QualType/record/enum declarations, field layout
    and inheritance information from Clang ASTContext.

-   Preserve typedef desugaring while retaining source spelling for
    display.

-   Test nested records, classes, enums, inheritance, templates and
    anonymous types.

> **DELIVERABLE:** A tested frontend capability for: Resolve types,
> structures, classes, and enumerations.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **1.013 Understand macros sufficiently to preserve meaningful source locations \[N0\]**

*Original checklist line 14*

**BUILD SUB-CHECKPOINTS**

-   Use Clang Preprocessor callbacks plus SourceManager
    spelling/expansion locations.

-   Keep both macro invocation and macro definition locations attached
    to generated AST nodes.

-   Test nested macros, token-pasting, stringification and generated
    declarations.

> **DELIVERABLE:** A source-map table linking sampled AST/IR nodes to
> original file, line, column and macro expansion context.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **1.014 Handle templates and overloaded functions \[N0\]**

*Original checklist line 15*

**BUILD SUB-CHECKPOINTS**

-   Use Clang semantic AST after overload resolution and template
    instantiation; keep patterns and instantiated specializations
    identifiable.

-   Build stable IDs from canonical declarations and specialized type
    arguments.

-   Test overload sets, dependent calls, explicit specializations and
    multiple instantiations.

> **DELIVERABLE:** A tested frontend capability for: Handle templates
> and overloaded functions.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **1.015 Report compilation and parsing errors clearly \[N0\]**

*Original checklist line 16*

**BUILD SUB-CHECKPOINTS**

-   Capture Clang DiagnosticsEngine messages, severity, source range,
    fix-it hints and fatal/nonfatal state.

-   Associate parse failure with the affected TU and mark downstream
    analyses incomplete instead of dropping the TU silently.

-   Test missing includes, syntax errors, unsupported flags and
    recoverable diagnostics.

> **DELIVERABLE:** A tested frontend capability for: Report compilation
> and parsing errors clearly.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **1.016 Identify unsupported language constructs \[N0\]**

*Original checklist line 17*

**BUILD SUB-CHECKPOINTS**

-   Create a versioned capability matrix for language constructs and
    frontend/backend limitations.

-   Attach unsupported-feature facts to the affected function/TU and
    downstream results.

-   Test each declared unsupported case and ensure it is not reported as
    a proven absence of flow.

> **DELIVERABLE:** A tested frontend capability for: Identify
> unsupported language constructs.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **1.017 Preserve exact source locations for every relevant expression and operation \[N0\]**

*Original checklist line 18*

**BUILD SUB-CHECKPOINTS**

-   Preserve Clang SourceLocation/SourceRange and LLVM debug locations
    from parse through IR and graph extraction.

-   Store file, line, column, macro spelling/expansion and
    generated-source provenance where available.

-   Test macros, templates, headers and optimized/debug IR location
    mapping.

> **DELIVERABLE:** A source-map table linking sampled AST/IR nodes to
> original file, line, column and macro expansion context.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **1.018 Avoid requiring the user to manually specify every source file \[N0\]**

*Original checklist line 19*

**BUILD SUB-CHECKPOINTS**

-   Discover TUs from the compilation database; use a clearly labelled
    fallback discovery mode only when no database exists.

-   Exclude build outputs/vendor directories by configurable rules and
    identify source/header candidates.

-   Produce an ingestion manifest showing included, skipped and failed
    files.

> **DELIVERABLE:** A tested frontend capability for: Avoid requiring the
> user to manually specify every source file.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

# 2. Program representation

16 checkpoints • Original source lines 23--39

## Core program representation

### **2.001 Abstract syntax tree (AST) representation \[N0\]**

*Original checklist line 24*

**BUILD SUB-CHECKPOINTS**

-   Retain Clang AST as the source-level semantic representation and
    extract declarations, expressions, types and stable identities.

-   Keep parent/child and reference relationships needed by downstream
    analyses; avoid serializing irrelevant AST detail.

-   Test declarations, expressions, templates, macros and C++ implicit
    nodes.

> **DELIVERABLE:** A normalized program-representation producer and
> regression fixture for: Abstract syntax tree (AST) representation.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **2.002 Control-flow graph (CFG) for each function \[N0\]**

*Original checklist line 25*

**BUILD SUB-CHECKPOINTS**

-   Use Clang CFG for source-oriented analysis or LLVM CFG after
    lowering; document one canonical CFG contract.

-   Normalize basic blocks, normal/exceptional edges, predicates, loop
    back-edges and reachability.

-   Test branches, switch, loops, early return, exception and
    unreachable blocks.

> **DELIVERABLE:** A normalized program-representation producer and
> regression fixture for: Control-flow graph (CFG) for each function.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **2.003 Static single assignment (SSA) representation \[N0\]**

*Original checklist line 26*

**BUILD SUB-CHECKPOINTS**

-   Generate LLVM IR and consume SSA values/PHI nodes rather than
    implementing SSA construction.

-   Preserve debug/source mapping and distinguish scalar SSA from memory
    operations.

-   Test assignments, branch merges, loop-carried values and
    optimization effects.

> **DELIVERABLE:** A normalized program-representation producer and
> regression fixture for: Static single assignment (SSA) representation.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **2.004 Def-use chains \[N0\]**

*Original checklist line 27*

**BUILD SUB-CHECKPOINTS**

-   Build def-use/use-def facts from LLVM operand/use lists and
    separately model memory definitions through MemorySSA/selected
    memory engine.

-   Record operand index, operation, value identity and program point on
    every relation.

-   Test multiple uses, PHIs, casts, constants and memory-mediated
    values.

> **DELIVERABLE:** A normalized program-representation producer and
> regression fixture for: Def-use chains.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **2.005 Use-def chains \[N0\]**

*Original checklist line 28*

**BUILD SUB-CHECKPOINTS**

-   Build def-use/use-def facts from LLVM operand/use lists and
    separately model memory definitions through MemorySSA/selected
    memory engine.

-   Record operand index, operation, value identity and program point on
    every relation.

-   Test multiple uses, PHIs, casts, constants and memory-mediated
    values.

> **DELIVERABLE:** A normalized program-representation producer and
> regression fixture for: Use-def chains.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **2.006 Function call graph \[N0\]**

*Original checklist line 29*

**BUILD SUB-CHECKPOINTS**

-   Build direct edges from call sites and augment with indirect targets
    from the selected points-to/call-graph engine.

-   Store call-site identity separately from callee identity and
    preserve unresolved target status.

-   Test direct, recursive, virtual and function-pointer calls.

> **DELIVERABLE:** A normalized program-representation producer and
> regression fixture for: Function call graph.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **2.007 Global symbol table \[N0\]**

*Original checklist line 30*

**BUILD SUB-CHECKPOINTS**

-   Use canonical Clang declarations and linkage-aware IDs to index
    globals, functions, types and namespaces.

-   Resolve redeclarations across TUs while retaining
    translation-unit/configuration scope.

-   Test external/internal linkage, duplicate declarations, anonymous
    namespaces and ODR cases.

> **DELIVERABLE:** A normalized program-representation producer and
> regression fixture for: Global symbol table.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **2.008 Variable and parameter identification \[N0\]**

*Original checklist line 31*

**BUILD SUB-CHECKPOINTS**

-   Extract declarations, formal parameters, local variables, fields and
    expression references from Clang AST.

-   Assign stable symbol/value IDs that survive graph serialization and
    link to source ranges.

-   Test shadowed names, references, parameters, captures and fields.

> **DELIVERABLE:** A normalized program-representation producer and
> regression fixture for: Variable and parameter identification.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **2.009 Return-value representation \[N0\]**

*Original checklist line 32*

**BUILD SUB-CHECKPOINTS**

-   Represent each return statement and the function's abstract return
    value, including void, reference and pointer returns.

-   Connect call-result values to the corresponding function summary
    boundary.

-   Test multiple returns, conditional returns, references and
    exceptions.

> **DELIVERABLE:** A normalized program-representation producer and
> regression fixture for: Return-value representation.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **2.010 Expression and operation representation \[N0\]**

*Original checklist line 33*

**BUILD SUB-CHECKPOINTS**

-   Normalize relevant AST/IR expressions into typed operation nodes
    while preserving the original AST kind and opcode.

-   Record operands, result type, implicit conversions and source range.

-   Test arithmetic, casts, calls, memory access, conditional and
    overloaded operators.

> **DELIVERABLE:** A normalized program-representation producer and
> regression fixture for: Expression and operation representation.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **2.011 Type information \[N0\]**

*Original checklist line 34*

**BUILD SUB-CHECKPOINTS**

-   Use Clang canonical type information and retain source spelling,
    qualifiers, width, signedness and record layout.

-   Represent typedefs, templates, enums, pointers, references and
    function types without flattening distinctions needed by analysis.

-   Test type canonicalization and conversion cases.

> **DELIVERABLE:** A normalized program-representation producer and
> regression fixture for: Type information.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **2.012 Source-to-IR location mapping \[N0\]**

*Original checklist line 35*

**BUILD SUB-CHECKPOINTS**

-   Map IR instructions to debug locations and source AST expressions;
    preserve multiple/approximate mappings when optimization changes
    structure.

-   Expose mapping coverage and unmapped-instruction reasons.

-   Test optimized and unoptimized lowering, macros, inlining and
    templates.

> **DELIVERABLE:** A normalized program-representation producer and
> regression fixture for: Source-to-IR location mapping.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **2.013 Cross-file symbol relationships \[N0\]**

*Original checklist line 36*

**BUILD SUB-CHECKPOINTS**

-   Use canonical symbol identities/clangd index records to connect
    declarations, definitions, references and call sites across TUs.

-   Keep build-configuration identity to avoid merging incompatible
    declarations from different builds.

-   Test header/implementation pairs, inline definitions and internal
    linkage.

> **DELIVERABLE:** A normalized program-representation producer and
> regression fixture for: Cross-file symbol relationships.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **2.014 Representation of branches, loops, and merge points \[N0\]**

*Original checklist line 37*

**BUILD SUB-CHECKPOINTS**

-   Represent branch edges, loop back-edges, PHI/merge nodes and
    condition expressions in the normalized CFG/SSA model.

-   Associate each edge with the originating condition and successor
    polarity when recoverable.

-   Test nested loops, short-circuit logic, switches and loop exits.

> **DELIVERABLE:** A normalized program-representation producer and
> regression fixture for: Representation of branches, loops, and merge
> points.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **2.015 Representation of exceptions and exceptional control flow in C++ \[N0\]**

*Original checklist line 38*

**BUILD SUB-CHECKPOINTS**

-   Preserve exceptional CFG edges and LLVM invoke/landing-pad/funclet
    constructs.

-   Represent normal and exceptional exits and cleanup/destructor
    execution during unwinding.

-   Test throw/catch, rethrow, noexcept and RAII cleanup.

> **DELIVERABLE:** A normalized program-representation producer and
> regression fixture for: Representation of exceptions and exceptional
> control flow in C++.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

### **2.016 Representation of function entry and exit points \[N0\]**

*Original checklist line 39*

**BUILD SUB-CHECKPOINTS**

-   Create explicit function-entry, normal-exit and exceptional-exit
    nodes.

-   Attach parameters, return values and summary effects to the function
    boundaries.

-   Test void, multi-return, early-return and throwing functions.

> **DELIVERABLE:** A normalized program-representation producer and
> regression fixture for: Representation of function entry and exit
> points.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N0:** Established compiler/frontend capability. Do not
> reinvent it; integrate Clang/LLVM and focus on faithful source
> mapping.

# 3. Memory model and pointer analysis

44 checkpoints • Original source lines 41--90

## Memory objects

### **3.001 Represent stack-allocated objects \[N1\]**

*Original checklist line 43*

**BUILD SUB-CHECKPOINTS**

-   Create an abstract object for each stack allocation/declaration,
    keyed by function/context and declaration identity; account for
    lifetime scope and address-taken status.

-   Map LLVM alloca/Clang declarations to those objects and link
    loads/stores to their locations.

-   Test locals, arrays, address-taken variables, nested scopes and
    recursion.

> **DELIVERABLE:** A memory-model fact producer for Represent
> stack-allocated objects, with a positive, negative and ambiguous test
> case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.002 Represent heap-allocated objects \[N1\]**

*Original checklist line 44*

**BUILD SUB-CHECKPOINTS**

-   Identify allocator calls and allocation expressions, then create
    allocation-site objects with allocation kind, size expression and
    call context.

-   Model returned pointers and object reuse/summary behavior;
    distinguish allocation-site abstraction from concrete runtime
    allocation identity.

-   Test malloc/new, calloc, realloc, custom allocators and allocation
    inside loops.

> **DELIVERABLE:** A memory-model fact producer for Represent
> heap-allocated objects, with a positive, negative and ambiguous test
> case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.003 Represent global and static objects \[N1\]**

*Original checklist line 45*

**BUILD SUB-CHECKPOINTS**

-   Create stable memory objects for globals, namespace statics,
    function statics and TLS as distinct storage classes.

-   Connect writes and reads across functions and translation units
    using linkage and ODR-aware symbol identity.

-   Test internal/external linkage, function-local statics, TLS and
    conditional definitions.

> **DELIVERABLE:** A memory-model fact producer for Represent global and
> static objects, with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R04 LLVM Language Reference; R05 LLVM MemorySSA; R06
> LLVM Alias Analysis; R07 SVF
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.004 Represent individual structure and class fields \[N1\]**

*Original checklist line 46*

**BUILD SUB-CHECKPOINTS**

-   Represent fields by canonical record type plus field
    identity/offset, and keep nested fields distinct when the backend
    can resolve them.

-   Translate points-to and memory-access results into field-specific
    objects; conservatively merge only when layout/aliasing requires it.

-   Test two independent pointer fields, nested records, inheritance,
    unions and arrays embedded in structs.

> **DELIVERABLE:** A memory-model fact producer for Represent individual
> structure and class fields, with a positive, negative and ambiguous
> test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.005 Represent arrays and array elements \[N1\]**

*Original checklist line 47*

**BUILD SUB-CHECKPOINTS**

-   Represent array storage with element type, extent where known, and
    an abstract index/offset component.

-   Preserve index expressions and distinguish constant-index elements
    from unknown-index summaries when possible.

-   Test fixed arrays, pointer-decayed arrays, multidimensional arrays,
    flexible arrays and dynamic indexing.

> **DELIVERABLE:** A memory-model fact producer for Represent arrays and
> array elements, with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.006 Represent dynamically allocated memory \[N1\]**

*Original checklist line 48*

**BUILD SUB-CHECKPOINTS**

-   Identify allocator calls and allocation expressions, then create
    allocation-site objects with allocation kind, size expression and
    call context.

-   Model returned pointers and object reuse/summary behavior;
    distinguish allocation-site abstraction from concrete runtime
    allocation identity.

-   Test malloc/new, calloc, realloc, custom allocators and allocation
    inside loops.

> **DELIVERABLE:** A memory-model fact producer for Represent
> dynamically allocated memory, with a positive, negative and ambiguous
> test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.007 Represent abstract memory regions \[N1\]**

*Original checklist line 49*

**BUILD SUB-CHECKPOINTS**

-   Define a canonical MemoryObject schema covering allocation site,
    storage class, type/layout, field/offset and context.

-   Specify when distinct concrete locations are merged into one
    abstract region and preserve the merge reason.

-   Test object identity and region merging against aliases, arrays,
    unions and repeated allocations.

> **DELIVERABLE:** A memory-model fact producer for Represent abstract
> memory regions, with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.008 Track memory objects across function boundaries \[N1\]**

*Original checklist line 50*

**BUILD SUB-CHECKPOINTS**

-   Use points-to sets and function summaries to carry abstract object
    identities across arguments, returns, globals and escaped heap
    references.

-   Keep context/configuration identity and uncertainty when a callee
    can modify multiple possible targets.

-   Test caller-to-callee-to-caller object flow, returned pointer,
    global sharing and unknown external call.

> **DELIVERABLE:** A memory-model fact producer for Track memory objects
> across function boundaries, with a positive, negative and ambiguous
> test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.009 Track object offsets and field relationships \[N1\]**

*Original checklist line 51*

**BUILD SUB-CHECKPOINTS**

-   Preserve GEP/offset expressions, element scaling and known constant
    offsets; avoid reducing all pointer arithmetic to a single
    undifferentiated pointer.

-   Represent offset intervals or symbolic offsets and connect
    overlapping ranges conservatively.

-   Test struct-field offsets, array indexing, pointer increments,
    one-past pointers and unknown arithmetic.

> **DELIVERABLE:** A memory-model fact producer for Track object offsets
> and field relationships, with a positive, negative and ambiguous test
> case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.010 Account for unions and overlapping memory representations \[N1\]**

*Original checklist line 52*

**BUILD SUB-CHECKPOINTS**

-   Use Clang record layout and LLVM memory offsets to identify
    overlapping union members and representation reinterpretations.

-   Represent overlap/active-member uncertainty explicitly rather than
    asserting unrelated fields are independent.

-   Test union member writes/reads, nested unions, bitfields and
    type-punning cases.

> **DELIVERABLE:** A memory-model fact producer for Account for unions
> and overlapping memory representations, with a positive, negative and
> ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** Primarily reuse established analysis algorithms;
> novelty is in correct C/C++ integration, explicit semantics and
> reproducible coverage of hard cases.

## Points-to analysis

### **3.011 Determine which abstract objects a pointer may reference \[N1\]**

*Original checklist line 54*

**BUILD SUB-CHECKPOINTS**

-   Run the candidate points-to engine (SVF or PhASAR) on a pinned LLVM
    version and extract object targets with context/field metadata.

-   Normalize targets into project-owned facts with target kind, offset,
    certainty and analysis configuration.

-   Compare target sets on address-taking, heap, field, interprocedural
    and negative alias fixtures.

> **DELIVERABLE:** A memory-model fact producer for Determine which
> abstract objects a pointer may reference, with a positive, negative
> and ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.012 Track address-of operations \[N1\]**

*Original checklist line 55*

**BUILD SUB-CHECKPOINTS**

-   Map address-of expressions to the corresponding abstract storage
    object and preserve the originating declaration/allocation site.

-   Connect the resulting pointer value to all uses and stores through
    the normalized points-to relation.

-   Test local, global, field, array-element and
    temporary/lifetime-sensitive address-taking.

> **DELIVERABLE:** A memory-model fact producer for Track address-of
> operations, with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R04 LLVM Language Reference; R05 LLVM MemorySSA; R06
> LLVM Alias Analysis; R07 SVF
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.013 Track pointer assignments \[N1\]**

*Original checklist line 56*

**BUILD SUB-CHECKPOINTS**

-   Extract pointer definitions and copies from AST/IR and query the
    points-to engine after each relevant assignment or flow point.

-   Preserve assignment versions so later reassignment does not
    retroactively change earlier pointer facts.

-   Test copy chains, reassignment, branch-dependent assignments and
    pointer-to-pointer stores.

> **DELIVERABLE:** A memory-model fact producer for Track pointer
> assignments, with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.014 Track pointer copies \[N1\]**

*Original checklist line 57*

**BUILD SUB-CHECKPOINTS**

-   Extract pointer definitions and copies from AST/IR and query the
    points-to engine after each relevant assignment or flow point.

-   Preserve assignment versions so later reassignment does not
    retroactively change earlier pointer facts.

-   Test copy chains, reassignment, branch-dependent assignments and
    pointer-to-pointer stores.

> **DELIVERABLE:** A memory-model fact producer for Track pointer
> copies, with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.015 Track pointer-to-pointer relationships \[N1\]**

*Original checklist line 58*

**BUILD SUB-CHECKPOINTS**

-   Model the outer pointer's target separately from the pointee value;
    represent dereference-store effects on the pointed-to pointer
    object.

-   Propagate the callee's write effect back to the caller through
    argument points-to sets and function summaries.

-   Test \`T \*\*\`, multiple indirection levels, aliasing outer
    pointers and a negative case where the target object differs.

> **DELIVERABLE:** A memory-model fact producer for Track
> pointer-to-pointer relationships, with a positive, negative and
> ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** Primarily reuse established analysis algorithms;
> novelty is in correct C/C++ integration, explicit semantics and
> reproducible coverage of hard cases.

### **3.016 Track references and aliases \[N1\]**

*Original checklist line 59*

**BUILD SUB-CHECKPOINTS**

-   Consume backend alias queries and preserve the exact lattice result
    (must, may/partial, no-alias, or unknown) rather than converting
    everything to a boolean.

-   Attach the memory locations, program point and assumptions under
    which the alias result was computed.

-   Test same object, disjoint fields, overlapping ranges,
    branch-dependent pointers and unknown external effects.

> **DELIVERABLE:** A memory-model fact producer for Track references and
> aliases, with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.017 Distinguish must-alias from may-alias \[N1\]**

*Original checklist line 60*

**BUILD SUB-CHECKPOINTS**

-   Consume backend alias queries and preserve the exact lattice result
    (must, may/partial, no-alias, or unknown) rather than converting
    everything to a boolean.

-   Attach the memory locations, program point and assumptions under
    which the alias result was computed.

-   Test same object, disjoint fields, overlapping ranges,
    branch-dependent pointers and unknown external effects.

> **DELIVERABLE:** A memory-model fact producer for Distinguish
> must-alias from may-alias, with a positive, negative and ambiguous
> test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** Primarily reuse established analysis algorithms;
> novelty is in correct C/C++ integration, explicit semantics and
> reproducible coverage of hard cases.

### **3.018 Identify when two pointers cannot alias \[N1\]**

*Original checklist line 61*

**BUILD SUB-CHECKPOINTS**

-   Consume backend alias queries and preserve the exact lattice result
    (must, may/partial, no-alias, or unknown) rather than converting
    everything to a boolean.

-   Attach the memory locations, program point and assumptions under
    which the alias result was computed.

-   Test same object, disjoint fields, overlapping ranges,
    branch-dependent pointers and unknown external effects.

> **DELIVERABLE:** A memory-model fact producer for Identify when two
> pointers cannot alias, with a positive, negative and ambiguous test
> case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.019 Track pointers stored inside structures \[N1\]**

*Original checklist line 62*

**BUILD SUB-CHECKPOINTS**

-   Represent fields by canonical record type plus field
    identity/offset, and keep nested fields distinct when the backend
    can resolve them.

-   Translate points-to and memory-access results into field-specific
    objects; conservatively merge only when layout/aliasing requires it.

-   Test two independent pointer fields, nested records, inheritance,
    unions and arrays embedded in structs.

> **DELIVERABLE:** A memory-model fact producer for Track pointers
> stored inside structures, with a positive, negative and ambiguous test
> case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.020 Track pointers loaded from memory \[N1\]**

*Original checklist line 63*

**BUILD SUB-CHECKPOINTS**

-   Represent the pointer value at the storage/call/return boundary and
    connect it to the referenced abstract object rather than only
    connecting variable names.

-   Use function summaries and points-to facts to propagate the
    relationship across the boundary.

-   Add paired positive/negative tests with known targets and unresolved
    targets.

> **DELIVERABLE:** A memory-model fact producer for Track pointers
> loaded from memory, with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.021 Track pointers returned from functions \[N1\]**

*Original checklist line 64*

**BUILD SUB-CHECKPOINTS**

-   Represent the pointer value at the storage/call/return boundary and
    connect it to the referenced abstract object rather than only
    connecting variable names.

-   Use function summaries and points-to facts to propagate the
    relationship across the boundary.

-   Add paired positive/negative tests with known targets and unresolved
    targets.

> **DELIVERABLE:** A memory-model fact producer for Track pointers
> returned from functions, with a positive, negative and ambiguous test
> case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.022 Track pointers passed through function arguments \[N1\]**

*Original checklist line 65*

**BUILD SUB-CHECKPOINTS**

-   Represent the pointer value at the storage/call/return boundary and
    connect it to the referenced abstract object rather than only
    connecting variable names.

-   Use function summaries and points-to facts to propagate the
    relationship across the boundary.

-   Add paired positive/negative tests with known targets and unresolved
    targets.

> **DELIVERABLE:** A memory-model fact producer for Track pointers
> passed through function arguments, with a positive, negative and
> ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.023 Handle pointer arithmetic \[N1\]**

*Original checklist line 66*

**BUILD SUB-CHECKPOINTS**

-   Preserve GEP/offset expressions, element scaling and known constant
    offsets; avoid reducing all pointer arithmetic to a single
    undifferentiated pointer.

-   Represent offset intervals or symbolic offsets and connect
    overlapping ranges conservatively.

-   Test struct-field offsets, array indexing, pointer increments,
    one-past pointers and unknown arithmetic.

> **DELIVERABLE:** A memory-model fact producer for Handle pointer
> arithmetic, with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.024 Handle pointer casts \[N1\]**

*Original checklist line 67*

**BUILD SUB-CHECKPOINTS**

-   Use Clang's canonical type/cast information and LLVM cast operations
    to distinguish representation-preserving casts from pointer
    reinterpretations.

-   Preserve the underlying object relationship while recording
    type/offset changes and loss of precision.

-   Test qualification, void-pointer, base/derived, integer-pointer and
    reinterpret casts separately.

> **DELIVERABLE:** A memory-model fact producer for Handle pointer
> casts, with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.025 Handle arrays and pointers\' overlapping semantics \[N1\]**

*Original checklist line 68*

**BUILD SUB-CHECKPOINTS**

-   Represent array storage with element type, extent where known, and
    an abstract index/offset component.

-   Preserve index expressions and distinguish constant-index elements
    from unknown-index summaries when possible.

-   Test fixed arrays, pointer-decayed arrays, multidimensional arrays,
    flexible arrays and dynamic indexing.

> **DELIVERABLE:** A memory-model fact producer for Handle arrays and
> pointers\' overlapping semantics, with a positive, negative and
> ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** Primarily reuse established analysis algorithms;
> novelty is in correct C/C++ integration, explicit semantics and
> reproducible coverage of hard cases.

## Memory operations

### **3.026 Track memory loads \[N1\]**

*Original checklist line 70*

**BUILD SUB-CHECKPOINTS**

-   Represent each load as a read from one or more candidate
    MemoryObjects at a specific program point.

-   Ask the memory/alias engine for possible reaching definitions or
    clobbers and retain uncertainty when targets overlap.

-   Test read-after-write, may-alias writes, unknown calls and
    field/array loads.

> **DELIVERABLE:** A memory-model fact producer for Track memory loads,
> with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.027 Track memory stores \[N1\]**

*Original checklist line 71*

**BUILD SUB-CHECKPOINTS**

-   Represent each store as a memory definition containing destination
    points-to set, stored value, byte/field range and CFG location.

-   Use alias/MemorySSA information to determine which prior/later reads
    may observe it.

-   Test direct, indirect, may-alias, partial-overlap and
    dead/unobservable stores.

> **DELIVERABLE:** A memory-model fact producer for Track memory stores,
> with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.028 Track indirect writes through pointers \[N1\]**

*Original checklist line 72*

**BUILD SUB-CHECKPOINTS**

-   Represent each store as a memory definition containing destination
    points-to set, stored value, byte/field range and CFG location.

-   Use alias/MemorySSA information to determine which prior/later reads
    may observe it.

-   Test direct, indirect, may-alias, partial-overlap and
    dead/unobservable stores.

> **DELIVERABLE:** A memory-model fact producer for Track indirect
> writes through pointers, with a positive, negative and ambiguous test
> case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.029 Track indirect reads through pointers \[N1\]**

*Original checklist line 73*

**BUILD SUB-CHECKPOINTS**

-   Represent each load as a read from one or more candidate
    MemoryObjects at a specific program point.

-   Ask the memory/alias engine for possible reaching definitions or
    clobbers and retain uncertainty when targets overlap.

-   Test read-after-write, may-alias writes, unknown calls and
    field/array loads.

> **DELIVERABLE:** A memory-model fact producer for Track indirect reads
> through pointers, with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.030 Connect writes to later reads of the same abstract memory \[N1\]**

*Original checklist line 74*

**BUILD SUB-CHECKPOINTS**

-   Represent each load as a read from one or more candidate
    MemoryObjects at a specific program point.

-   Ask the memory/alias engine for possible reaching definitions or
    clobbers and retain uncertainty when targets overlap.

-   Test read-after-write, may-alias writes, unknown calls and
    field/array loads.

> **DELIVERABLE:** A memory-model fact producer for Connect writes to
> later reads of the same abstract memory, with a positive, negative and
> ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.031 Handle strong updates when a target is sufficiently precise \[N1\]**

*Original checklist line 75*

**BUILD SUB-CHECKPOINTS**

-   Define a strong-update precondition: the destination must resolve to
    a unique abstract object/range under the selected abstraction.

-   Perform replacement only when uniqueness and flow conditions are
    proven; otherwise fall back to a weak update.

-   Test unique stack target versus two-target may-points-to set and
    partially overlapping fields.

> **DELIVERABLE:** A memory-model fact producer for Handle strong
> updates when a target is sufficiently precise, with a positive,
> negative and ambiguous test case.
>
> **REFERENCES:** R04 LLVM Language Reference; R05 LLVM MemorySSA; R06
> LLVM Alias Analysis; R07 SVF
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.032 Handle weak updates when multiple possible targets exist \[N1\]**

*Original checklist line 76*

**BUILD SUB-CHECKPOINTS**

-   When multiple objects or ranges may be modified, join the new value
    with prior abstract contents instead of replacing them.

-   Keep the source of uncertainty (alias set, unknown offset, external
    call) attached to the update.

-   Test two-target pointers, unknown array indices and overlapping
    union/byte writes.

> **DELIVERABLE:** A memory-model fact producer for Handle weak updates
> when multiple possible targets exist, with a positive, negative and
> ambiguous test case.
>
> **REFERENCES:** R04 LLVM Language Reference; R05 LLVM MemorySSA; R06
> LLVM Alias Analysis; R07 SVF
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.033 Track memory copying operations \[N1\]**

*Original checklist line 77*

**BUILD SUB-CHECKPOINTS**

-   Represent copy/move operations with source object, destination
    object, byte length and overlap semantics.

-   Use LLVM memory intrinsics plus explicit summaries for
    memcpy/memmove/memset and common wrappers.

-   Test full/partial/overlapping copies, unknown lengths and copy into
    a field/array region.

> **DELIVERABLE:** A memory-model fact producer for Track memory copying
> operations, with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.034 Model memcpy, memmove, and related operations \[N1\]**

*Original checklist line 78*

**BUILD SUB-CHECKPOINTS**

-   Model source and destination pointer arguments plus length;
    propagate only the covered memory range and preserve overlap
    semantics for memmove.

-   Reuse LLVM memory intrinsics where present and add summaries for
    libc variants and wrappers.

-   Test fixed/unknown lengths, partial copies, overlap, zero length and
    tainted size arguments.

> **DELIVERABLE:** A memory-model fact producer for Model memcpy,
> memmove, and related operations, with a positive, negative and
> ambiguous test case.
>
> **REFERENCES:** R04 LLVM Language Reference; R05 LLVM MemorySSA; R06
> LLVM Alias Analysis; R07 SVF
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.035 Track memory effects of user-defined functions \[N1\]**

*Original checklist line 79*

**BUILD SUB-CHECKPOINTS**

-   Infer reads, writes, allocations, frees, escapes and retained
    references from the function body and points-to facts.

-   Summarize effects at parameter, field, global and heap-object
    granularity; preserve may-write uncertainty.

-   Test a pure reader, pointee mutator, global writer, allocator
    wrapper and function with unknown pointer effects.

> **DELIVERABLE:** A memory-model fact producer for Track memory effects
> of user-defined functions, with a positive, negative and ambiguous
> test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

## More advanced memory analysis

### **3.036 Field-sensitive pointer analysis \[N1\]**

*Original checklist line 81*

**BUILD SUB-CHECKPOINTS**

-   Represent fields by canonical record type plus field
    identity/offset, and keep nested fields distinct when the backend
    can resolve them.

-   Translate points-to and memory-access results into field-specific
    objects; conservatively merge only when layout/aliasing requires it.

-   Test two independent pointer fields, nested records, inheritance,
    unions and arrays embedded in structs.

> **DELIVERABLE:** A memory-model fact producer for Field-sensitive
> pointer analysis, with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** Primarily reuse established analysis algorithms;
> novelty is in correct C/C++ integration, explicit semantics and
> reproducible coverage of hard cases.

### **3.037 Context-sensitive pointer analysis \[N1\]**

*Original checklist line 82*

**BUILD SUB-CHECKPOINTS**

-   Choose a context model (call-string depth, object sensitivity, or
    framework-supported context) and expose it as a bounded
    configuration.

-   Measure summary reuse versus context precision; ensure recursion has
    a fixed-point/widening strategy.

-   Compare the same alias/flow fixture at context depths 0, 1 and 2.

> **DELIVERABLE:** A memory-model fact producer for Context-sensitive
> pointer analysis, with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** Primarily reuse established analysis algorithms;
> novelty is in correct C/C++ integration, explicit semantics and
> reproducible coverage of hard cases.

### **3.038 Flow-sensitive pointer analysis \[N1\]**

*Original checklist line 83*

**BUILD SUB-CHECKPOINTS**

-   Preserve program-point-specific updates so assignments and stores
    change the points-to/value state along CFG edges.

-   Use joins at merge blocks and a worklist/fixed-point solver for
    loops.

-   Test pointers assigned differently before and after branches/loops.

> **DELIVERABLE:** A memory-model fact producer for Flow-sensitive
> pointer analysis, with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** Primarily reuse established analysis algorithms;
> novelty is in correct C/C++ integration, explicit semantics and
> reproducible coverage of hard cases.

### **3.039 Heap object abstraction \[N1\]**

*Original checklist line 84*

**BUILD SUB-CHECKPOINTS**

-   Identify allocator calls and allocation expressions, then create
    allocation-site objects with allocation kind, size expression and
    call context.

-   Model returned pointers and object reuse/summary behavior;
    distinguish allocation-site abstraction from concrete runtime
    allocation identity.

-   Test malloc/new, calloc, realloc, custom allocators and allocation
    inside loops.

> **DELIVERABLE:** A memory-model fact producer for Heap object
> abstraction, with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.040 Allocation-site modeling \[N1\]**

*Original checklist line 85*

**BUILD SUB-CHECKPOINTS**

-   Identify allocation APIs/operators and create an allocation event
    with object identity, size, allocator family and source location.

-   Link the returned pointer and later deallocation events through
    points-to/lifetime state.

-   Test malloc/new/new\[\], custom allocator, realloc and allocation
    failure.

> **DELIVERABLE:** A memory-model fact producer for Allocation-site
> modeling, with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.041 Pointer escape analysis \[N1\]**

*Original checklist line 86*

**BUILD SUB-CHECKPOINTS**

-   Mark objects that escape through returns, globals, heap stores,
    captured references or unknown calls.

-   Propagate escaped status through summaries and use it to constrain
    lifetime and stack-object assumptions.

-   Test non-escaping locals, returned addresses, global stores,
    callback captures and unknown external calls.

> **DELIVERABLE:** A memory-model fact producer for Pointer escape
> analysis, with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** Primarily reuse established analysis algorithms;
> novelty is in correct C/C++ integration, explicit semantics and
> reproducible coverage of hard cases.

### **3.042 Object lifetime tracking \[N1\]**

*Original checklist line 87*

**BUILD SUB-CHECKPOINTS**

-   Represent object construction, scope exit, destructor execution,
    move/copy and exception unwinding using Clang AST/CFG semantics.

-   Track object state and aliases across scope boundaries, including
    heap objects and resources owned by wrappers.

-   Test nested scopes, early returns, exceptions, move operations and
    RAII wrappers.

> **DELIVERABLE:** A memory-model fact producer for Object lifetime
> tracking, with a positive, negative and ambiguous test case.
>
> **REFERENCES:** R04 LLVM Language Reference; R05 LLVM MemorySSA; R06
> LLVM Alias Analysis; R07 SVF
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.043 Memory invalidation and deallocation tracking \[N1\]**

*Original checklist line 88*

**BUILD SUB-CHECKPOINTS**

-   Model writes, deallocation, object replacement and lifetime-ending
    operations as invalidating prior memory facts/claims.

-   Use alias and lifetime information to determine which facts become
    stale and which unrelated regions remain valid.

-   Test free-after-alias, realloc, overwrite through alias, scope exit
    and unrelated-object mutation.

> **DELIVERABLE:** A memory-model fact producer for Memory invalidation
> and deallocation tracking, with a positive, negative and ambiguous
> test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **3.044 Support for C++ references, smart pointers, and object ownership patterns \[N1\]**

*Original checklist line 89*

**BUILD SUB-CHECKPOINTS**

-   Model C++ references, unique/shared/weak pointers and selected
    ownership APIs as typed wrapper semantics over underlying memory
    objects.

-   Track construction, copy/move, reset, release, get, lock and
    destruction effects without assuming all user-defined wrappers
    follow standard semantics.

-   Test standard smart pointers plus one custom wrapper and document
    unsupported ownership patterns.

> **DELIVERABLE:** A memory-model fact producer for Support for C++
> references, smart pointers, and object ownership patterns, with a
> positive, negative and ambiguous test case.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

# 4. Value-flow and data provenance engine

43 checkpoints • Original source lines 92--140

## Ordinary propagation

### **4.001 Track variable assignments \[N1\]**

*Original checklist line 94*

**BUILD SUB-CHECKPOINTS**

-   Extract each assignment/initialization as a value-definition edge
    with source/destination identity, operation and location.

-   Preserve versioning at branches and memory writes; distinguish
    scalar SSA copies from copies mediated by memory.

-   Test chained copies, reassignment, branch merges and negative
    unrelated variables.

> **DELIVERABLE:** A provenance edge/query implementation for Track
> variable assignments, validated on a source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.002 Track value copies \[N1\]**

*Original checklist line 95*

**BUILD SUB-CHECKPOINTS**

-   Extract each assignment/initialization as a value-definition edge
    with source/destination identity, operation and location.

-   Preserve versioning at branches and memory writes; distinguish
    scalar SSA copies from copies mediated by memory.

-   Test chained copies, reassignment, branch merges and negative
    unrelated variables.

> **DELIVERABLE:** A provenance edge/query implementation for Track
> value copies, validated on a source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.003 Track initialization \[N1\]**

*Original checklist line 96*

**BUILD SUB-CHECKPOINTS**

-   Track declarations/allocations from their initialization state and
    record whether each field/element receives a value.

-   Join initialization state across branches and model
    constructor/aggregate initialization where applicable.

-   Test zero initialization, partial struct initialization,
    uninitialized locals and constructor paths.

> **DELIVERABLE:** A provenance edge/query implementation for Track
> initialization, validated on a source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.004 Track arithmetic transformations \[N1\]**

*Original checklist line 97*

**BUILD SUB-CHECKPOINTS**

-   Represent arithmetic operands, operator, result type, width and
    signedness from Clang/LLVM IR.

-   Connect input operand provenance to the result and optionally attach
    range/overflow facts from the semantic engine.

-   Test signed/unsigned operations, promotions, shifts, overflow
    boundaries and constant folding.

> **DELIVERABLE:** A provenance edge/query implementation for Track
> arithmetic transformations, validated on a source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.005 Track type conversions \[N1\]**

*Original checklist line 98*

**BUILD SUB-CHECKPOINTS**

-   Record source and destination types, width, signedness and
    conversion kind from Clang AST/IR.

-   Propagate provenance through the conversion while separately
    updating range/representation properties; do not equate conversion
    with sanitization.

-   Test widening, narrowing, signedness changes, float/integer
    conversion and enum conversion.

> **DELIVERABLE:** A provenance edge/query implementation for Track type
> conversions, validated on a source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.006 Track casts \[N1\]**

*Original checklist line 99*

**BUILD SUB-CHECKPOINTS**

-   Use Clang's canonical type/cast information and LLVM cast operations
    to distinguish representation-preserving casts from pointer
    reinterpretations.

-   Preserve the underlying object relationship while recording
    type/offset changes and loss of precision.

-   Test qualification, void-pointer, base/derived, integer-pointer and
    reinterpret casts separately.

> **DELIVERABLE:** A provenance edge/query implementation for Track
> casts, validated on a source-mapped fixture.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.007 Track string operations \[N1\]**

*Original checklist line 100*

**BUILD SUB-CHECKPOINTS**

-   Create summaries for selected string APIs describing source
    arguments, destination, bound/length operands and return values.

-   Track buffer capacity and format-string provenance where the
    required argument/format semantics are known.

-   Test bounded/unbounded functions, truncation, concatenation, format
    argument mismatch and custom wrappers.

> **DELIVERABLE:** A provenance edge/query implementation for Track
> string operations, validated on a source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.008 Track array operations \[N1\]**

*Original checklist line 101*

**BUILD SUB-CHECKPOINTS**

-   Represent array storage with element type, extent where known, and
    an abstract index/offset component.

-   Preserve index expressions and distinguish constant-index elements
    from unknown-index summaries when possible.

-   Test fixed arrays, pointer-decayed arrays, multidimensional arrays,
    flexible arrays and dynamic indexing.

> **DELIVERABLE:** A provenance edge/query implementation for Track
> array operations, validated on a source-mapped fixture.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.009 Track function arguments \[N1\]**

*Original checklist line 102*

**BUILD SUB-CHECKPOINTS**

-   Create an edge from each call-site argument expression to the
    matching formal parameter after overload and default-argument
    resolution.

-   Preserve argument position, implicit conversions, receiver/\`this\`,
    variadic operands and call-site identity.

-   Test overloads, default args, references, pointer args, variadic
    functions and indirect calls.

> **DELIVERABLE:** A provenance edge/query implementation for Track
> function arguments, validated on a source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.010 Track function return values \[N1\]**

*Original checklist line 103*

**BUILD SUB-CHECKPOINTS**

-   Connect each return expression to the function's abstract return
    value and each call result to that summary value.

-   Preserve multiple return paths and reference/pointer return
    semantics, including object lifetimes where relevant.

-   Test scalar, pointer, reference, conditional and multiple-return
    functions.

> **DELIVERABLE:** A provenance edge/query implementation for Track
> function return values, validated on a source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.011 Track conditional expressions \[N1\]**

*Original checklist line 104*

**BUILD SUB-CHECKPOINTS**

-   Represent the condition and both value alternatives of
    ternary/conditional expressions, including C++ overload resolution
    where applicable.

-   Join branch values at the resulting expression while retaining path
    labels if path-sensitive mode is enabled.

-   Test same/different branch values, nested conditionals and
    side-effecting operands.

> **DELIVERABLE:** A provenance edge/query implementation for Track
> conditional expressions, validated on a source-mapped fixture.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.012 Track values stored in structures \[N1\]**

*Original checklist line 105*

**BUILD SUB-CHECKPOINTS**

-   Represent fields by canonical record type plus field
    identity/offset, and keep nested fields distinct when the backend
    can resolve them.

-   Translate points-to and memory-access results into field-specific
    objects; conservatively merge only when layout/aliasing requires it.

-   Test two independent pointer fields, nested records, inheritance,
    unions and arrays embedded in structs.

> **DELIVERABLE:** A provenance edge/query implementation for Track
> values stored in structures, validated on a source-mapped fixture.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.013 Track values retrieved from structures \[N1\]**

*Original checklist line 106*

**BUILD SUB-CHECKPOINTS**

-   Represent fields by canonical record type plus field
    identity/offset, and keep nested fields distinct when the backend
    can resolve them.

-   Translate points-to and memory-access results into field-specific
    objects; conservatively merge only when layout/aliasing requires it.

-   Test two independent pointer fields, nested records, inheritance,
    unions and arrays embedded in structs.

> **DELIVERABLE:** A provenance edge/query implementation for Track
> values retrieved from structures, validated on a source-mapped
> fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

## Memory-mediated propagation

### **4.014 Follow values through pointer writes and reads \[N1\]**

*Original checklist line 108*

**BUILD SUB-CHECKPOINTS**

-   Join pointer store/load facts with the points-to relation for the
    target memory object.

-   Propagate stored values through alias and function boundaries,
    retaining indirectness in the edge evidence.

-   Test direct pointer store/read, double indirection, may-alias and
    unrelated pointer cases.

> **DELIVERABLE:** A provenance edge/query implementation for Follow
> values through pointer writes and reads, validated on a source-mapped
> fixture.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.015 Follow values through pointer-to-pointer assignments \[N1\]**

*Original checklist line 109*

**BUILD SUB-CHECKPOINTS**

-   Join pointer store/load facts with the points-to relation for the
    target memory object.

-   Propagate stored values through alias and function boundaries,
    retaining indirectness in the edge evidence.

-   Test direct pointer store/read, double indirection, may-alias and
    unrelated pointer cases.

> **DELIVERABLE:** A provenance edge/query implementation for Follow
> values through pointer-to-pointer assignments, validated on a
> source-mapped fixture.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.016 Follow values through structure fields \[N1\]**

*Original checklist line 110*

**BUILD SUB-CHECKPOINTS**

-   Use field-sensitive memory object identities to connect writes and
    reads of the same field across aliases.

-   Preserve nested field path and merge only when layout/alias analysis
    requires it.

-   Test sibling fields, nested fields, union overlap and
    pointer-to-field access.

> **DELIVERABLE:** A provenance edge/query implementation for Follow
> values through structure fields, validated on a source-mapped fixture.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.017 Follow values through global memory \[N1\]**

*Original checklist line 111*

**BUILD SUB-CHECKPOINTS**

-   Represent global/static memory as stable program objects and connect
    stores in one function/TU to reads in other functions/TUs.

-   Propagate value provenance through the global object using function
    summaries and alias facts.

-   Test global write/read, conditional overwrite, static-local state
    and unrelated global.

> **DELIVERABLE:** A provenance edge/query implementation for Follow
> values through global memory, validated on a source-mapped fixture.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.018 Follow values through heap objects \[N1\]**

*Original checklist line 112*

**BUILD SUB-CHECKPOINTS**

-   Connect values stored into heap-object fields/elements with later
    reads through aliases and interprocedural summaries.

-   Preserve allocation-site identity, field/offset and possible object
    merging.

-   Test heap field write/read, linked structure traversal, multiple
    allocations and may-alias heap objects.

> **DELIVERABLE:** A provenance edge/query implementation for Follow
> values through heap objects, validated on a source-mapped fixture.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.019 Follow values through arrays \[N1\]**

*Original checklist line 113*

**BUILD SUB-CHECKPOINTS**

-   Connect array element stores to subsequent indexed reads using
    element/index abstractions from the memory model.

-   Track constant indices precisely where possible and join
    unknown-index accesses conservatively.

-   Test same index, different index, dynamic index and multidimensional
    arrays.

> **DELIVERABLE:** A provenance edge/query implementation for Follow
> values through arrays, validated on a source-mapped fixture.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.020 Follow values through memory-copy operations \[N1\]**

*Original checklist line 114*

**BUILD SUB-CHECKPOINTS**

-   Use memory-copy summaries to propagate the copied byte range from
    source objects to destination objects.

-   Retain length and overlap semantics and expose when a copy length is
    unknown.

-   Test full, partial, overlapping and zero-length copy flows.

> **DELIVERABLE:** A provenance edge/query implementation for Follow
> values through memory-copy operations, validated on a source-mapped
> fixture.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.021 Connect a write in one function to a read in another \[N1\]**

*Original checklist line 115*

**BUILD SUB-CHECKPOINTS**

-   Represent each load as a read from one or more candidate
    MemoryObjects at a specific program point.

-   Ask the memory/alias engine for possible reaching definitions or
    clobbers and retain uncertainty when targets overlap.

-   Test read-after-write, may-alias writes, unknown calls and
    field/array loads.

> **DELIVERABLE:** A provenance edge/query implementation for Connect a
> write in one function to a read in another, validated on a
> source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

## Interprocedural analysis

### **4.022 Track argument-to-parameter relationships \[N1\]**

*Original checklist line 117*

**BUILD SUB-CHECKPOINTS**

-   Create an edge from each call-site argument expression to the
    matching formal parameter after overload and default-argument
    resolution.

-   Preserve argument position, implicit conversions, receiver/\`this\`,
    variadic operands and call-site identity.

-   Test overloads, default args, references, pointer args, variadic
    functions and indirect calls.

> **DELIVERABLE:** A provenance edge/query implementation for Track
> argument-to-parameter relationships, validated on a source-mapped
> fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.023 Track function return-value provenance \[N1\]**

*Original checklist line 118*

**BUILD SUB-CHECKPOINTS**

-   Connect each return expression to the function's abstract return
    value and each call result to that summary value.

-   Preserve multiple return paths and reference/pointer return
    semantics, including object lifetimes where relevant.

-   Test scalar, pointer, reference, conditional and multiple-return
    functions.

> **DELIVERABLE:** A provenance edge/query implementation for Track
> function return-value provenance, validated on a source-mapped
> fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.024 Track values through nested calls \[N1\]**

*Original checklist line 119*

**BUILD SUB-CHECKPOINTS**

-   Build a call-site stack or framework context and propagate
    arguments/returns through each resolved call boundary.

-   Memoize summaries by function plus selected context and bound
    recursion with a documented fixed-point strategy.

-   Test two/three-level calls, wrapper functions, recursion and an
    unresolved external call.

> **DELIVERABLE:** A provenance edge/query implementation for Track
> values through nested calls, validated on a source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.025 Track values through recursive functions \[N1\]**

*Original checklist line 120*

**BUILD SUB-CHECKPOINTS**

-   Identify recursive strongly connected components in the call graph
    and analyze component summaries to a fixed point.

-   Use widening/iteration limits and surface non-convergence or budget
    exhaustion in result metadata.

-   Test direct recursion, mutual recursion, base cases and unbounded
    value growth.

> **DELIVERABLE:** A provenance edge/query implementation for Track
> values through recursive functions, validated on a source-mapped
> fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.026 Track values through mutually recursive functions \[N1\]**

*Original checklist line 121*

**BUILD SUB-CHECKPOINTS**

-   Identify recursive strongly connected components in the call graph
    and analyze component summaries to a fixed point.

-   Use widening/iteration limits and surface non-convergence or budget
    exhaustion in result metadata.

-   Test direct recursion, mutual recursion, base cases and unbounded
    value growth.

> **DELIVERABLE:** A provenance edge/query implementation for Track
> values through mutually recursive functions, validated on a
> source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.027 Create function summaries \[N1\]**

*Original checklist line 122*

**BUILD SUB-CHECKPOINTS**

-   Define a summary schema for parameter reads/writes, return
    provenance, global effects, allocations, escapes and unknown
    effects.

-   Generate summaries from function bodies, cache them by
    function/configuration, and allow hand-authored overrides for
    external APIs.

-   Validate inferred summaries against small functions with known
    effects and compare call-site results.

> **DELIVERABLE:** A provenance edge/query implementation for Create
> function summaries, validated on a source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.028 Track memory modifications performed by functions \[N1\]**

*Original checklist line 123*

**BUILD SUB-CHECKPOINTS**

-   Extract the relevant propagation relationship from the chosen
    value-flow engine and retain the operation and call/memory context.

-   Normalize it into a queryable provenance edge with source,
    destination, kind and evidence.

-   Add forward and backward tests that include a negative relationship.

> **DELIVERABLE:** A provenance edge/query implementation for Track
> memory modifications performed by functions, validated on a
> source-mapped fixture.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.029 Track functions that read or modify global variables \[N1\]**

*Original checklist line 124*

**BUILD SUB-CHECKPOINTS**

-   Represent each load as a read from one or more candidate
    MemoryObjects at a specific program point.

-   Ask the memory/alias engine for possible reaching definitions or
    clobbers and retain uncertainty when targets overlap.

-   Test read-after-write, may-alias writes, unknown calls and
    field/array loads.

> **DELIVERABLE:** A provenance edge/query implementation for Track
> functions that read or modify global variables, validated on a
> source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.030 Support configurable context sensitivity \[N1\]**

*Original checklist line 125*

**BUILD SUB-CHECKPOINTS**

-   Expose the resource/precision control as an explicit configuration
    with a default and documented semantics.

-   Instrument solver iterations, graph size, queue depth, wall time and
    peak memory; surface early termination in evidence records.

-   Benchmark small/medium/large fixtures and verify a budget-limited
    run never looks like a complete run.

> **DELIVERABLE:** A provenance edge/query implementation for Support
> configurable context sensitivity, validated on a source-mapped
> fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.031 Resolve indirect function calls \[N1\]**

*Original checklist line 126*

**BUILD SUB-CHECKPOINTS**

-   Extract the relevant propagation relationship from the chosen
    value-flow engine and retain the operation and call/memory context.

-   Normalize it into a queryable provenance edge with source,
    destination, kind and evidence.

-   Add forward and backward tests that include a negative relationship.

> **DELIVERABLE:** A provenance edge/query implementation for Resolve
> indirect function calls, validated on a source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.032 Resolve possible function-pointer targets \[N1\]**

*Original checklist line 127*

**BUILD SUB-CHECKPOINTS**

-   Use points-to/call-graph results to enumerate possible call targets
    at each indirect call site.

-   Represent exact, multiple-possible and unresolved targets
    separately, then connect matching argument/return and memory
    effects.

-   Test a single target, two targets, a null/uninitialized function
    pointer and a target escaping through memory.

> **DELIVERABLE:** A provenance edge/query implementation for Resolve
> possible function-pointer targets, validated on a source-mapped
> fixture.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.033 Handle C++ virtual dispatch \[N1\]**

*Original checklist line 128*

**BUILD SUB-CHECKPOINTS**

-   Use Clang class hierarchy, dynamic type and points-to/call-graph
    facts to enumerate virtual method targets.

-   Represent exact target, possible override set and unresolved
    dispatch separately; connect arguments/returns for each candidate.

-   Test final methods, base pointers, multiple overrides, inheritance
    and unknown dynamic type.

> **DELIVERABLE:** A provenance edge/query implementation for Handle C++
> virtual dispatch, validated on a source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **4.034 Handle callbacks and deferred function execution \[N1\]**

*Original checklist line 129*

**BUILD SUB-CHECKPOINTS**

-   Model registration APIs with argument positions for callback,
    context/user-data and registration lifetime; resolve callback
    targets with the call graph.

-   Create a deferred-execution edge from registration to possible
    invocation and preserve whether invocation is known, possible or
    unresolved.

-   Test callback passed directly, stored then invoked, unregistered
    callback and unknown registration API.

> **DELIVERABLE:** A provenance edge/query implementation for Handle
> callbacks and deferred function execution, validated on a
> source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

## Provenance queries

### **4.035 Forward analysis: where can this value go? \[N2\]**

*Original checklist line 131*

**BUILD SUB-CHECKPOINTS**

-   Start from a selected value node and traverse outgoing normalized
    provenance edges, with configurable depth, function and edge-kind
    filters.

-   Return path explanations, visited-node counts and cut-off reasons;
    avoid presenting bounded traversal as exhaustive whole-program
    reachability.

-   Test straight-line flow, branch alternatives, cycles and a path cut
    off by an unknown call.

> **DELIVERABLE:** A provenance edge/query implementation for Forward
> analysis: where can this value go?, validated on a source-mapped
> fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N2:** The underlying graph algorithms exist; the
> project-specific work is a unified, source-mapped, arbitrary-value
> investigation model.

### **4.036 Backward analysis: where did this value come from? \[N2\]**

*Original checklist line 132*

**BUILD SUB-CHECKPOINTS**

-   Start from the selected use/value and traverse incoming provenance
    and memory-definition edges to candidate origins.

-   Distinguish source expressions, constants, parameters, global state
    and unresolved external origins.

-   Test local definition, function parameter, returned value, global
    read and unknown memory effect.

> **DELIVERABLE:** A provenance edge/query implementation for Backward
> analysis: where did this value come from?, validated on a
> source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N2:** The underlying graph algorithms exist; the
> project-specific work is a unified, source-mapped, arbitrary-value
> investigation model.

### **4.037 Find all possible origins of a value \[N2\]**

*Original checklist line 133*

**BUILD SUB-CHECKPOINTS**

-   Start from the selected use/value and traverse incoming provenance
    and memory-definition edges to candidate origins.

-   Distinguish source expressions, constants, parameters, global state
    and unresolved external origins.

-   Test local definition, function parameter, returned value, global
    read and unknown memory effect.

> **DELIVERABLE:** A provenance edge/query implementation for Find all
> possible origins of a value, validated on a source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N2:** The underlying graph algorithms exist; the
> project-specific work is a unified, source-mapped, arbitrary-value
> investigation model.

### **4.038 Find all possible consumers of a value \[N2\]**

*Original checklist line 134*

**BUILD SUB-CHECKPOINTS**

-   Start from a selected value node and traverse outgoing normalized
    provenance edges, with configurable depth, function and edge-kind
    filters.

-   Return path explanations, visited-node counts and cut-off reasons;
    avoid presenting bounded traversal as exhaustive whole-program
    reachability.

-   Test straight-line flow, branch alternatives, cycles and a path cut
    off by an unknown call.

> **DELIVERABLE:** A provenance edge/query implementation for Find all
> possible consumers of a value, validated on a source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N2:** The underlying graph algorithms exist; the
> project-specific work is a unified, source-mapped, arbitrary-value
> investigation model.

### **4.039 Find all functions influenced by a value \[N2\]**

*Original checklist line 135*

**BUILD SUB-CHECKPOINTS**

-   Start from a selected value node and traverse outgoing normalized
    provenance edges, with configurable depth, function and edge-kind
    filters.

-   Return path explanations, visited-node counts and cut-off reasons;
    avoid presenting bounded traversal as exhaustive whole-program
    reachability.

-   Test straight-line flow, branch alternatives, cycles and a path cut
    off by an unknown call.

> **DELIVERABLE:** A provenance edge/query implementation for Find all
> functions influenced by a value, validated on a source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N2:** The underlying graph algorithms exist; the
> project-specific work is a unified, source-mapped, arbitrary-value
> investigation model.

### **4.040 Find all values influencing a particular operation \[N2\]**

*Original checklist line 136*

**BUILD SUB-CHECKPOINTS**

-   Extract the relevant propagation relationship from the chosen
    value-flow engine and retain the operation and call/memory context.

-   Normalize it into a queryable provenance edge with source,
    destination, kind and evidence.

-   Add forward and backward tests that include a negative relationship.

> **DELIVERABLE:** A provenance edge/query implementation for Find all
> values influencing a particular operation, validated on a
> source-mapped fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N2:** The underlying graph algorithms exist; the
> project-specific work is a unified, source-mapped, arbitrary-value
> investigation model.

### **4.041 Find memory objects influenced by a value \[N2\]**

*Original checklist line 137*

**BUILD SUB-CHECKPOINTS**

-   Start from a selected value node and traverse outgoing normalized
    provenance edges, with configurable depth, function and edge-kind
    filters.

-   Return path explanations, visited-node counts and cut-off reasons;
    avoid presenting bounded traversal as exhaustive whole-program
    reachability.

-   Test straight-line flow, branch alternatives, cycles and a path cut
    off by an unknown call.

> **DELIVERABLE:** A provenance edge/query implementation for Find
> memory objects influenced by a value, validated on a source-mapped
> fixture.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N2:** The underlying graph algorithms exist; the
> project-specific work is a unified, source-mapped, arbitrary-value
> investigation model.

### **4.042 Find all writes that may affect a selected read \[N2\]**

*Original checklist line 138*

**BUILD SUB-CHECKPOINTS**

-   Represent each load as a read from one or more candidate
    MemoryObjects at a specific program point.

-   Ask the memory/alias engine for possible reaching definitions or
    clobbers and retain uncertainty when targets overlap.

-   Test read-after-write, may-alias writes, unknown calls and
    field/array loads.

> **DELIVERABLE:** A provenance edge/query implementation for Find all
> writes that may affect a selected read, validated on a source-mapped
> fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N2:** The underlying graph algorithms exist; the
> project-specific work is a unified, source-mapped, arbitrary-value
> investigation model.

### **4.043 Find paths between two selected program locations \[N2\]**

*Original checklist line 139*

**BUILD SUB-CHECKPOINTS**

-   Implement bounded path enumeration/search over the normalized graph,
    with cycle detection and explicit branch/call context.

-   Return one or more evidence-bearing paths rather than all execution
    traces; expose truncation and alternative targets.

-   Test no-path, unique-path, multiple-path and cyclic graph cases.

> **DELIVERABLE:** A provenance edge/query implementation for Find paths
> between two selected program locations, validated on a source-mapped
> fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph
>
> **NOVELTY --- N2:** The underlying graph algorithms exist; the
> project-specific work is a unified, source-mapped, arbitrary-value
> investigation model.

# 5. Control-flow and semantic analysis

30 checkpoints • Original source lines 142--177

## Control-flow reasoning

### **5.001 Track conditional branches \[N1\]**

*Original checklist line 144*

**BUILD SUB-CHECKPOINTS**

-   Extract branch predicates and true/false successor edges from Clang
    CFG/LLVM CFG.

-   Attach each predicate to the values it reads and to the outgoing CFG
    edges it guards.

-   Test if/else, short-circuit, nested conditions and conditions with
    side effects.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Track conditional
> branches.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **5.002 Track branch conditions \[N1\]**

*Original checklist line 145*

**BUILD SUB-CHECKPOINTS**

-   Extract branch predicates and true/false successor edges from Clang
    CFG/LLVM CFG.

-   Attach each predicate to the values it reads and to the outgoing CFG
    edges it guards.

-   Test if/else, short-circuit, nested conditions and conditions with
    side effects.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Track branch
> conditions.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **5.003 Track loop conditions \[N1\]**

*Original checklist line 146*

**BUILD SUB-CHECKPOINTS**

-   Extract loop header, back-edge, exit edge and controlling predicate
    for while/for/do loops.

-   Record loop-carried state and distinguish zero-iteration from
    one-or-more-iteration paths.

-   Test loop invariants, break/continue, nested loops and loop
    conditions changed inside the body.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Track loop
> conditions.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **5.004 Track control-flow merges \[N1\]**

*Original checklist line 147*

**BUILD SUB-CHECKPOINTS**

-   Use CFG join points and LLVM PHI nodes to identify where
    control-flow alternatives merge.

-   Preserve incoming predecessor identity and value alternatives rather
    than flattening them prematurely.

-   Test diamond CFGs, nested branches, loop headers and exception
    merges.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Track
> control-flow merges.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **5.005 Track path-specific data-flow relationships \[N1\]**

*Original checklist line 148*

**BUILD SUB-CHECKPOINTS**

-   Attach path predicates to data-flow facts where the solver/domain
    can maintain them.

-   Bound path splitting and merge states using documented budgets to
    avoid exponential path growth.

-   Test two branches that assign different values and a branch whose
    paths later reconverge.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Track
> path-specific data-flow relationships.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **5.006 Identify values that are modified differently on separate branches \[N1\]**

*Original checklist line 149*

**BUILD SUB-CHECKPOINTS**

-   Compare the reaching definitions/memory effects on each predecessor
    branch at the merge point.

-   Report branch-conditioned alternatives and distinguish different
    values from equivalent values.

-   Test different assignments, identical assignments, partial field
    writes and branch-dependent aliases.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Identify values
> that are modified differently on separate branches.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **5.007 Track execution conditions associated with a finding \[N1\]**

*Original checklist line 150*

**BUILD SUB-CHECKPOINTS**

-   Store the predicate/path-condition set that guards each finding's
    source-to-sink or access path.

-   Retain only conditions supported by the underlying CFG/solver and
    record when conditions are dropped or widened.

-   Test guarded and unguarded findings, early returns, nested guards
    and analysis-budget truncation.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Track execution
> conditions associated with a finding.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **5.008 Identify certain infeasible paths where supported by the analysis \[N1\]**

*Original checklist line 151*

**BUILD SUB-CHECKPOINTS**

-   Encode supported path predicates into an abstract domain/SMT formula
    and query satisfiability.

-   Emit infeasible only for a proven UNSAT result under recorded
    assumptions; UNKNOWN/timeout remains unresolved.

-   Test contradictory bounds, satisfiable near-miss and unsupported
    predicates.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Identify certain
> infeasible paths where supported by the analysis.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

## Implicit flows

### **5.009 Identify control-dependent assignments \[N1\]**

*Original checklist line 153*

**BUILD SUB-CHECKPOINTS**

-   Compute control dependence using post-dominators/PDG support or an
    existing graph framework.

-   Create a separate implicit-influence edge from the controlling
    predicate to the controlled assignment.

-   Test tainted predicate controlling a constant assignment and a
    non-control-dependent assignment.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Identify
> control-dependent assignments.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **5.010 Track when a condition influences a result \[N1\]**

*Original checklist line 154*

**BUILD SUB-CHECKPOINTS**

-   Trace condition operands to predicates whose outcomes affect
    observable assignments or values.

-   Preserve the dependence as implicit rather than pretending the
    predicate value was copied.

-   Test boolean condition, branch outcome, and branches with identical
    output.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Track when a
> condition influences a result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **5.011 Distinguish explicit from implicit data flows \[N1\]**

*Original checklist line 155*

**BUILD SUB-CHECKPOINTS**

-   Use distinct edge kinds for data-dependence and control-dependence
    in the provenance schema.

-   Provide query options to include explicit-only or
    explicit-plus-implicit flow.

-   Test a mixed path containing both kinds and verify UI/report labels.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Distinguish
> explicit from implicit data flows.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **5.012 Make implicit-flow tracking configurable to manage false positives \[N1\]**

*Original checklist line 156*

**BUILD SUB-CHECKPOINTS**

-   Build control-dependence edges from post-dominators or a PDG/CPG
    representation.

-   Store implicit flow separately and make it opt-in per query to
    manage noise.

-   Test positive and negative control-dependence cases.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Make
> implicit-flow tracking configurable to manage false positives.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

## Value properties

### **5.013 Integer range analysis \[N1\]**

*Original checklist line 158*

**BUILD SUB-CHECKPOINTS**

-   Start with an interval domain carrying integer width and signedness;
    use Clang FlowSensitive or IKOS as a reference/backend.

-   Implement transfer, join and loop widening for arithmetic and branch
    refinements.

-   Test signed/unsigned boundaries, negative values, branch constraints
    and loop widening.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Integer range
> analysis.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **5.014 Lower and upper bound tracking \[N1\]**

*Original checklist line 159*

**BUILD SUB-CHECKPOINTS**

-   Start with an interval domain carrying integer width and signedness;
    use Clang FlowSensitive or IKOS as a reference/backend.

-   Implement transfer, join and loop widening for arithmetic and branch
    refinements.

-   Test signed/unsigned boundaries, negative values, branch constraints
    and loop widening.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Lower and upper
> bound tracking.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **5.015 Nullness analysis \[N1\]**

*Original checklist line 160*

**BUILD SUB-CHECKPOINTS**

-   Track null/non-null/unknown in a CFG data-flow lattice keyed by
    value and memory identity.

-   Refine on comparisons/assertions and invalidate after may-alias
    stores or unknown calls.

-   Test aliases, reassignment, early return and guarded dereference.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Nullness
> analysis.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **5.016 Length tracking \[N1\]**

*Original checklist line 161*

**BUILD SUB-CHECKPOINTS**

-   Associate a buffer/string/object with capacity, logical length and
    unit (bytes, elements or characters).

-   Propagate length facts through selected APIs and arithmetic while
    preserving unknown lengths.

-   Test truncation, off-by-one, encoding/unit mismatches and unknown
    capacity.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Length tracking.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **5.017 Type and representation constraints \[N1\]**

*Original checklist line 162*

**BUILD SUB-CHECKPOINTS**

-   Derive canonical type, qualifiers, widths, signedness and
    representation constraints from Clang.

-   Track conversion/cast steps that preserve, weaken or invalidate the
    property.

-   Test typedefs, integer promotions, signedness changes, enums and
    pointer reinterpretations.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Type and
> representation constraints.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **5.018 Enumeration constraints \[N1\]**

*Original checklist line 163*

**BUILD SUB-CHECKPOINTS**

-   Read enum members and underlying type from Clang and form the
    permitted value set/range.

-   Track assignments/casts and compare value ranges with declared
    enumerators.

-   Test valid enumerators, out-of-range integers, flags-style bitmasks
    and scoped enums.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Enumeration
> constraints.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **5.019 Selected object-state properties \[N1\]**

*Original checklist line 164*

**BUILD SUB-CHECKPOINTS**

-   Define finite abstract states for selected object/resource protocols
    and transitions for known operations.

-   Join states at CFG merges and use summaries for state-changing
    calls.

-   Test valid lifecycle, invalid transition, branch merge and unknown
    operation.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Selected
> object-state properties.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **5.020 Integer overflow and underflow analysis \[N1\]**

*Original checklist line 165*

**BUILD SUB-CHECKPOINTS**

-   Use integer type width/signedness and range facts to model
    arithmetic wrap, undefined behavior or truncation as
    language-appropriate.

-   Connect overflow facts to downstream index, pointer-offset and
    allocation-size operations.

-   Test signed overflow, unsigned wrap, multiplication overflow and
    boundary-safe controls.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Integer overflow
> and underflow analysis.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **5.021 Numeric conversion tracking \[N1\]**

*Original checklist line 166*

**BUILD SUB-CHECKPOINTS**

-   Record conversion source/destination types, width, signedness and
    conversion kind from Clang AST/LLVM IR.

-   Propagate value provenance while updating range/representation
    properties separately.

-   Test widening, narrowing, signedness changes and float/integer
    conversions.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Numeric
> conversion tracking.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

## Validation-to-use reasoning

### **5.022 Identify validation operations \[N3\]**

*Original checklist line 168*

**BUILD SUB-CHECKPOINTS**

-   Define initial validation models for checks such as lower/upper
    bounds, non-null, length and enum membership.

-   Represent each check as a property claim over the exact symbolic
    value and guarded path.

-   Test recognized validation, lookalike condition and validation
    helper wrapper.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Identify
> validation operations.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N3:** Potential differentiator: preserving a validated
> property across aliases, mutations, calls and eventual memory use.
> Prior-art review and measured precision are required before claiming
> novelty.

### **5.023 Determine what property a validation establishes \[N3\]**

*Original checklist line 169*

**BUILD SUB-CHECKPOINTS**

-   Map each validation predicate to a formal property (e.g., \`0 \<=
    index \< length\`) rather than a generic sanitized flag.

-   Record the value identity, path condition, source location and
    assumptions behind the property.

-   Test complete, partial and logically irrelevant checks.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Determine what
> property a validation establishes.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N3:** Potential differentiator: preserving a validated
> property across aliases, mutations, calls and eventual memory use.
> Prior-art review and measured precision are required before claiming
> novelty.

### **5.024 Track the branch protected by the validation \[N3\]**

*Original checklist line 170*

**BUILD SUB-CHECKPOINTS**

-   Associate validation claims with the branch successor on which the
    check holds.

-   Propagate the claim only through control-flow regions dominated by
    the successful validation branch.

-   Test positive branch, negated branch, early-return guard and use
    after branch merge.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Track the branch
> protected by the validation.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N3:** Potential differentiator: preserving a validated
> property across aliases, mutations, calls and eventual memory use.
> Prior-art review and measured precision are required before claiming
> novelty.

### **5.025 Connect validation to eventual use \[N3\]**

*Original checklist line 171*

**BUILD SUB-CHECKPOINTS**

-   Query backward from each sensitive memory use to locate the reaching
    value and its validation history.

-   Match validation and use through SSA/aliases and function/memory
    summaries.

-   Test same value, copied value, alias and unrelated variable cases.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Connect
> validation to eventual use.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N3:** Potential differentiator: preserving a validated
> property across aliases, mutations, calls and eventual memory use.
> Prior-art review and measured precision are required before claiming
> novelty.

### **5.026 Detect modifications after validation \[N3\]**

*Original checklist line 172*

**BUILD SUB-CHECKPOINTS**

-   Define property transfer/invalidation rules for arithmetic, casts,
    stores, alias writes and calls.

-   Invalidate or weaken a claim when an operation can violate it;
    preserve it only when the transfer is proven property-preserving.

-   Test increment-after-check, overwrite-through-alias, narrowing cast
    and safe identity copy.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Detect
> modifications after validation.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N3:** Potential differentiator: preserving a validated
> property across aliases, mutations, calls and eventual memory use.
> Prior-art review and measured precision are required before claiming
> novelty.

### **5.027 Identify when a previously established property no longer holds \[N3\]**

*Original checklist line 173*

**BUILD SUB-CHECKPOINTS**

-   Map each validation predicate to a formal property (e.g., \`0 \<=
    index \< length\`) rather than a generic sanitized flag.

-   Record the value identity, path condition, source location and
    assumptions behind the property.

-   Test complete, partial and logically irrelevant checks.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Identify when a
> previously established property no longer holds.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N3:** Potential differentiator: preserving a validated
> property across aliases, mutations, calls and eventual memory use.
> Prior-art review and measured precision are required before claiming
> novelty.

### **5.028 Identify when validation applies to a different value than the one eventually used \[N3\]**

*Original checklist line 174*

**BUILD SUB-CHECKPOINTS**

-   Track symbolic value identity through SSA versions and memory
    locations rather than matching variable names.

-   Check whether the validated object/value is the same one consumed at
    the sensitive operation.

-   Test shadowed variable, copied variable, pointer alias and unrelated
    variable.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Identify when
> validation applies to a different value than the one eventually used.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N3:** Potential differentiator: preserving a validated
> property across aliases, mutations, calls and eventual memory use.
> Prior-art review and measured precision are required before claiming
> novelty.

### **5.029 Detect missing or incomplete bounds checks \[N3\]**

*Original checklist line 175*

**BUILD SUB-CHECKPOINTS**

-   Define sink-specific preconditions, such as nonnegative index and
    upper bound below object extent.

-   Compare the predicates established on the path with the
    preconditions required by the access.

-   Test lower-bound-only, upper-bound-only, off-by-one and complete
    checks.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Detect missing or
> incomplete bounds checks.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N3:** Potential differentiator: preserving a validated
> property across aliases, mutations, calls and eventual memory use.
> Prior-art review and measured precision are required before claiming
> novelty.

### **5.030 Track whether a value remains within a required range at an array access or memory operation \[N3\]**

*Original checklist line 176*

**BUILD SUB-CHECKPOINTS**

-   Track property facts from validation through CFG, SSA, aliases and
    call summaries.

-   At the sensitive operation, compare preserved facts with the
    operation's required preconditions.

-   Test pass, fail, invalidated and unresolved validation histories.

> **DELIVERABLE:** A semantic-analysis transfer/query with documented
> assumptions and a boundary-condition test suite for: Track whether a
> value remains within a required range at an array access or memory
> operation.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N3:** Potential differentiator: preserving a validated
> property across aliases, mutations, calls and eventual memory use.
> Prior-art review and measured precision are required before claiming
> novelty.

# 6. Function summaries and external API models

25 checkpoints • Original source lines 178--207

## Function summaries

### **6.001 Generate summaries for analyzed functions \[N1\]**

*Original checklist line 181*

**BUILD SUB-CHECKPOINTS**

-   Define a summary record for formal-parameter reads/writes, return
    provenance, global effects, allocations/frees, retained pointers,
    sources/sinks and unknown effects.

-   Infer facts from each function's CFG/IR and points-to results; cache
    by canonical function identity, build configuration and analysis
    settings.

-   Compare inferred summaries with hand-labelled functions and ensure
    call sites consume the summary consistently.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Generate summaries for analyzed functions, plus contract
> tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.002 Track parameters read by a function \[N1\]**

*Original checklist line 182*

**BUILD SUB-CHECKPOINTS**

-   For each formal parameter, record direct reads and reads through
    reachable pointees/fields using alias and memory-use facts.

-   Distinguish value parameters from pointer/reference parameters and
    record the access path/field where a read occurs.

-   Test unused parameter, direct scalar read, pointee read, field read
    and may-alias read.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Track parameters read by a function, plus contract tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.003 Track parameters modified by a function \[N1\]**

*Original checklist line 183*

**BUILD SUB-CHECKPOINTS**

-   Record assignments to the parameter itself separately from writes
    through pointers/references reachable from that parameter.

-   Use points-to/alias results to compute modified object/field sets
    and preserve may-write uncertainty.

-   Test value parameter, pointer pointee, reference parameter, field
    mutation and unknown alias.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Track parameters modified by a function, plus contract
> tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.004 Track values returned by a function \[N1\]**

*Original checklist line 184*

**BUILD SUB-CHECKPOINTS**

-   Summarize return expressions and their provenance from parameters,
    globals, allocations and constants.

-   Record whether returned pointers/references alias input objects,
    globals or newly allocated objects, including escape/lifetime
    constraints.

-   Test scalar return, identity pointer return, new allocation return
    and branch-dependent returns.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Track values returned by a function, plus contract tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.005 Track global memory read by a function \[N1\]**

*Original checklist line 185*

**BUILD SUB-CHECKPOINTS**

-   Collect global/static/TLS objects read directly or through aliases
    by each function.

-   Store linkage-aware object identities in the function summary and
    propagate through callers.

-   Test direct read, pointer-to-global read, conditional read and
    cross-TU global.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Track global memory read by a function, plus contract tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.006 Track global memory modified by a function \[N1\]**

*Original checklist line 186*

**BUILD SUB-CHECKPOINTS**

-   Collect writes to globals/statics/TLS, including indirect writes
    through pointer aliases.

-   Record written fields/ranges and whether the write is definite or
    possible on a path.

-   Test direct, indirect, conditional and unknown-call-mediated global
    writes.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Track global memory modified by a function, plus contract
> tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.007 Track allocations and deallocations \[N1\]**

*Original checklist line 187*

**BUILD SUB-CHECKPOINTS**

-   Summarize allocator/deallocator events, allocator family, size
    expression, returned pointer and target object.

-   Connect returned/consumed pointers to lifetime state and distinguish
    ownership transfer from borrowed use.

-   Test malloc/free, new/delete, realloc, custom allocator and
    mismatched allocator family.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Track allocations and deallocations, plus contract tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.008 Track functions that retain pointers \[N1\]**

*Original checklist line 188*

**BUILD SUB-CHECKPOINTS**

-   Identify parameters whose addresses/values escape into globals, heap
    objects, callback closures or long-lived registries.

-   Summarize retention duration/ownership as known, possible or
    unknown; do not infer retention from a read alone.

-   Test no-retain API, global store, heap store and callback
    registration.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Track functions that retain pointers, plus contract tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.009 Track functions that copy memory \[N1\]**

*Original checklist line 189*

**BUILD SUB-CHECKPOINTS**

-   Represent source pointer, destination pointer, length and returned
    value for copy/move APIs and user wrappers.

-   Propagate memory-range provenance and record overlap/length
    semantics in the summary.

-   Test full copy, partial copy, overlap, zero length and unknown
    length.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Track functions that copy memory, plus contract tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.010 Track functions that validate input \[N1\]**

*Original checklist line 190*

**BUILD SUB-CHECKPOINTS**

-   Allow summaries to establish specific properties over specific
    arguments/return values, not a universal sanitizer bit.

-   Record validation predicate, context, path condition and whether
    output aliases the validated input.

-   Test complete validation, partial validation, wrong-context
    validation and output-copy behavior.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Track functions that validate input, plus contract tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.011 Track functions that propagate data to other operations \[N1\]**

*Original checklist line 191*

**BUILD SUB-CHECKPOINTS**

-   Record source-argument to destination-argument/return/global/memory
    relationships for the function.

-   Support multiple propagation edges and transformation labels, with
    explicit no-propagation only when established.

-   Test pass-through, transform, fan-out, store and conditional
    propagation functions.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Track functions that propagate data to other operations,
> plus contract tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.012 Support manually authored function summaries \[N1\]**

*Original checklist line 192*

**BUILD SUB-CHECKPOINTS**

-   Define a concise declarative summary syntax with function matcher,
    parameter roles, memory effects and return behavior.

-   Add schema validation, source/version metadata and precedence rules
    against inferred summaries.

-   Create hand-authored models for a wrapper and an unavailable
    external library function.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Support manually authored function summaries, plus contract
> tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.013 Support reusable library models \[N2\]**

*Original checklist line 193*

**BUILD SUB-CHECKPOINTS**

-   Build a versioned model registry with namespace/signature matching,
    platform guards and library-version metadata.

-   Allow project-local overrides and reusable model packages while
    surfacing conflicting/ambiguous models.

-   Test model loading, validation, precedence, missing models and
    cross-platform API variants.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Support reusable library models, plus contract tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N2:** The differentiator can be a unified effect-summary
> schema that joins memory effects, value flow and validation
> properties.

### **6.014 Support user-configurable summaries \[N2\]**

*Original checklist line 194*

**BUILD SUB-CHECKPOINTS**

-   Build a versioned model registry with namespace/signature matching,
    platform guards and library-version metadata.

-   Allow project-local overrides and reusable model packages while
    surfacing conflicting/ambiguous models.

-   Test model loading, validation, precedence, missing models and
    cross-platform API variants.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Support user-configurable summaries, plus contract tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N2:** The differentiator can be a unified effect-summary
> schema that joins memory effects, value flow and validation
> properties.

### **6.015 Represent unknown function effects explicitly \[N2\]**

*Original checklist line 195*

**BUILD SUB-CHECKPOINTS**

-   Represent unmodelled calls with conservative
    read/write/escape/return uncertainty over exposed arguments and
    globals.

-   Propagate uncertainty only along affected objects/values and mark
    downstream paths unresolved rather than silently dropping or
    inventing flow.

-   Test unknown call with scalar, pointer, reference, global and
    callback arguments.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Represent unknown function effects explicitly, plus contract
> tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N2:** The differentiator can be a unified effect-summary
> schema that joins memory effects, value flow and validation
> properties.

### **6.016 Report when an unknown function interrupts a flow analysis \[N2\]**

*Original checklist line 196*

**BUILD SUB-CHECKPOINTS**

-   Insert an explicit unknown-call boundary with the unresolved
    arguments, possible memory targets and missing summary ID.

-   Show the analyst which downstream flow questions are blocked and
    which unrelated facts remain usable.

-   Test a path crossing an unmodelled call and a path independent of
    that call.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Report when an unknown function interrupts a flow analysis,
> plus contract tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N2:** The differentiator can be a unified effect-summary
> schema that joins memory effects, value flow and validation
> properties.

## Initial library coverage

### **6.017 C standard library \[N1\]**

*Original checklist line 198*

**BUILD SUB-CHECKPOINTS**

-   Prioritize commonly used memory, string, conversion, allocation, I/O
    and formatting APIs and document exact signatures/semantics.

-   Write summaries for parameter reads/writes, return values, bounds,
    allocations and trust effects only where justified.

-   Add contract tests per API family and pin behavior to the supported
    C library/platform.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: C standard library, plus contract tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.018 POSIX APIs \[N1\]**

*Original checklist line 199*

**BUILD SUB-CHECKPOINTS**

-   Select the POSIX/Linux APIs used by the target codebases and model
    descriptors, buffers, return/error conventions and side effects.

-   Keep syscall and libc-wrapper semantics distinct where behavior
    differs.

-   Test read/write, mmap, ioctl, process and descriptor lifetime
    contracts.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: POSIX APIs, plus contract tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.019 Linux system calls and common system interfaces \[N1\]**

*Original checklist line 200*

**BUILD SUB-CHECKPOINTS**

-   Select the POSIX/Linux APIs used by the target codebases and model
    descriptors, buffers, return/error conventions and side effects.

-   Keep syscall and libc-wrapper semantics distinct where behavior
    differs.

-   Test read/write, mmap, ioctl, process and descriptor lifetime
    contracts.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Linux system calls and common system interfaces, plus
> contract tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.020 File and filesystem APIs \[N1\]**

*Original checklist line 201*

**BUILD SUB-CHECKPOINTS**

-   Model path arguments, descriptors, buffers, flags, file offsets,
    metadata and ownership/close behavior for selected APIs.

-   Add path-property and descriptor-lifetime effects to the summary
    schema.

-   Test open/read/write/close, rename, unlink, directory APIs and error
    paths.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: File and filesystem APIs, plus contract tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.021 Socket and networking APIs \[N1\]**

*Original checklist line 202*

**BUILD SUB-CHECKPOINTS**

-   Model socket descriptors, address structures, buffer arguments, byte
    counts and connection lifecycle for selected APIs.

-   Separate network-origin data from local buffers and preserve
    partial-read/partial-write semantics.

-   Test recv/recvfrom/accept/send and wrapper APIs with partial
    lengths.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Socket and networking APIs, plus contract tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.022 Process creation and execution APIs \[N1\]**

*Original checklist line 203*

**BUILD SUB-CHECKPOINTS**

-   Model command/argv/environment inputs, child-process creation,
    inherited descriptors and return/error behavior.

-   Distinguish shell-string APIs from argv-based APIs and encode their
    different sink semantics.

-   Test system/popen/exec-family variants and safe constant argument
    vectors.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Process creation and execution APIs, plus contract tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.023 Memory allocation APIs \[N1\]**

*Original checklist line 204*

**BUILD SUB-CHECKPOINTS**

-   Model allocator signatures, size expressions, returned object,
    zeroing behavior, failure and matching deallocator family.

-   Support custom allocator models through the same schema.

-   Test malloc/calloc/realloc/free and new/delete wrappers.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Memory allocation APIs, plus contract tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.024 Common C++ standard library operations \[N1\]**

*Original checklist line 205*

**BUILD SUB-CHECKPOINTS**

-   Prioritize string, container, smart-pointer, filesystem, stream,
    span and algorithm operations that affect data/memory provenance.

-   Use type-aware overload/signature matching and model
    iterator/reference invalidation where supported.

-   Test standard-library versions and overloads used by target C++
    projects.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Common C++ standard library operations, plus contract tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **6.025 Common threading and synchronization APIs \[N1\]**

*Original checklist line 206*

**BUILD SUB-CHECKPOINTS**

-   Model thread creation/join, mutex/lock, atomics and task queues only
    for documented synchronization semantics.

-   Represent synchronization effects separately from ordinary data-flow
    propagation.

-   Test thread handoff, lock-protected access, atomic access and
    unknown synchronization wrappers.

> **DELIVERABLE:** A versioned function/API summary entry or inference
> pass for: Common threading and synchronization APIs, plus contract
> tests.
>
> **REFERENCES:** R08 PhASAR; R09 Clang Static Analyzer; R16 CodeChecker
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

# 7. Function-pointer, callback, and asynchronous analysis

16 checkpoints • Original source lines 208--226

## Indirect calls and deferred execution

### **7.001 Identify function-pointer declarations \[N2\]**

*Original checklist line 210*

**BUILD SUB-CHECKPOINTS**

-   Use points-to/call-graph results to enumerate possible call targets
    at each indirect call site.

-   Represent exact, multiple-possible and unresolved targets
    separately, then connect matching argument/return and memory
    effects.

-   Test a single target, two targets, a null/uninitialized function
    pointer and a target escaping through memory.

> **DELIVERABLE:** A callback/capture/indirect-call relation model for:
> Identify function-pointer declarations, demonstrated on a minimal C++
> fixture.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N2:** Callback and lambda mechanisms are known; a
> source-mapped provenance model across deferred boundaries is the
> custom integration target.

### **7.002 Track function-pointer assignments \[N2\]**

*Original checklist line 211*

**BUILD SUB-CHECKPOINTS**

-   Extract pointer definitions and copies from AST/IR and query the
    points-to engine after each relevant assignment or flow point.

-   Preserve assignment versions so later reassignment does not
    retroactively change earlier pointer facts.

-   Test copy chains, reassignment, branch-dependent assignments and
    pointer-to-pointer stores.

> **DELIVERABLE:** A callback/capture/indirect-call relation model for:
> Track function-pointer assignments, demonstrated on a minimal C++
> fixture.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N2:** Callback and lambda mechanisms are known; a
> source-mapped provenance model across deferred boundaries is the
> custom integration target.

### **7.003 Track possible indirect-call targets \[N2\]**

*Original checklist line 212*

**BUILD SUB-CHECKPOINTS**

-   Use points-to/call-graph results to enumerate possible call targets
    at each indirect call site.

-   Represent exact, multiple-possible and unresolved targets
    separately, then connect matching argument/return and memory
    effects.

-   Test a single target, two targets, a null/uninitialized function
    pointer and a target escaping through memory.

> **DELIVERABLE:** A callback/capture/indirect-call relation model for:
> Track possible indirect-call targets, demonstrated on a minimal C++
> fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R03 Clang AST / SourceManager
>
> **NOVELTY --- N2:** Callback and lambda mechanisms are known; a
> source-mapped provenance model across deferred boundaries is the
> custom integration target.

### **7.004 Distinguish known and unresolved targets \[N2\]**

*Original checklist line 213*

**BUILD SUB-CHECKPOINTS**

-   Extract the callback/capture/indirect-call relationship from Clang
    AST plus points-to/call-graph results.

-   Represent registration, capture and possible invocation as separate
    typed relationships.

-   Test known target, multiple targets and unresolved
    scheduler/registration behavior.

> **DELIVERABLE:** A callback/capture/indirect-call relation model for:
> Distinguish known and unresolved targets, demonstrated on a minimal
> C++ fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R03 Clang AST / SourceManager
>
> **NOVELTY --- N2:** Callback and lambda mechanisms are known; a
> source-mapped provenance model across deferred boundaries is the
> custom integration target.

### **7.005 Track callbacks passed as arguments \[N2\]**

*Original checklist line 214*

**BUILD SUB-CHECKPOINTS**

-   Model registration APIs with argument positions for callback,
    context/user-data and registration lifetime; resolve callback
    targets with the call graph.

-   Create a deferred-execution edge from registration to possible
    invocation and preserve whether invocation is known, possible or
    unresolved.

-   Test callback passed directly, stored then invoked, unregistered
    callback and unknown registration API.

> **DELIVERABLE:** A callback/capture/indirect-call relation model for:
> Track callbacks passed as arguments, demonstrated on a minimal C++
> fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R03 Clang AST / SourceManager
>
> **NOVELTY --- N2:** Callback and lambda mechanisms are known; a
> source-mapped provenance model across deferred boundaries is the
> custom integration target.

### **7.006 Track callback registration \[N2\]**

*Original checklist line 215*

**BUILD SUB-CHECKPOINTS**

-   Model registration APIs with argument positions for callback,
    context/user-data and registration lifetime; resolve callback
    targets with the call graph.

-   Create a deferred-execution edge from registration to possible
    invocation and preserve whether invocation is known, possible or
    unresolved.

-   Test callback passed directly, stored then invoked, unregistered
    callback and unknown registration API.

> **DELIVERABLE:** A callback/capture/indirect-call relation model for:
> Track callback registration, demonstrated on a minimal C++ fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R03 Clang AST / SourceManager
>
> **NOVELTY --- N2:** Callback and lambda mechanisms are known; a
> source-mapped provenance model across deferred boundaries is the
> custom integration target.

### **7.007 Track callback invocation \[N2\]**

*Original checklist line 216*

**BUILD SUB-CHECKPOINTS**

-   Model registration APIs with argument positions for callback,
    context/user-data and registration lifetime; resolve callback
    targets with the call graph.

-   Create a deferred-execution edge from registration to possible
    invocation and preserve whether invocation is known, possible or
    unresolved.

-   Test callback passed directly, stored then invoked, unregistered
    callback and unknown registration API.

> **DELIVERABLE:** A callback/capture/indirect-call relation model for:
> Track callback invocation, demonstrated on a minimal C++ fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R03 Clang AST / SourceManager
>
> **NOVELTY --- N2:** Callback and lambda mechanisms are known; a
> source-mapped provenance model across deferred boundaries is the
> custom integration target.

### **7.008 Track lambda captures by value \[N2\]**

*Original checklist line 217*

**BUILD SUB-CHECKPOINTS**

-   Read Clang LambdaExpr/capture metadata and closure fields to
    identify by-value and by-reference captured expressions.

-   Connect captured values to generated call-operator
    parameters/fields; model reference captures as aliases subject to
    lifetime constraints.

-   Test copy capture, reference capture, init-capture, \`this\`
    capture, mutable lambda and dangling reference scenario.

> **DELIVERABLE:** A callback/capture/indirect-call relation model for:
> Track lambda captures by value, demonstrated on a minimal C++ fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R03 Clang AST / SourceManager
>
> **NOVELTY --- N2:** Callback and lambda mechanisms are known; a
> source-mapped provenance model across deferred boundaries is the
> custom integration target.

### **7.009 Track lambda captures by reference \[N2\]**

*Original checklist line 218*

**BUILD SUB-CHECKPOINTS**

-   Read Clang LambdaExpr/capture metadata and closure fields to
    identify by-value and by-reference captured expressions.

-   Connect captured values to generated call-operator
    parameters/fields; model reference captures as aliases subject to
    lifetime constraints.

-   Test copy capture, reference capture, init-capture, \`this\`
    capture, mutable lambda and dangling reference scenario.

> **DELIVERABLE:** A callback/capture/indirect-call relation model for:
> Track lambda captures by reference, demonstrated on a minimal C++
> fixture.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N2:** Callback and lambda mechanisms are known; a
> source-mapped provenance model across deferred boundaries is the
> custom integration target.

### **7.010 Track data transferred into closures \[N2\]**

*Original checklist line 219*

**BUILD SUB-CHECKPOINTS**

-   Read Clang LambdaExpr/capture metadata and closure fields to
    identify by-value and by-reference captured expressions.

-   Connect captured values to generated call-operator
    parameters/fields; model reference captures as aliases subject to
    lifetime constraints.

-   Test copy capture, reference capture, init-capture, \`this\`
    capture, mutable lambda and dangling reference scenario.

> **DELIVERABLE:** A callback/capture/indirect-call relation model for:
> Track data transferred into closures, demonstrated on a minimal C++
> fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R03 Clang AST / SourceManager
>
> **NOVELTY --- N2:** Callback and lambda mechanisms are known; a
> source-mapped provenance model across deferred boundaries is the
> custom integration target.

### **7.011 Track task submission \[N2\]**

*Original checklist line 220*

**BUILD SUB-CHECKPOINTS**

-   Add versioned summaries for chosen queue/executor/event-loop APIs
    that identify task/callback argument and possible execution
    function.

-   Represent submission, capture, enqueue, execution and completion as
    distinct event relations; do not infer order or happens-before
    without synchronization evidence.

-   Test immediate/deferred executor, worker queue, nested task and
    unknown scheduler.

> **DELIVERABLE:** A callback/capture/indirect-call relation model for:
> Track task submission, demonstrated on a minimal C++ fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R03 Clang AST / SourceManager
>
> **NOVELTY --- N2:** Callback and lambda mechanisms are known; a
> source-mapped provenance model across deferred boundaries is the
> custom integration target.

### **7.012 Track task execution relationships \[N2\]**

*Original checklist line 221*

**BUILD SUB-CHECKPOINTS**

-   Add versioned summaries for chosen queue/executor/event-loop APIs
    that identify task/callback argument and possible execution
    function.

-   Represent submission, capture, enqueue, execution and completion as
    distinct event relations; do not infer order or happens-before
    without synchronization evidence.

-   Test immediate/deferred executor, worker queue, nested task and
    unknown scheduler.

> **DELIVERABLE:** A callback/capture/indirect-call relation model for:
> Track task execution relationships, demonstrated on a minimal C++
> fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R03 Clang AST / SourceManager
>
> **NOVELTY --- N2:** Callback and lambda mechanisms are known; a
> source-mapped provenance model across deferred boundaries is the
> custom integration target.

### **7.013 Track event-handler registration \[N2\]**

*Original checklist line 222*

**BUILD SUB-CHECKPOINTS**

-   Model registration APIs with argument positions for callback,
    context/user-data and registration lifetime; resolve callback
    targets with the call graph.

-   Create a deferred-execution edge from registration to possible
    invocation and preserve whether invocation is known, possible or
    unresolved.

-   Test callback passed directly, stored then invoked, unregistered
    callback and unknown registration API.

> **DELIVERABLE:** A callback/capture/indirect-call relation model for:
> Track event-handler registration, demonstrated on a minimal C++
> fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R03 Clang AST / SourceManager
>
> **NOVELTY --- N2:** Callback and lambda mechanisms are known; a
> source-mapped provenance model across deferred boundaries is the
> custom integration target.

### **7.014 Track possible execution boundaries \[N2\]**

*Original checklist line 223*

**BUILD SUB-CHECKPOINTS**

-   Add versioned summaries for chosen queue/executor/event-loop APIs
    that identify task/callback argument and possible execution
    function.

-   Represent submission, capture, enqueue, execution and completion as
    distinct event relations; do not infer order or happens-before
    without synchronization evidence.

-   Test immediate/deferred executor, worker queue, nested task and
    unknown scheduler.

> **DELIVERABLE:** A callback/capture/indirect-call relation model for:
> Track possible execution boundaries, demonstrated on a minimal C++
> fixture.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N2:** Callback and lambda mechanisms are known; a
> source-mapped provenance model across deferred boundaries is the
> custom integration target.

### **7.015 Distinguish possible scheduling relationships from proven execution order \[N2\]**

*Original checklist line 224*

**BUILD SUB-CHECKPOINTS**

-   Add versioned summaries for chosen queue/executor/event-loop APIs
    that identify task/callback argument and possible execution
    function.

-   Represent submission, capture, enqueue, execution and completion as
    distinct event relations; do not infer order or happens-before
    without synchronization evidence.

-   Test immediate/deferred executor, worker queue, nested task and
    unknown scheduler.

> **DELIVERABLE:** A callback/capture/indirect-call relation model for:
> Distinguish possible scheduling relationships from proven execution
> order, demonstrated on a minimal C++ fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R03 Clang AST / SourceManager
>
> **NOVELTY --- N2:** Callback and lambda mechanisms are known; a
> source-mapped provenance model across deferred boundaries is the
> custom integration target.

### **7.016 Add models for common C++ callback and task APIs \[N2\]**

*Original checklist line 225*

**BUILD SUB-CHECKPOINTS**

-   Model registration APIs with argument positions for callback,
    context/user-data and registration lifetime; resolve callback
    targets with the call graph.

-   Create a deferred-execution edge from registration to possible
    invocation and preserve whether invocation is known, possible or
    unresolved.

-   Test callback passed directly, stored then invoked, unregistered
    callback and unknown registration API.

> **DELIVERABLE:** A callback/capture/indirect-call relation model for:
> Add models for common C++ callback and task APIs, demonstrated on a
> minimal C++ fixture.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R03 Clang AST / SourceManager
>
> **NOVELTY --- N2:** Callback and lambda mechanisms are known; a
> source-mapped provenance model across deferred boundaries is the
> custom integration target.

# 8. Program lifetime and memory-safety analysis

17 checkpoints • Original source lines 227--247

## Lifetime and memory-safety

### **8.001 Track allocation sites \[N1\]**

*Original checklist line 230*

**BUILD SUB-CHECKPOINTS**

-   Identify allocation APIs/operators and create an allocation event
    with object identity, size, allocator family and source location.

-   Link the returned pointer and later deallocation events through
    points-to/lifetime state.

-   Test malloc/new/new\[\], custom allocator, realloc and allocation
    failure.

> **DELIVERABLE:** A lifecycle/state analysis rule for: Track allocation
> sites, with valid and invalid object-lifetime fixtures.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **8.002 Track deallocation sites \[N1\]**

*Original checklist line 231*

**BUILD SUB-CHECKPOINTS**

-   Model deallocation functions/operators and transition the target
    object's abstract lifetime state to freed/maybe-freed.

-   Resolve aliases and ownership transfers so later uses/frees are
    checked against the same abstract object.

-   Test matching free/delete, mismatched allocator family, double-free,
    conditional free and unknown deallocator.

> **DELIVERABLE:** A lifecycle/state analysis rule for: Track
> deallocation sites, with valid and invalid object-lifetime fixtures.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **8.003 Track object lifetimes \[N1\]**

*Original checklist line 232*

**BUILD SUB-CHECKPOINTS**

-   Represent object construction, scope exit, destructor execution,
    move/copy and exception unwinding using Clang AST/CFG semantics.

-   Track object state and aliases across scope boundaries, including
    heap objects and resources owned by wrappers.

-   Test nested scopes, early returns, exceptions, move operations and
    RAII wrappers.

> **DELIVERABLE:** A lifecycle/state analysis rule for: Track object
> lifetimes, with valid and invalid object-lifetime fixtures.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R23 CBMC
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **8.004 Detect possible use-after-free \[N1\]**

*Original checklist line 233*

**BUILD SUB-CHECKPOINTS**

-   Model deallocation functions/operators and transition the target
    object's abstract lifetime state to freed/maybe-freed.

-   Resolve aliases and ownership transfers so later uses/frees are
    checked against the same abstract object.

-   Test matching free/delete, mismatched allocator family, double-free,
    conditional free and unknown deallocator.

> **DELIVERABLE:** A lifecycle/state analysis rule for: Detect possible
> use-after-free, with valid and invalid object-lifetime fixtures.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R23 CBMC
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **8.005 Detect double-free conditions \[N1\]**

*Original checklist line 234*

**BUILD SUB-CHECKPOINTS**

-   Model deallocation functions/operators and transition the target
    object's abstract lifetime state to freed/maybe-freed.

-   Resolve aliases and ownership transfers so later uses/frees are
    checked against the same abstract object.

-   Test matching free/delete, mismatched allocator family, double-free,
    conditional free and unknown deallocator.

> **DELIVERABLE:** A lifecycle/state analysis rule for: Detect
> double-free conditions, with valid and invalid object-lifetime
> fixtures.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R23 CBMC
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **8.006 Detect potential memory leaks \[N1\]**

*Original checklist line 235*

**BUILD SUB-CHECKPOINTS**

-   Implement the detector as a query over
    allocation/deallocation/lifetime facts rather than duplicating
    pointer analysis.

-   Require a feasible path/evidence chain and distinguish definite from
    possible reports; model allocator/deallocator families.

-   Build positive, safe-control and ambiguous-alias tests; compare with
    Infer and Clang Static Analyzer.

> **DELIVERABLE:** A lifecycle/state analysis rule for: Detect potential
> memory leaks, with valid and invalid object-lifetime fixtures.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **8.007 Detect invalid or unsafe memory access \[N1\]**

*Original checklist line 236*

**BUILD SUB-CHECKPOINTS**

-   Combine object extent, offset/index range, access width and path
    condition to evaluate whether an access may exceed object bounds.

-   Use byte-level units consistently and represent unknown
    extents/offsets explicitly.

-   Test in-bounds, one-past, negative index, variable index, struct
    field and overflowed offset.

> **DELIVERABLE:** A lifecycle/state analysis rule for: Detect invalid
> or unsafe memory access, with valid and invalid object-lifetime
> fixtures.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **8.008 Identify possible null dereferences \[N1\]**

*Original checklist line 237*

**BUILD SUB-CHECKPOINTS**

-   Query nullness facts at dereference sites and refine them with path
    conditions and alias updates.

-   Check pointer expressions after calls, casts and pointer arithmetic;
    preserve unresolved nullness as unknown.

-   Test guarded dereference, missing guard, alias nulling and unknown
    call.

> **DELIVERABLE:** A lifecycle/state analysis rule for: Identify
> possible null dereferences, with valid and invalid object-lifetime
> fixtures.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **8.009 Identify out-of-bounds accesses \[N1\]**

*Original checklist line 238*

**BUILD SUB-CHECKPOINTS**

-   Use an abstract numeric domain (intervals initially; consider
    congruences/relational domains only when justified) and transfer
    functions for supported operations.

-   Join ranges at branch merges, widen loops, preserve integer
    width/signedness and record unsupported arithmetic.

-   Test positive/negative bounds, branch refinements, loop widening,
    overflow and unknown values.

> **DELIVERABLE:** A lifecycle/state analysis rule for: Identify
> out-of-bounds accesses, with valid and invalid object-lifetime
> fixtures.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **8.010 Track buffer sizes and lengths \[N1\]**

*Original checklist line 239*

**BUILD SUB-CHECKPOINTS**

-   Associate buffers/objects with capacity and logical-length
    expressions, including allocation size and API-reported lengths.

-   Propagate length relations through copies, concatenations, slices,
    conversions and calls using explicit API summaries.

-   Test off-by-one, truncation, unknown capacity and mismatched
    element/byte units.

> **DELIVERABLE:** A lifecycle/state analysis rule for: Track buffer
> sizes and lengths, with valid and invalid object-lifetime fixtures.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R23 CBMC
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **8.011 Track allocation-size calculations \[N1\]**

*Original checklist line 240*

**BUILD SUB-CHECKPOINTS**

-   Extract the allocator size argument and reconstruct the arithmetic
    expression that computes bytes/elements, including multiplication,
    alignment and header overhead where modeled.

-   Apply width/signedness-aware range and overflow analysis to every
    size calculation, then compare the result with the allocated object
    extent and later accesses.

-   Test safe multiplication, integer wrap, narrowing conversion,
    element-count × element-size overflow and unknown size inputs.

> **DELIVERABLE:** A lifecycle/state analysis rule for: Track
> allocation-size calculations, with valid and invalid object-lifetime
> fixtures.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **8.012 Track integer overflow affecting allocation sizes \[N1\]**

*Original checklist line 241*

**BUILD SUB-CHECKPOINTS**

-   Use integer width/signedness and range facts to evaluate arithmetic
    operations and conversions for wrap/trap/undefined-behavior risks as
    appropriate to the language.

-   Connect suspicious results to later sizes, indexes, pointer offsets
    or allocations without confusing a possible overflow with a proven
    one.

-   Test boundary values, signed overflow, unsigned wrap,
    multiplication-size overflow and narrowing.

> **DELIVERABLE:** A lifecycle/state analysis rule for: Track integer
> overflow affecting allocation sizes, with valid and invalid
> object-lifetime fixtures.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **8.013 Identify uninitialized-value propagation \[N1\]**

*Original checklist line 242*

**BUILD SUB-CHECKPOINTS**

-   Track initialized/uninitialized state at object/field granularity
    and update it on stores and constructors.

-   Propagate state through aliases and function summaries; account for
    partial writes and branch joins.

-   Test initialized, partially initialized, branch-dependent and
    read-before-write cases.

> **DELIVERABLE:** A lifecycle/state analysis rule for: Identify
> uninitialized-value propagation, with valid and invalid
> object-lifetime fixtures.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R23 CBMC
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **8.014 Track ownership transfers \[N1\]**

*Original checklist line 243*

**BUILD SUB-CHECKPOINTS**

-   Model C++ references, unique/shared/weak pointers and selected
    ownership APIs as typed wrapper semantics over underlying memory
    objects.

-   Track construction, copy/move, reset, release, get, lock and
    destruction effects without assuming all user-defined wrappers
    follow standard semantics.

-   Test standard smart pointers plus one custom wrapper and document
    unsupported ownership patterns.

> **DELIVERABLE:** A lifecycle/state analysis rule for: Track ownership
> transfers, with valid and invalid object-lifetime fixtures.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R23 CBMC
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **8.015 Model relevant C++ constructors and destructors \[N1\]**

*Original checklist line 244*

**BUILD SUB-CHECKPOINTS**

-   Represent object construction, scope exit, destructor execution,
    move/copy and exception unwinding using Clang AST/CFG semantics.

-   Track object state and aliases across scope boundaries, including
    heap objects and resources owned by wrappers.

-   Test nested scopes, early returns, exceptions, move operations and
    RAII wrappers.

> **DELIVERABLE:** A lifecycle/state analysis rule for: Model relevant
> C++ constructors and destructors, with valid and invalid
> object-lifetime fixtures.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R23 CBMC
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **8.016 Understand common RAII patterns \[N1\]**

*Original checklist line 245*

**BUILD SUB-CHECKPOINTS**

-   Represent object construction, scope exit, destructor execution,
    move/copy and exception unwinding using Clang AST/CFG semantics.

-   Track object state and aliases across scope boundaries, including
    heap objects and resources owned by wrappers.

-   Test nested scopes, early returns, exceptions, move operations and
    RAII wrappers.

> **DELIVERABLE:** A lifecycle/state analysis rule for: Understand
> common RAII patterns, with valid and invalid object-lifetime fixtures.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R23 CBMC
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **8.017 Model selected smart-pointer semantics \[N1\]**

*Original checklist line 246*

**BUILD SUB-CHECKPOINTS**

-   Express the feature as object-state/lifetime facts over allocation,
    mutation, ownership and destruction events.

-   Build on Infer/Clang Static Analyzer as reference or independent
    checker; avoid duplicating the points-to engine.

-   Test valid, invalid and ambiguous lifecycle sequences.

> **DELIVERABLE:** A lifecycle/state analysis rule for: Model selected
> smart-pointer semantics, with valid and invalid object-lifetime
> fixtures.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

# 9. Security analysis and vulnerability detection

28 checkpoints • Original source lines 248--281

## Input and trust analysis

### **9.001 Identify external input sources \[N1\]**

*Original checklist line 252*

**BUILD SUB-CHECKPOINTS**

-   Define source models for selected input APIs and origins (arguments,
    environment, files, sockets, IPC and user callbacks).

-   Seed provenance at the precise return/argument/memory value defined
    by each source model.

-   Test direct source, wrapper source, non-source lookalike and
    unresolved source.

> **DELIVERABLE:** A modular security detector/query for: Identify
> external input sources, returning an evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R20 NIST Juliet
> C/C++ 1.3; R29 Cppcheck
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **9.002 Identify attacker-influenced values \[N1\]**

*Original checklist line 253*

**BUILD SUB-CHECKPOINTS**

-   Define source models for selected input APIs and origins (arguments,
    environment, files, sockets, IPC and user callbacks).

-   Seed provenance at the precise return/argument/memory value defined
    by each source model.

-   Test direct source, wrapper source, non-source lookalike and
    unresolved source.

> **DELIVERABLE:** A modular security detector/query for: Identify
> attacker-influenced values, returning an evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R20 NIST Juliet
> C/C++ 1.3; R29 Cppcheck
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **9.003 Track input transformations \[N1\]**

*Original checklist line 254*

**BUILD SUB-CHECKPOINTS**

-   Reuse the common value-flow graph to record copies, encodings,
    parsing, arithmetic and memory transformations.

-   Keep taint/origin separate from property changes such as numeric
    conversion or validation.

-   Test transformations that preserve origin, change representation and
    remove only a context-specific risk.

> **DELIVERABLE:** A modular security detector/query for: Track input
> transformations, returning an evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R20 NIST Juliet
> C/C++ 1.3; R29 Cppcheck
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **9.004 Identify validation and sanitization operations \[N2\]**

*Original checklist line 255*

**BUILD SUB-CHECKPOINTS**

-   Model validators/sanitizers with explicit context and property
    contracts rather than a universal taint-clear flag.

-   Connect the check to the exact value and sink context where the
    property is relevant.

-   Test context-correct, context-wrong and partially validated values.

> **DELIVERABLE:** A modular security detector/query for: Identify
> validation and sanitization operations, returning an evidence-bearing
> result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N2:** Use existing detectors where possible;
> property-aware validation and evidence should be our own cross-engine
> layer.

### **9.005 Track trust-related properties \[N2\]**

*Original checklist line 256*

**BUILD SUB-CHECKPOINTS**

-   Represent trust labels/properties independently from data origin
    (e.g., untrusted, validated-for-path, validated-for-integer-range).

-   Define transformations and invalidation rules for each property.

-   Test that one validation context does not incorrectly authorize a
    different sink context.

> **DELIVERABLE:** A modular security detector/query for: Track
> trust-related properties, returning an evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R20 NIST Juliet
> C/C++ 1.3; R29 Cppcheck
>
> **NOVELTY --- N2:** Use existing detectors where possible;
> property-aware validation and evidence should be our own cross-engine
> layer.

### **9.006 Identify sensitive operations \[N1\]**

*Original checklist line 257*

**BUILD SUB-CHECKPOINTS**

-   Create sink definitions at operation and argument granularity,
    including preconditions and relevant property requirements.

-   Query the provenance graph at each sink and attach
    source/path/property evidence.

-   Test sink argument position, safe constant, wrapper sink and unknown
    API.

> **DELIVERABLE:** A modular security detector/query for: Identify
> sensitive operations, returning an evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R20 NIST Juliet
> C/C++ 1.3; R29 Cppcheck
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

## Vulnerability classes

### **9.007 Buffer overflows \[N1\]**

*Original checklist line 259*

**BUILD SUB-CHECKPOINTS**

-   Combine object extent, pointer/index offset, access width and
    path-conditioned range facts.

-   Query alias/memory provenance to identify the actual object and
    report may-versus-must bounds violations.

-   Test in-bounds, one-past, negative, unknown-index, field-offset and
    overflowed-offset cases.

> **DELIVERABLE:** A modular security detector/query for: Buffer
> overflows, returning an evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **9.008 Out-of-bounds reads and writes \[N1\]**

*Original checklist line 260*

**BUILD SUB-CHECKPOINTS**

-   Combine object extent, pointer/index offset, access width and
    path-conditioned range facts.

-   Query alias/memory provenance to identify the actual object and
    report may-versus-must bounds violations.

-   Test in-bounds, one-past, negative, unknown-index, field-offset and
    overflowed-offset cases.

> **DELIVERABLE:** A modular security detector/query for: Out-of-bounds
> reads and writes, returning an evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **9.009 Use-after-free \[N1\]**

*Original checklist line 261*

**BUILD SUB-CHECKPOINTS**

-   Build the rule over allocation, deallocation, ownership and
    alias/lifetime facts rather than separate pointer heuristics.

-   Use path evidence to distinguish definite, possible and unresolved
    object-state violations.

-   Test the vulnerable sequence, a safe control and a
    may-alias/branch-ambiguous sequence.

> **DELIVERABLE:** A modular security detector/query for:
> Use-after-free, returning an evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R20 NIST Juliet
> C/C++ 1.3; R29 Cppcheck
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **9.010 Double-free \[N1\]**

*Original checklist line 262*

**BUILD SUB-CHECKPOINTS**

-   Build the rule over allocation, deallocation, ownership and
    alias/lifetime facts rather than separate pointer heuristics.

-   Use path evidence to distinguish definite, possible and unresolved
    object-state violations.

-   Test the vulnerable sequence, a safe control and a
    may-alias/branch-ambiguous sequence.

> **DELIVERABLE:** A modular security detector/query for: Double-free,
> returning an evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R20 NIST Juliet
> C/C++ 1.3; R29 Cppcheck
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **9.011 Null-pointer dereferences \[N1\]**

*Original checklist line 263*

**BUILD SUB-CHECKPOINTS**

-   Query nullness at dereference sites and refine through branch
    predicates, aliases and function summaries.

-   Report only when null is possible on a path reaching the
    dereference; show the relevant guard evidence.

-   Test guarded, unguarded, aliased and unknown-call pointer cases.

> **DELIVERABLE:** A modular security detector/query for: Null-pointer
> dereferences, returning an evidence-bearing result.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **9.012 Uninitialized memory usage \[N1\]**

*Original checklist line 264*

**BUILD SUB-CHECKPOINTS**

-   Track initialized state per object/field/array element and propagate
    through CFG joins, calls and aliases.

-   Detect reads reachable before a definite write and preserve partial
    initialization evidence.

-   Test fully initialized, partially initialized, branch-dependent and
    read-before-write cases.

> **DELIVERABLE:** A modular security detector/query for: Uninitialized
> memory usage, returning an evidence-bearing result.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **9.013 Integer overflow and underflow \[N1\]**

*Original checklist line 265*

**BUILD SUB-CHECKPOINTS**

-   Use type-aware range/overflow analysis to detect unsafe arithmetic,
    truncation and signedness changes.

-   Connect the result to security-relevant uses such as allocation
    size, array index and pointer offset.

-   Test boundary-safe and boundary-breaking arithmetic/conversion
    pairs.

> **DELIVERABLE:** A modular security detector/query for: Integer
> overflow and underflow, returning an evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **9.014 Integer conversion and truncation problems \[N1\]**

*Original checklist line 266*

**BUILD SUB-CHECKPOINTS**

-   Use type-aware range/overflow analysis to detect unsafe arithmetic,
    truncation and signedness changes.

-   Connect the result to security-relevant uses such as allocation
    size, array index and pointer offset.

-   Test boundary-safe and boundary-breaking arithmetic/conversion
    pairs.

> **DELIVERABLE:** A modular security detector/query for: Integer
> conversion and truncation problems, returning an evidence-bearing
> result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R20 NIST Juliet
> C/C++ 1.3; R29 Cppcheck
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **9.015 Format-string vulnerabilities \[N1\]**

*Original checklist line 267*

**BUILD SUB-CHECKPOINTS**

-   Model the format argument separately from variadic data arguments
    for printf-family APIs.

-   Check whether untrusted data can control the format string and
    whether format/argument types agree.

-   Test literal format, tainted format, tainted data argument and
    wrapper API.

> **DELIVERABLE:** A modular security detector/query for: Format-string
> vulnerabilities, returning an evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R20 NIST Juliet
> C/C++ 1.3; R29 Cppcheck
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **9.016 Command injection \[N1\]**

*Original checklist line 268*

**BUILD SUB-CHECKPOINTS**

-   Model process-execution sinks and the exact command/argument inputs
    they consume.

-   Track input through quoting, escaping, argument-vector APIs and
    shell-string APIs with context-specific rules.

-   Test shell command string, argv-based execution and context-specific
    validation.

> **DELIVERABLE:** A modular security detector/query for: Command
> injection, returning an evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R20 NIST Juliet
> C/C++ 1.3; R29 Cppcheck
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **9.017 Path traversal \[N1\]**

*Original checklist line 269*

**BUILD SUB-CHECKPOINTS**

-   Model path-consuming filesystem sinks and path
    construction/normalization operations.

-   Track path components and validation properties through
    concatenation, canonicalization and filesystem calls.

-   Test traversal sequence, safe rooted path, symlink/normalization
    uncertainty and wrapper.

> **DELIVERABLE:** A modular security detector/query for: Path
> traversal, returning an evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R20 NIST Juliet
> C/C++ 1.3; R29 Cppcheck
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **9.018 Unsafe file operations \[N1\]**

*Original checklist line 270*

**BUILD SUB-CHECKPOINTS**

-   Model path-consuming filesystem sinks and path
    construction/normalization operations.

-   Track path components and validation properties through
    concatenation, canonicalization and filesystem calls.

-   Test traversal sequence, safe rooted path, symlink/normalization
    uncertainty and wrapper.

> **DELIVERABLE:** A modular security detector/query for: Unsafe file
> operations, returning an evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R20 NIST Juliet
> C/C++ 1.3; R29 Cppcheck
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **9.019 Dangerous process execution \[N1\]**

*Original checklist line 271*

**BUILD SUB-CHECKPOINTS**

-   Model process-execution sinks and the exact command/argument inputs
    they consume.

-   Track input through quoting, escaping, argument-vector APIs and
    shell-string APIs with context-specific rules.

-   Test shell command string, argv-based execution and context-specific
    validation.

> **DELIVERABLE:** A modular security detector/query for: Dangerous
> process execution, returning an evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R20 NIST Juliet
> C/C++ 1.3; R29 Cppcheck
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **9.020 Unsafe memory-copy operations \[N1\]**

*Original checklist line 272*

**BUILD SUB-CHECKPOINTS**

-   Model source, destination and length arguments for memory-copy APIs
    and common wrappers.

-   Combine source provenance, destination extent and length range to
    detect over-copy and unsafe source exposure.

-   Test safe length, oversized length, overlap and unknown length.

> **DELIVERABLE:** A modular security detector/query for: Unsafe
> memory-copy operations, returning an evidence-bearing result.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **9.021 Inadequate input validation \[N2\]**

*Original checklist line 273*

**BUILD SUB-CHECKPOINTS**

-   Specify the vulnerability's exact semantic precondition and relevant
    source/sink or memory facts.

-   Implement the detector as a plugin over the shared
    provenance/property engine, with no duplicate alias analysis.

-   Add vulnerable, safe-control and unresolved tests.

> **DELIVERABLE:** A modular security detector/query for: Inadequate
> input validation, returning an evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N2:** Use existing detectors where possible;
> property-aware validation and evidence should be our own cross-engine
> layer.

### **9.022 Security-sensitive authorization checks \[N2\]**

*Original checklist line 274*

**BUILD SUB-CHECKPOINTS**

-   Specify the vulnerability's exact semantic precondition and relevant
    source/sink or memory facts.

-   Implement the detector as a plugin over the shared
    provenance/property engine, with no duplicate alias analysis.

-   Add vulnerable, safe-control and unresolved tests.

> **DELIVERABLE:** A modular security detector/query for:
> Security-sensitive authorization checks, returning an evidence-bearing
> result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R20 NIST Juliet
> C/C++ 1.3; R29 Cppcheck
>
> **NOVELTY --- N2:** Use existing detectors where possible;
> property-aware validation and evidence should be our own cross-engine
> layer.

### **9.023 Potential race-related access problems, subject to a later concurrency model \[N1\]**

*Original checklist line 275*

**BUILD SUB-CHECKPOINTS**

-   Keep races out of the initial sequential detector engine; define
    shared-memory access and synchronization facts first.

-   Use Goblint/SVF MTA or another concurrency analyzer as an
    independent reference before integrating a thread model.

-   Test unsynchronized write/read, mutex-protected access and atomic
    access.

> **DELIVERABLE:** A modular security detector/query for: Potential
> race-related access problems, subject to a later concurrency model,
> returning an evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R20 NIST Juliet
> C/C++ 1.3; R29 Cppcheck
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

## Security context

### **9.024 Distinguish sources, sinks, validators, and sanitizers \[N1\]**

*Original checklist line 277*

**BUILD SUB-CHECKPOINTS**

-   Use distinct typed model roles for source, sink, validator and
    sanitizer; allow one API to play multiple roles with separate
    argument positions.

-   Resolve roles through the function-model registry and preserve
    context-specific semantics.

-   Test an API that is a source in one argument and a sink/validator in
    another.

> **DELIVERABLE:** A modular security detector/query for: Distinguish
> sources, sinks, validators, and sanitizers, returning an
> evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R20 NIST Juliet
> C/C++ 1.3; R29 Cppcheck
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **9.025 Model context-dependent sanitization \[N2\]**

*Original checklist line 278*

**BUILD SUB-CHECKPOINTS**

-   Define sink contexts and the property each context requires; do not
    treat generic encoding or conversion as universal sanitization.

-   Apply a sanitizer model only when it establishes the sink-required
    property on the consumed value.

-   Test HTML/path/shell/integer contexts where the same transform has
    different effects.

> **DELIVERABLE:** A modular security detector/query for: Model
> context-dependent sanitization, returning an evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R20 NIST Juliet
> C/C++ 1.3; R29 Cppcheck
>
> **NOVELTY --- N2:** Use existing detectors where possible;
> property-aware validation and evidence should be our own cross-engine
> layer.

### **9.026 Avoid assuming that a conversion makes a value universally safe \[N1\]**

*Original checklist line 279*

**BUILD SUB-CHECKPOINTS**

-   Define sink contexts and the property each context requires; do not
    treat generic encoding or conversion as universal sanitization.

-   Apply a sanitizer model only when it establishes the sink-required
    property on the consumed value.

-   Test HTML/path/shell/integer contexts where the same transform has
    different effects.

> **DELIVERABLE:** A modular security detector/query for: Avoid assuming
> that a conversion makes a value universally safe, returning an
> evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R20 NIST Juliet
> C/C++ 1.3; R29 Cppcheck
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

### **9.027 Track validation properties separately from taint status \[N2\]**

*Original checklist line 280*

**BUILD SUB-CHECKPOINTS**

-   Store validation properties in a separate fact domain from
    taint/origin labels.

-   Propagate/invalidate properties using transfer functions and
    function summaries.

-   Test tainted-but-range-validated values and
    untainted-but-out-of-range values.

> **DELIVERABLE:** A modular security detector/query for: Track
> validation properties separately from taint status, returning an
> evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N2:** Use existing detectors where possible;
> property-aware validation and evidence should be our own cross-engine
> layer.

### **9.028 Explain exactly why a particular operation is considered dangerous \[N1\]**

*Original checklist line 281*

**BUILD SUB-CHECKPOINTS**

-   Make the detector return an explanation naming the dangerous
    operation, relevant argument, violated precondition and originating
    evidence.

-   Separate evidence of source influence from evidence that a security
    condition is violated.

-   Test findings with complete, partial and missing proof chains.

> **DELIVERABLE:** A modular security detector/query for: Explain
> exactly why a particular operation is considered dangerous, returning
> an evidence-bearing result.
>
> **REFERENCES:** R09 Clang Static Analyzer; R11 Infer; R20 NIST Juliet
> C/C++ 1.3; R29 Cppcheck
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

# 10. Analysis confidence, evidence, and uncertainty

14 checkpoints • Original source lines 282--301

## Evidence and uncertainty

**10.001 Attach source locations to every meaningful flow edge \[N2\]**

*Original checklist line 287*

**BUILD SUB-CHECKPOINTS**

-   Attach file, line, column, source range and macro spelling/expansion
    locations to each normalized node and edge.

-   Preserve mappings across AST/IR/backend transformations and mark
    generated/unmapped locations.

-   Test macro expansion, templates, headers and inlined/optimized
    operations.

> **DELIVERABLE:** An end-to-end evidence record and test showing
> correct semantics for: Attach source locations to every meaningful
> flow edge.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph;
> R17 SARIF 2.1.0
>
> **NOVELTY --- N2:** Potentially distinctive if the evidence model
> faithfully exposes may/must/unknown semantics and analysis cut-offs
> across multiple backends.

**10.002 Record the operation responsible for each propagation step
\[N2\]**

*Original checklist line 288*

**BUILD SUB-CHECKPOINTS**

-   Store the exact AST/IR operation, backend fact or function-summary
    rule that justified the relationship.

-   Expose a human-readable explanation generated from structured
    evidence rather than hand-maintained prose.

-   Test that each displayed explanation resolves to the right source
    operation and can be independently checked.

> **DELIVERABLE:** An end-to-end evidence record and test showing
> correct semantics for: Record the operation responsible for each
> propagation step.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph;
> R17 SARIF 2.1.0
>
> **NOVELTY --- N2:** Potentially distinctive if the evidence model
> faithfully exposes may/must/unknown semantics and analysis cut-offs
> across multiple backends.

**10.003 Record whether a relationship is definite or possible \[N2\]**

*Original checklist line 289*

**BUILD SUB-CHECKPOINTS**

-   Define certainty semantics from backend guarantees: must, may,
    no-alias/proven absent, unknown and unresolved.

-   Preserve the certainty through graph composition; a path containing
    a may-edge cannot become a must-path.

-   Test exact, ambiguous and proven-disjoint relations.

> **DELIVERABLE:** An end-to-end evidence record and test showing
> correct semantics for: Record whether a relationship is definite or
> possible.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph;
> R17 SARIF 2.1.0
>
> **NOVELTY --- N2:** Potentially distinctive if the evidence model
> faithfully exposes may/must/unknown semantics and analysis cut-offs
> across multiple backends.

**10.004 Distinguish must-alias and may-alias evidence \[N2\]**

*Original checklist line 290*

**BUILD SUB-CHECKPOINTS**

-   Define certainty semantics from backend guarantees: must, may,
    no-alias/proven absent, unknown and unresolved.

-   Preserve the certainty through graph composition; a path containing
    a may-edge cannot become a must-path.

-   Test exact, ambiguous and proven-disjoint relations.

> **DELIVERABLE:** An end-to-end evidence record and test showing
> correct semantics for: Distinguish must-alias and may-alias evidence.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph;
> R17 SARIF 2.1.0
>
> **NOVELTY --- N2:** Potentially distinctive if the evidence model
> faithfully exposes may/must/unknown semantics and analysis cut-offs
> across multiple backends.

**10.005 Identify unresolved function targets \[N2\]**

*Original checklist line 291*

**BUILD SUB-CHECKPOINTS**

-   Represent unresolved call targets and missing external summaries as
    explicit boundary nodes/edges.

-   Record which arguments/memory regions may be affected and what
    downstream questions become unknown.

-   Test indirect target set empty/partial and external function with
    pointer/global effects.

> **DELIVERABLE:** An end-to-end evidence record and test showing
> correct semantics for: Identify unresolved function targets.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph;
> R17 SARIF 2.1.0
>
> **NOVELTY --- N2:** Potentially distinctive if the evidence model
> faithfully exposes may/must/unknown semantics and analysis cut-offs
> across multiple backends.

**10.006 Identify unknown external function effects \[N2\]**

*Original checklist line 292*

**BUILD SUB-CHECKPOINTS**

-   Represent unresolved call targets and missing external summaries as
    explicit boundary nodes/edges.

-   Record which arguments/memory regions may be affected and what
    downstream questions become unknown.

-   Test indirect target set empty/partial and external function with
    pointer/global effects.

> **DELIVERABLE:** An end-to-end evidence record and test showing
> correct semantics for: Identify unknown external function effects.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph;
> R17 SARIF 2.1.0
>
> **NOVELTY --- N2:** Potentially distinctive if the evidence model
> faithfully exposes may/must/unknown semantics and analysis cut-offs
> across multiple backends.

**10.007 Identify unsupported language constructs \[N2\]**

*Original checklist line 293*

**BUILD SUB-CHECKPOINTS**

-   Carry the frontend/backend unsupported-construct diagnostic into the
    affected analysis region.

-   Mark dependent results incomplete and distinguish unsupported from
    false/no-flow.

-   Test unsupported syntax at a source, intermediate and sink location.

> **DELIVERABLE:** An end-to-end evidence record and test showing
> correct semantics for: Identify unsupported language constructs.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph;
> R17 SARIF 2.1.0
>
> **NOVELTY --- N2:** Potentially distinctive if the evidence model
> faithfully exposes may/must/unknown semantics and analysis cut-offs
> across multiple backends.

**10.008 Record when an analysis budget is exhausted \[N2\]**

*Original checklist line 294*

**BUILD SUB-CHECKPOINTS**

-   Record the budget that stopped analysis, the stage, processed count
    and remaining work if available.

-   Attach a truncation marker to affected paths/queries and block
    exhaustive/safety conclusions.

-   Test deliberately low node, depth, iteration and time budgets.

> **DELIVERABLE:** An end-to-end evidence record and test showing
> correct semantics for: Record when an analysis budget is exhausted.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph;
> R17 SARIF 2.1.0
>
> **NOVELTY --- N2:** Potentially distinctive if the evidence model
> faithfully exposes may/must/unknown semantics and analysis cut-offs
> across multiple backends.

**10.009 Record when a graph or path is truncated \[N2\]**

*Original checklist line 295*

**BUILD SUB-CHECKPOINTS**

-   Record the budget that stopped analysis, the stage, processed count
    and remaining work if available.

-   Attach a truncation marker to affected paths/queries and block
    exhaustive/safety conclusions.

-   Test deliberately low node, depth, iteration and time budgets.

> **DELIVERABLE:** An end-to-end evidence record and test showing
> correct semantics for: Record when a graph or path is truncated.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph;
> R17 SARIF 2.1.0
>
> **NOVELTY --- N2:** Potentially distinctive if the evidence model
> faithfully exposes may/must/unknown semantics and analysis cut-offs
> across multiple backends.

**10.010 Explain why an edge exists \[N2\]**

*Original checklist line 296*

**BUILD SUB-CHECKPOINTS**

-   Store the exact AST/IR operation, backend fact or function-summary
    rule that justified the relationship.

-   Expose a human-readable explanation generated from structured
    evidence rather than hand-maintained prose.

-   Test that each displayed explanation resolves to the right source
    operation and can be independently checked.

> **DELIVERABLE:** An end-to-end evidence record and test showing
> correct semantics for: Explain why an edge exists.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph;
> R17 SARIF 2.1.0
>
> **NOVELTY --- N2:** Potentially distinctive if the evidence model
> faithfully exposes may/must/unknown semantics and analysis cut-offs
> across multiple backends.

**10.011 Explain why a finding was generated \[N2\]**

*Original checklist line 297*

**BUILD SUB-CHECKPOINTS**

-   Store the exact AST/IR operation, backend fact or function-summary
    rule that justified the relationship.

-   Expose a human-readable explanation generated from structured
    evidence rather than hand-maintained prose.

-   Test that each displayed explanation resolves to the right source
    operation and can be independently checked.

> **DELIVERABLE:** An end-to-end evidence record and test showing
> correct semantics for: Explain why a finding was generated.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph;
> R17 SARIF 2.1.0
>
> **NOVELTY --- N2:** Potentially distinctive if the evidence model
> faithfully exposes may/must/unknown semantics and analysis cut-offs
> across multiple backends.

**10.012 Explain what the analyzer could not establish \[N2\]**

*Original checklist line 298*

**BUILD SUB-CHECKPOINTS**

-   Define separate result states for found,
    not-found-after-complete-analysis, unresolved and unsupported.

-   Require a completeness certificate/scope summary before returning a
    proven absence.

-   Test complete no-flow, cut-off no-flow, unsupported path and
    positive flow.

> **DELIVERABLE:** An end-to-end evidence record and test showing
> correct semantics for: Explain what the analyzer could not establish.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph;
> R17 SARIF 2.1.0
>
> **NOVELTY --- N2:** Potentially distinctive if the evidence model
> faithfully exposes may/must/unknown semantics and analysis cut-offs
> across multiple backends.

**10.013 Preserve analysis provenance so results can be independently
inspected \[N2\]**

*Original checklist line 299*

**BUILD SUB-CHECKPOINTS**

-   Add the relevant evidence field to the project-owned fact schema and
    define its semantics in documentation.

-   Propagate the field through queries, reports and UI without
    converting unknown to true/false.

-   Test the result category and explanation for definite, possible,
    unknown and truncated analyses.

> **DELIVERABLE:** An end-to-end evidence record and test showing
> correct semantics for: Preserve analysis provenance so results can be
> independently inspected.
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph;
> R17 SARIF 2.1.0
>
> **NOVELTY --- N2:** Potentially distinctive if the evidence model
> faithfully exposes may/must/unknown semantics and analysis cut-offs
> across multiple backends.

**10.014 Distinguish \"no flow found\" from \"flow ruled out.\" \[N2\]**

*Original checklist line 300*

**BUILD SUB-CHECKPOINTS**

-   Define separate result states for found,
    not-found-after-complete-analysis, unresolved and unsupported.

-   Require a completeness certificate/scope summary before returning a
    proven absence.

-   Test complete no-flow, cut-off no-flow, unsupported path and
    positive flow.

> **DELIVERABLE:** An end-to-end evidence record and test showing
> correct semantics for: Distinguish \"no flow found\" from \"flow ruled
> out.\".
>
> **REFERENCES:** R07 SVF; R08 PhASAR; R13 Joern Code Property Graph;
> R17 SARIF 2.1.0
>
> **NOVELTY --- N2:** Potentially distinctive if the evidence model
> faithfully exposes may/must/unknown semantics and analysis cut-offs
> across multiple backends.

# 11. Interactive investigation interface

51 checkpoints • Original source lines 302--361

## Project explorer

**11.001 Browse project files \[N1\]**

*Original checklist line 306*

**BUILD SUB-CHECKPOINTS**

-   Expose files, TUs, symbols, types and project relationships through
    indexed backend queries with stable IDs.

-   Build lazy tree/search navigation; distinguish source, header,
    generated and external files.

-   Test overloaded symbols, duplicate names, large projects and stale
    paths.

> **DELIVERABLE:** A working UI interaction for: Browse project files,
> backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.002 Browse functions and methods \[N1\]**

*Original checklist line 307*

**BUILD SUB-CHECKPOINTS**

-   Expose files, TUs, symbols, types and project relationships through
    indexed backend queries with stable IDs.

-   Build lazy tree/search navigation; distinguish source, header,
    generated and external files.

-   Test overloaded symbols, duplicate names, large projects and stale
    paths.

> **DELIVERABLE:** A working UI interaction for: Browse functions and
> methods, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.003 Browse classes and structures \[N1\]**

*Original checklist line 308*

**BUILD SUB-CHECKPOINTS**

-   Expose files, TUs, symbols, types and project relationships through
    indexed backend queries with stable IDs.

-   Build lazy tree/search navigation; distinguish source, header,
    generated and external files.

-   Test overloaded symbols, duplicate names, large projects and stale
    paths.

> **DELIVERABLE:** A working UI interaction for: Browse classes and
> structures, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.004 Browse global variables \[N1\]**

*Original checklist line 309*

**BUILD SUB-CHECKPOINTS**

-   Expose files, TUs, symbols, types and project relationships through
    indexed backend queries with stable IDs.

-   Build lazy tree/search navigation; distinguish source, header,
    generated and external files.

-   Test overloaded symbols, duplicate names, large projects and stale
    paths.

> **DELIVERABLE:** A working UI interaction for: Browse global
> variables, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.005 Search symbols \[N1\]**

*Original checklist line 310*

**BUILD SUB-CHECKPOINTS**

-   Expose files, TUs, symbols, types and project relationships through
    indexed backend queries with stable IDs.

-   Build lazy tree/search navigation; distinguish source, header,
    generated and external files.

-   Test overloaded symbols, duplicate names, large projects and stale
    paths.

> **DELIVERABLE:** A working UI interaction for: Search symbols, backed
> by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.006 Search function names and identifiers \[N1\]**

*Original checklist line 311*

**BUILD SUB-CHECKPOINTS**

-   Expose files, TUs, symbols, types and project relationships through
    indexed backend queries with stable IDs.

-   Build lazy tree/search navigation; distinguish source, header,
    generated and external files.

-   Test overloaded symbols, duplicate names, large projects and stale
    paths.

> **DELIVERABLE:** A working UI interaction for: Search function names
> and identifiers, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.007 Navigate directly to source locations \[N1\]**

*Original checklist line 312*

**BUILD SUB-CHECKPOINTS**

-   Expose files, TUs, symbols, types and project relationships through
    indexed backend queries with stable IDs.

-   Build lazy tree/search navigation; distinguish source, header,
    generated and external files.

-   Test overloaded symbols, duplicate names, large projects and stale
    paths.

> **DELIVERABLE:** A working UI interaction for: Navigate directly to
> source locations, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager; R25 clangd Indexing
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

## Function explorer

**11.008 View function definitions \[N1\]**

*Original checklist line 314*

**BUILD SUB-CHECKPOINTS**

-   Expose function signature, definition, parameters, return type,
    callers/callees and memory summary from a single detail endpoint.

-   Link each displayed relationship to evidence edges and source
    ranges.

-   Test overloads, templates, recursion, external declarations and
    indirect calls.

> **DELIVERABLE:** A working UI interaction for: View function
> definitions, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.009 View parameters and return types \[N1\]**

*Original checklist line 315*

**BUILD SUB-CHECKPOINTS**

-   Expose function signature, definition, parameters, return type,
    callers/callees and memory summary from a single detail endpoint.

-   Link each displayed relationship to evidence edges and source
    ranges.

-   Test overloads, templates, recursion, external declarations and
    indirect calls.

> **DELIVERABLE:** A working UI interaction for: View parameters and
> return types, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.010 View callers and callees \[N1\]**

*Original checklist line 316*

**BUILD SUB-CHECKPOINTS**

-   Expose function signature, definition, parameters, return type,
    callers/callees and memory summary from a single detail endpoint.

-   Link each displayed relationship to evidence edges and source
    ranges.

-   Test overloads, templates, recursion, external declarations and
    indirect calls.

> **DELIVERABLE:** A working UI interaction for: View callers and
> callees, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.011 View argument-to-parameter relationships \[N1\]**

*Original checklist line 317*

**BUILD SUB-CHECKPOINTS**

-   Expose function signature, definition, parameters, return type,
    callers/callees and memory summary from a single detail endpoint.

-   Link each displayed relationship to evidence edges and source
    ranges.

-   Test overloads, templates, recursion, external declarations and
    indirect calls.

> **DELIVERABLE:** A working UI interaction for: View
> argument-to-parameter relationships, backed by a tested query/API and
> source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.012 View function memory effects \[N1\]**

*Original checklist line 318*

**BUILD SUB-CHECKPOINTS**

-   Expose function signature, definition, parameters, return type,
    callers/callees and memory summary from a single detail endpoint.

-   Link each displayed relationship to evidence edges and source
    ranges.

-   Test overloads, templates, recursion, external declarations and
    indirect calls.

> **DELIVERABLE:** A working UI interaction for: View function memory
> effects, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.013 View function summaries \[N1\]**

*Original checklist line 319*

**BUILD SUB-CHECKPOINTS**

-   Expose function signature, definition, parameters, return type,
    callers/callees and memory summary from a single detail endpoint.

-   Link each displayed relationship to evidence edges and source
    ranges.

-   Test overloads, templates, recursion, external declarations and
    indirect calls.

> **DELIVERABLE:** A working UI interaction for: View function
> summaries, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.014 View indirect-call relationships \[N1\]**

*Original checklist line 320*

**BUILD SUB-CHECKPOINTS**

-   Expose function signature, definition, parameters, return type,
    callers/callees and memory summary from a single detail endpoint.

-   Link each displayed relationship to evidence edges and source
    ranges.

-   Test overloads, templates, recursion, external declarations and
    indirect calls.

> **DELIVERABLE:** A working UI interaction for: View indirect-call
> relationships, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

## Value explorer

**11.015 Select a variable or expression \[N2\]**

*Original checklist line 322*

**BUILD SUB-CHECKPOINTS**

-   Resolve a selected source expression/variable into one or more
    normalized value nodes using AST/source-map identity.

-   Display forward/backward value history, transformations, function
    transfers and sensitive uses with certainty labels.

-   Test scalar, pointer, field, global, ambiguous and unsupported
    values.

> **DELIVERABLE:** A working UI interaction for: Select a variable or
> expression, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.016 Show its origin \[N2\]**

*Original checklist line 323*

**BUILD SUB-CHECKPOINTS**

-   Resolve a selected source expression/variable into one or more
    normalized value nodes using AST/source-map identity.

-   Display forward/backward value history, transformations, function
    transfers and sensitive uses with certainty labels.

-   Test scalar, pointer, field, global, ambiguous and unsupported
    values.

> **DELIVERABLE:** A working UI interaction for: Show its origin, backed
> by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.017 Show assignments and transformations \[N2\]**

*Original checklist line 324*

**BUILD SUB-CHECKPOINTS**

-   Resolve a selected source expression/variable into one or more
    normalized value nodes using AST/source-map identity.

-   Display forward/backward value history, transformations, function
    transfers and sensitive uses with certainty labels.

-   Test scalar, pointer, field, global, ambiguous and unsupported
    values.

> **DELIVERABLE:** A working UI interaction for: Show assignments and
> transformations, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.018 Show function transfers \[N2\]**

*Original checklist line 325*

**BUILD SUB-CHECKPOINTS**

-   Resolve a selected source expression/variable into one or more
    normalized value nodes using AST/source-map identity.

-   Display forward/backward value history, transformations, function
    transfers and sensitive uses with certainty labels.

-   Test scalar, pointer, field, global, ambiguous and unsupported
    values.

> **DELIVERABLE:** A working UI interaction for: Show function
> transfers, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.019 Show memory-mediated relationships \[N2\]**

*Original checklist line 326*

**BUILD SUB-CHECKPOINTS**

-   Resolve a selected source expression/variable into one or more
    normalized value nodes using AST/source-map identity.

-   Display forward/backward value history, transformations, function
    transfers and sensitive uses with certainty labels.

-   Test scalar, pointer, field, global, ambiguous and unsupported
    values.

> **DELIVERABLE:** A working UI interaction for: Show memory-mediated
> relationships, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.020 Show possible destinations \[N2\]**

*Original checklist line 327*

**BUILD SUB-CHECKPOINTS**

-   Resolve a selected source expression/variable into one or more
    normalized value nodes using AST/source-map identity.

-   Display forward/backward value history, transformations, function
    transfers and sensitive uses with certainty labels.

-   Test scalar, pointer, field, global, ambiguous and unsupported
    values.

> **DELIVERABLE:** A working UI interaction for: Show possible
> destinations, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.021 Show sensitive operations influenced by it \[N2\]**

*Original checklist line 328*

**BUILD SUB-CHECKPOINTS**

-   Resolve a selected source expression/variable into one or more
    normalized value nodes using AST/source-map identity.

-   Display forward/backward value history, transformations, function
    transfers and sensitive uses with certainty labels.

-   Test scalar, pointer, field, global, ambiguous and unsupported
    values.

> **DELIVERABLE:** A working UI interaction for: Show sensitive
> operations influenced by it, backed by a tested query/API and source
> navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.022 Filter by function, file, operation, and relationship type
\[N2\]**

*Original checklist line 329*

**BUILD SUB-CHECKPOINTS**

-   Resolve a selected source expression/variable into one or more
    normalized value nodes using AST/source-map identity.

-   Display forward/backward value history, transformations, function
    transfers and sensitive uses with certainty labels.

-   Test scalar, pointer, field, global, ambiguous and unsupported
    values.

> **DELIVERABLE:** A working UI interaction for: Filter by function,
> file, operation, and relationship type, backed by a tested query/API
> and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

## Memory explorer

**11.023 Select a pointer \[N2\]**

*Original checklist line 331*

**BUILD SUB-CHECKPOINTS**

-   Expose memory objects, points-to sets, aliases, reads, writes and
    lifetime events from the normalized query API.

-   Allow expansion from pointer to targets and from object to accesses
    while keeping may/must/unknown status visible.

-   Test single/multiple targets, fields, offsets, frees and unresolved
    aliases.

> **DELIVERABLE:** A working UI interaction for: Select a pointer,
> backed by a tested query/API and source navigation.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.024 Display possible points-to targets \[N2\]**

*Original checklist line 332*

**BUILD SUB-CHECKPOINTS**

-   Expose memory objects, points-to sets, aliases, reads, writes and
    lifetime events from the normalized query API.

-   Allow expansion from pointer to targets and from object to accesses
    while keeping may/must/unknown status visible.

-   Test single/multiple targets, fields, offsets, frees and unresolved
    aliases.

> **DELIVERABLE:** A working UI interaction for: Display possible
> points-to targets, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.025 Display aliases \[N2\]**

*Original checklist line 333*

**BUILD SUB-CHECKPOINTS**

-   Expose memory objects, points-to sets, aliases, reads, writes and
    lifetime events from the normalized query API.

-   Allow expansion from pointer to targets and from object to accesses
    while keeping may/must/unknown status visible.

-   Test single/multiple targets, fields, offsets, frees and unresolved
    aliases.

> **DELIVERABLE:** A working UI interaction for: Display aliases, backed
> by a tested query/API and source navigation.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.026 Display reads and writes \[N2\]**

*Original checklist line 334*

**BUILD SUB-CHECKPOINTS**

-   Expose memory objects, points-to sets, aliases, reads, writes and
    lifetime events from the normalized query API.

-   Allow expansion from pointer to targets and from object to accesses
    while keeping may/must/unknown status visible.

-   Test single/multiple targets, fields, offsets, frees and unresolved
    aliases.

> **DELIVERABLE:** A working UI interaction for: Display reads and
> writes, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.027 Display structure fields \[N2\]**

*Original checklist line 335*

**BUILD SUB-CHECKPOINTS**

-   Expose memory objects, points-to sets, aliases, reads, writes and
    lifetime events from the normalized query API.

-   Allow expansion from pointer to targets and from object to accesses
    while keeping may/must/unknown status visible.

-   Test single/multiple targets, fields, offsets, frees and unresolved
    aliases.

> **DELIVERABLE:** A working UI interaction for: Display structure
> fields, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.028 Display pointer chains \[N2\]**

*Original checklist line 336*

**BUILD SUB-CHECKPOINTS**

-   Expose memory objects, points-to sets, aliases, reads, writes and
    lifetime events from the normalized query API.

-   Allow expansion from pointer to targets and from object to accesses
    while keeping may/must/unknown status visible.

-   Test single/multiple targets, fields, offsets, frees and unresolved
    aliases.

> **DELIVERABLE:** A working UI interaction for: Display pointer chains,
> backed by a tested query/API and source navigation.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.029 Display allocation and deallocation relationships \[N2\]**

*Original checklist line 337*

**BUILD SUB-CHECKPOINTS**

-   Expose memory objects, points-to sets, aliases, reads, writes and
    lifetime events from the normalized query API.

-   Allow expansion from pointer to targets and from object to accesses
    while keeping may/must/unknown status visible.

-   Test single/multiple targets, fields, offsets, frees and unresolved
    aliases.

> **DELIVERABLE:** A working UI interaction for: Display allocation and
> deallocation relationships, backed by a tested query/API and source
> navigation.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.030 Display unresolved memory relationships \[N2\]**

*Original checklist line 338*

**BUILD SUB-CHECKPOINTS**

-   Expose memory objects, points-to sets, aliases, reads, writes and
    lifetime events from the normalized query API.

-   Allow expansion from pointer to targets and from object to accesses
    while keeping may/must/unknown status visible.

-   Test single/multiple targets, fields, offsets, frees and unresolved
    aliases.

> **DELIVERABLE:** A working UI interaction for: Display unresolved
> memory relationships, backed by a tested query/API and source
> navigation.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

## Graph visualization

**11.031 Interactive data-flow graphs \[N2\]**

*Original checklist line 340*

**BUILD SUB-CHECKPOINTS**

-   Serialize query results into a graph view model and render with
    Cytoscape.js; keep layout state separate from analysis facts.

-   Implement path highlighting, lazy expansion, source navigation,
    filters and graph truncation indicators.

-   Test cyclic/large graphs, multiple paths, many-to-many edges and
    keyboard-accessible navigation.

> **DELIVERABLE:** A working UI interaction for: Interactive data-flow
> graphs, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.032 Interactive call graphs \[N2\]**

*Original checklist line 341*

**BUILD SUB-CHECKPOINTS**

-   Serialize query results into a graph view model and render with
    Cytoscape.js; keep layout state separate from analysis facts.

-   Implement path highlighting, lazy expansion, source navigation,
    filters and graph truncation indicators.

-   Test cyclic/large graphs, multiple paths, many-to-many edges and
    keyboard-accessible navigation.

> **DELIVERABLE:** A working UI interaction for: Interactive call
> graphs, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.033 Memory relationship graphs \[N2\]**

*Original checklist line 342*

**BUILD SUB-CHECKPOINTS**

-   Serialize query results into a graph view model and render with
    Cytoscape.js; keep layout state separate from analysis facts.

-   Implement path highlighting, lazy expansion, source navigation,
    filters and graph truncation indicators.

-   Test cyclic/large graphs, multiple paths, many-to-many edges and
    keyboard-accessible navigation.

> **DELIVERABLE:** A working UI interaction for: Memory relationship
> graphs, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.034 Validation-to-use graphs \[N2\]**

*Original checklist line 343*

**BUILD SUB-CHECKPOINTS**

-   Serialize query results into a graph view model and render with
    Cytoscape.js; keep layout state separate from analysis facts.

-   Implement path highlighting, lazy expansion, source navigation,
    filters and graph truncation indicators.

-   Test cyclic/large graphs, multiple paths, many-to-many edges and
    keyboard-accessible navigation.

> **DELIVERABLE:** A working UI interaction for: Validation-to-use
> graphs, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.035 Source-to-sink paths \[N2\]**

*Original checklist line 344*

**BUILD SUB-CHECKPOINTS**

-   Serialize query results into a graph view model and render with
    Cytoscape.js; keep layout state separate from analysis facts.

-   Implement path highlighting, lazy expansion, source navigation,
    filters and graph truncation indicators.

-   Test cyclic/large graphs, multiple paths, many-to-many edges and
    keyboard-accessible navigation.

> **DELIVERABLE:** A working UI interaction for: Source-to-sink paths,
> backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.036 Backward and forward navigation \[N2\]**

*Original checklist line 345*

**BUILD SUB-CHECKPOINTS**

-   Serialize query results into a graph view model and render with
    Cytoscape.js; keep layout state separate from analysis facts.

-   Implement path highlighting, lazy expansion, source navigation,
    filters and graph truncation indicators.

-   Test cyclic/large graphs, multiple paths, many-to-many edges and
    keyboard-accessible navigation.

> **DELIVERABLE:** A working UI interaction for: Backward and forward
> navigation, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.037 Expand and collapse functions \[N2\]**

*Original checklist line 346*

**BUILD SUB-CHECKPOINTS**

-   Serialize query results into a graph view model and render with
    Cytoscape.js; keep layout state separate from analysis facts.

-   Implement path highlighting, lazy expansion, source navigation,
    filters and graph truncation indicators.

-   Test cyclic/large graphs, multiple paths, many-to-many edges and
    keyboard-accessible navigation.

> **DELIVERABLE:** A working UI interaction for: Expand and collapse
> functions, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.038 Navigate from graph edges directly to source code \[N2\]**

*Original checklist line 347*

**BUILD SUB-CHECKPOINTS**

-   Serialize query results into a graph view model and render with
    Cytoscape.js; keep layout state separate from analysis facts.

-   Implement path highlighting, lazy expansion, source navigation,
    filters and graph truncation indicators.

-   Test cyclic/large graphs, multiple paths, many-to-many edges and
    keyboard-accessible navigation.

> **DELIVERABLE:** A working UI interaction for: Navigate from graph
> edges directly to source code, backed by a tested query/API and source
> navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.039 Show the evidence behind each edge \[N2\]**

*Original checklist line 348*

**BUILD SUB-CHECKPOINTS**

-   Serialize query results into a graph view model and render with
    Cytoscape.js; keep layout state separate from analysis facts.

-   Implement path highlighting, lazy expansion, source navigation,
    filters and graph truncation indicators.

-   Test cyclic/large graphs, multiple paths, many-to-many edges and
    keyboard-accessible navigation.

> **DELIVERABLE:** A working UI interaction for: Show the evidence
> behind each edge, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.040 Distinguish possible relationships from definite ones \[N2\]**

*Original checklist line 349*

**BUILD SUB-CHECKPOINTS**

-   Serialize query results into a graph view model and render with
    Cytoscape.js; keep layout state separate from analysis facts.

-   Implement path highlighting, lazy expansion, source navigation,
    filters and graph truncation indicators.

-   Test cyclic/large graphs, multiple paths, many-to-many edges and
    keyboard-accessible navigation.

> **DELIVERABLE:** A working UI interaction for: Distinguish possible
> relationships from definite ones, backed by a tested query/API and
> source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.041 Filter and simplify large graphs \[N2\]**

*Original checklist line 350*

**BUILD SUB-CHECKPOINTS**

-   Serialize query results into a graph view model and render with
    Cytoscape.js; keep layout state separate from analysis facts.

-   Implement path highlighting, lazy expansion, source navigation,
    filters and graph truncation indicators.

-   Test cyclic/large graphs, multiple paths, many-to-many edges and
    keyboard-accessible navigation.

> **DELIVERABLE:** A working UI interaction for: Filter and simplify
> large graphs, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

**11.042 Compare multiple potential paths \[N2\]**

*Original checklist line 351*

**BUILD SUB-CHECKPOINTS**

-   Serialize query results into a graph view model and render with
    Cytoscape.js; keep layout state separate from analysis facts.

-   Implement path highlighting, lazy expansion, source navigation,
    filters and graph truncation indicators.

-   Test cyclic/large graphs, multiple paths, many-to-many edges and
    keyboard-accessible navigation.

> **DELIVERABLE:** A working UI interaction for: Compare multiple
> potential paths, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N2:** Graph widgets are reusable; the novel product
> behavior is interactive exploration over our normalized provenance and
> uncertainty facts.

## Finding explorer

**11.043 List findings \[N1\]**

*Original checklist line 353*

**BUILD SUB-CHECKPOINTS**

-   Define finding records with stable IDs, rule, severity, confidence,
    source/sink, evidence graph and status.

-   Implement persistence, review status, notes and suppression reasons
    without discarding original evidence.

-   Test finding identity across rescans and export to SARIF.

> **DELIVERABLE:** A working UI interaction for: List findings, backed
> by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.044 Display severity and confidence \[N1\]**

*Original checklist line 354*

**BUILD SUB-CHECKPOINTS**

-   Define finding records with stable IDs, rule, severity, confidence,
    source/sink, evidence graph and status.

-   Implement persistence, review status, notes and suppression reasons
    without discarding original evidence.

-   Test finding identity across rescans and export to SARIF.

> **DELIVERABLE:** A working UI interaction for: Display severity and
> confidence, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.045 Display source and sink \[N1\]**

*Original checklist line 355*

**BUILD SUB-CHECKPOINTS**

-   Define finding records with stable IDs, rule, severity, confidence,
    source/sink, evidence graph and status.

-   Implement persistence, review status, notes and suppression reasons
    without discarding original evidence.

-   Test finding identity across rescans and export to SARIF.

> **DELIVERABLE:** A working UI interaction for: Display source and
> sink, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.046 Display complete available evidence \[N1\]**

*Original checklist line 356*

**BUILD SUB-CHECKPOINTS**

-   Define finding records with stable IDs, rule, severity, confidence,
    source/sink, evidence graph and status.

-   Implement persistence, review status, notes and suppression reasons
    without discarding original evidence.

-   Test finding identity across rescans and export to SARIF.

> **DELIVERABLE:** A working UI interaction for: Display complete
> available evidence, backed by a tested query/API and source
> navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.047 Show the relevant execution conditions \[N1\]**

*Original checklist line 357*

**BUILD SUB-CHECKPOINTS**

-   Define finding records with stable IDs, rule, severity, confidence,
    source/sink, evidence graph and status.

-   Implement persistence, review status, notes and suppression reasons
    without discarding original evidence.

-   Test finding identity across rescans and export to SARIF.

> **DELIVERABLE:** A working UI interaction for: Show the relevant
> execution conditions, backed by a tested query/API and source
> navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.048 Show unresolved analysis steps \[N1\]**

*Original checklist line 358*

**BUILD SUB-CHECKPOINTS**

-   Define finding records with stable IDs, rule, severity, confidence,
    source/sink, evidence graph and status.

-   Implement persistence, review status, notes and suppression reasons
    without discarding original evidence.

-   Test finding identity across rescans and export to SARIF.

> **DELIVERABLE:** A working UI interaction for: Show unresolved
> analysis steps, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.049 Allow findings to be marked as reviewed \[N1\]**

*Original checklist line 359*

**BUILD SUB-CHECKPOINTS**

-   Define finding records with stable IDs, rule, severity, confidence,
    source/sink, evidence graph and status.

-   Implement persistence, review status, notes and suppression reasons
    without discarding original evidence.

-   Test finding identity across rescans and export to SARIF.

> **DELIVERABLE:** A working UI interaction for: Allow findings to be
> marked as reviewed, backed by a tested query/API and source
> navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.050 Support notes and triage status \[N1\]**

*Original checklist line 360*

**BUILD SUB-CHECKPOINTS**

-   Define finding records with stable IDs, rule, severity, confidence,
    source/sink, evidence graph and status.

-   Implement persistence, review status, notes and suppression reasons
    without discarding original evidence.

-   Test finding identity across rescans and export to SARIF.

> **DELIVERABLE:** A working UI interaction for: Support notes and
> triage status, backed by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**11.051 Export findings \[N1\]**

*Original checklist line 361*

**BUILD SUB-CHECKPOINTS**

-   Define finding records with stable IDs, rule, severity, confidence,
    source/sink, evidence graph and status.

-   Implement persistence, review status, notes and suppression reasons
    without discarding original evidence.

-   Test finding identity across rescans and export to SARIF.

> **DELIVERABLE:** A working UI interaction for: Export findings, backed
> by a tested query/API and source navigation.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

# 12. Performance and scalability

14 checkpoints • Original source lines 362--378

## Performance and scalability

**12.001 Incremental project analysis \[N1\]**

*Original checklist line 365*

**BUILD SUB-CHECKPOINTS**

-   Define dependencies among source files, headers, compile commands,
    symbols, summaries, models and analysis configurations.

-   Cache immutable parse/analysis artifacts and invalidate the smallest
    safe dependency closure after changes.

-   Compare clean and incremental runs to prove equivalent results on a
    fixed corpus.

> **DELIVERABLE:** A measured, configurable implementation of:
> Incremental project analysis, with before/after benchmark and
> result-equivalence check.
>
> **REFERENCES:** R16 CodeChecker; R25 clangd Indexing; R26 LLVM Testing
> Guide / lit / FileCheck; R32 LLVM Passes
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**12.002 Cache parsed translation units \[N1\]**

*Original checklist line 366*

**BUILD SUB-CHECKPOINTS**

-   Define dependencies among source files, headers, compile commands,
    symbols, summaries, models and analysis configurations.

-   Cache immutable parse/analysis artifacts and invalidate the smallest
    safe dependency closure after changes.

-   Compare clean and incremental runs to prove equivalent results on a
    fixed corpus.

> **DELIVERABLE:** A measured, configurable implementation of: Cache
> parsed translation units, with before/after benchmark and
> result-equivalence check.
>
> **REFERENCES:** R01 Clang LibTooling; R02 Clang JSON Compilation
> Database; R03 Clang AST / SourceManager; R25 clangd Indexing
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**12.003 Cache function summaries \[N1\]**

*Original checklist line 367*

**BUILD SUB-CHECKPOINTS**

-   Define dependencies among source files, headers, compile commands,
    symbols, summaries, models and analysis configurations.

-   Cache immutable parse/analysis artifacts and invalidate the smallest
    safe dependency closure after changes.

-   Compare clean and incremental runs to prove equivalent results on a
    fixed corpus.

> **DELIVERABLE:** A measured, configurable implementation of: Cache
> function summaries, with before/after benchmark and result-equivalence
> check.
>
> **REFERENCES:** R16 CodeChecker; R25 clangd Indexing; R26 LLVM Testing
> Guide / lit / FileCheck; R32 LLVM Passes
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**12.004 Cache analysis results \[N1\]**

*Original checklist line 368*

**BUILD SUB-CHECKPOINTS**

-   Define dependencies among source files, headers, compile commands,
    symbols, summaries, models and analysis configurations.

-   Cache immutable parse/analysis artifacts and invalidate the smallest
    safe dependency closure after changes.

-   Compare clean and incremental runs to prove equivalent results on a
    fixed corpus.

> **DELIVERABLE:** A measured, configurable implementation of: Cache
> analysis results, with before/after benchmark and result-equivalence
> check.
>
> **REFERENCES:** R16 CodeChecker; R25 clangd Indexing; R26 LLVM Testing
> Guide / lit / FileCheck; R32 LLVM Passes
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**12.005 Parallelize independent analysis tasks \[N1\]**

*Original checklist line 369*

**BUILD SUB-CHECKPOINTS**

-   Identify independent stages such as TU parsing, local CFG extraction
    and independent function summaries.

-   Use bounded worker pools with deterministic merging; keep global
    fixed-point updates coordinated.

-   Compare results at one and multiple worker counts and test
    cancellation/failure.

> **DELIVERABLE:** A measured, configurable implementation of:
> Parallelize independent analysis tasks, with before/after benchmark
> and result-equivalence check.
>
> **REFERENCES:** R16 CodeChecker; R25 clangd Indexing; R26 LLVM Testing
> Guide / lit / FileCheck; R32 LLVM Passes
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**12.006 Avoid unnecessary whole-program recomputation \[N1\]**

*Original checklist line 370*

**BUILD SUB-CHECKPOINTS**

-   Define dependencies among source files, headers, compile commands,
    symbols, summaries, models and analysis configurations.

-   Cache immutable parse/analysis artifacts and invalidate the smallest
    safe dependency closure after changes.

-   Compare clean and incremental runs to prove equivalent results on a
    fixed corpus.

> **DELIVERABLE:** A measured, configurable implementation of: Avoid
> unnecessary whole-program recomputation, with before/after benchmark
> and result-equivalence check.
>
> **REFERENCES:** R03 Clang AST / SourceManager; R04 LLVM Language
> Reference; R05 LLVM MemorySSA; R25 clangd Indexing
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**12.007 Support configurable analysis budgets \[N1\]**

*Original checklist line 371*

**BUILD SUB-CHECKPOINTS**

-   Expose the resource/precision setting with explicit units, defaults
    and documented effects on result completeness.

-   Instrument solver iterations, graph size, queue depth, wall time and
    peak memory; write budget exhaustion into evidence.

-   Benchmark fixed project sizes and ensure truncated runs are labelled
    incomplete.

> **DELIVERABLE:** A measured, configurable implementation of: Support
> configurable analysis budgets, with before/after benchmark and
> result-equivalence check.
>
> **REFERENCES:** R16 CodeChecker; R25 clangd Indexing; R26 LLVM Testing
> Guide / lit / FileCheck; R32 LLVM Passes
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**12.008 Support configurable context sensitivity \[N1\]**

*Original checklist line 372*

**BUILD SUB-CHECKPOINTS**

-   Expose the resource/precision setting with explicit units, defaults
    and documented effects on result completeness.

-   Instrument solver iterations, graph size, queue depth, wall time and
    peak memory; write budget exhaustion into evidence.

-   Benchmark fixed project sizes and ensure truncated runs are labelled
    incomplete.

> **DELIVERABLE:** A measured, configurable implementation of: Support
> configurable context sensitivity, with before/after benchmark and
> result-equivalence check.
>
> **REFERENCES:** R16 CodeChecker; R25 clangd Indexing; R26 LLVM Testing
> Guide / lit / FileCheck; R32 LLVM Passes
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**12.009 Bound recursive analysis safely \[N1\]**

*Original checklist line 373*

**BUILD SUB-CHECKPOINTS**

-   Expose the resource/precision setting with explicit units, defaults
    and documented effects on result completeness.

-   Instrument solver iterations, graph size, queue depth, wall time and
    peak memory; write budget exhaustion into evidence.

-   Benchmark fixed project sizes and ensure truncated runs are labelled
    incomplete.

> **DELIVERABLE:** A measured, configurable implementation of: Bound
> recursive analysis safely, with before/after benchmark and
> result-equivalence check.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**12.010 Manage graph memory consumption \[N1\]**

*Original checklist line 374*

**BUILD SUB-CHECKPOINTS**

-   Expose the resource/precision setting with explicit units, defaults
    and documented effects on result completeness.

-   Instrument solver iterations, graph size, queue depth, wall time and
    peak memory; write budget exhaustion into evidence.

-   Benchmark fixed project sizes and ensure truncated runs are labelled
    incomplete.

> **DELIVERABLE:** A measured, configurable implementation of: Manage
> graph memory consumption, with before/after benchmark and
> result-equivalence check.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**12.011 Support large codebases \[N1\]**

*Original checklist line 375*

**BUILD SUB-CHECKPOINTS**

-   Expose the resource/precision setting with explicit units, defaults
    and documented effects on result completeness.

-   Instrument solver iterations, graph size, queue depth, wall time and
    peak memory; write budget exhaustion into evidence.

-   Benchmark fixed project sizes and ensure truncated runs are labelled
    incomplete.

> **DELIVERABLE:** A measured, configurable implementation of: Support
> large codebases, with before/after benchmark and result-equivalence
> check.
>
> **REFERENCES:** R16 CodeChecker; R25 clangd Indexing; R26 LLVM Testing
> Guide / lit / FileCheck; R32 LLVM Passes
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**12.012 Profile CPU and memory usage \[N1\]**

*Original checklist line 376*

**BUILD SUB-CHECKPOINTS**

-   Expose the resource/precision setting with explicit units, defaults
    and documented effects on result completeness.

-   Instrument solver iterations, graph size, queue depth, wall time and
    peak memory; write budget exhaustion into evidence.

-   Benchmark fixed project sizes and ensure truncated runs are labelled
    incomplete.

> **DELIVERABLE:** A measured, configurable implementation of: Profile
> CPU and memory usage, with before/after benchmark and
> result-equivalence check.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**12.013 Provide progress and analysis diagnostics \[N1\]**

*Original checklist line 377*

**BUILD SUB-CHECKPOINTS**

-   Expose the resource/precision setting with explicit units, defaults
    and documented effects on result completeness.

-   Instrument solver iterations, graph size, queue depth, wall time and
    peak memory; write budget exhaustion into evidence.

-   Benchmark fixed project sizes and ensure truncated runs are labelled
    incomplete.

> **DELIVERABLE:** A measured, configurable implementation of: Provide
> progress and analysis diagnostics, with before/after benchmark and
> result-equivalence check.
>
> **REFERENCES:** R16 CodeChecker; R25 clangd Indexing; R26 LLVM Testing
> Guide / lit / FileCheck; R32 LLVM Passes
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**12.014 Allow selective analysis of functions or files \[N1\]**

*Original checklist line 378*

**BUILD SUB-CHECKPOINTS**

-   Expose the resource/precision setting with explicit units, defaults
    and documented effects on result completeness.

-   Instrument solver iterations, graph size, queue depth, wall time and
    peak memory; write budget exhaustion into evidence.

-   Benchmark fixed project sizes and ensure truncated runs are labelled
    incomplete.

> **DELIVERABLE:** A measured, configurable implementation of: Allow
> selective analysis of functions or files, with before/after benchmark
> and result-equivalence check.
>
> **REFERENCES:** R16 CodeChecker; R25 clangd Indexing; R26 LLVM Testing
> Guide / lit / FileCheck; R32 LLVM Passes
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

# 13. CLI, configuration, and integrations

15 checkpoints • Original source lines 379--395

## CLI, configuration, and integrations

**13.001 CLI project scanning \[N1\]**

*Original checklist line 381*

**BUILD SUB-CHECKPOINTS**

-   Define stable command names, flags, exit codes and structured
    diagnostics for scan, query and export operations.

-   Route commands through the same analysis/query service used by the
    GUI.

-   Test success, invalid input, analysis failure, cancellation and
    nonzero exit status.

> **DELIVERABLE:** A versioned CLI/configuration/API feature for: CLI
> project scanning, covered by an integration test.
>
> **REFERENCES:** R16 CodeChecker; R17 SARIF 2.1.0; R31 clangd /
> Language Server Protocol
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**13.002 CLI function and symbol queries \[N1\]**

*Original checklist line 382*

**BUILD SUB-CHECKPOINTS**

-   Define stable command names, flags, exit codes and structured
    diagnostics for scan, query and export operations.

-   Route commands through the same analysis/query service used by the
    GUI.

-   Test success, invalid input, analysis failure, cancellation and
    nonzero exit status.

> **DELIVERABLE:** A versioned CLI/configuration/API feature for: CLI
> function and symbol queries, covered by an integration test.
>
> **REFERENCES:** R16 CodeChecker; R17 SARIF 2.1.0; R31 clangd /
> Language Server Protocol
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**13.003 CLI forward and backward data-flow queries \[N1\]**

*Original checklist line 383*

**BUILD SUB-CHECKPOINTS**

-   Define stable command names, flags, exit codes and structured
    diagnostics for scan, query and export operations.

-   Route commands through the same analysis/query service used by the
    GUI.

-   Test success, invalid input, analysis failure, cancellation and
    nonzero exit status.

> **DELIVERABLE:** A versioned CLI/configuration/API feature for: CLI
> forward and backward data-flow queries, covered by an integration
> test.
>
> **REFERENCES:** R16 CodeChecker; R17 SARIF 2.1.0; R31 clangd /
> Language Server Protocol
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**13.004 CLI points-to and alias queries \[N1\]**

*Original checklist line 384*

**BUILD SUB-CHECKPOINTS**

-   Define stable command names, flags, exit codes and structured
    diagnostics for scan, query and export operations.

-   Route commands through the same analysis/query service used by the
    GUI.

-   Test success, invalid input, analysis failure, cancellation and
    nonzero exit status.

> **DELIVERABLE:** A versioned CLI/configuration/API feature for: CLI
> points-to and alias queries, covered by an integration test.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**13.005 CLI finding reports \[N1\]**

*Original checklist line 385*

**BUILD SUB-CHECKPOINTS**

-   Define stable command names, flags, exit codes and structured
    diagnostics for scan, query and export operations.

-   Route commands through the same analysis/query service used by the
    GUI.

-   Test success, invalid input, analysis failure, cancellation and
    nonzero exit status.

> **DELIVERABLE:** A versioned CLI/configuration/API feature for: CLI
> finding reports, covered by an integration test.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**13.006 Configuration file \[N1\]**

*Original checklist line 386*

**BUILD SUB-CHECKPOINTS**

-   Create a versioned schema with typed sections for project settings,
    sources/sinks, summaries, enabled analyses and resource limits.

-   Validate unknown keys, missing fields, defaults and migration
    behavior before starting analysis.

-   Add configuration fixtures for valid, invalid and older-version
    files.

> **DELIVERABLE:** A versioned CLI/configuration/API feature for:
> Configuration file, covered by an integration test.
>
> **REFERENCES:** R16 CodeChecker; R17 SARIF 2.1.0; R31 clangd /
> Language Server Protocol
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**13.007 Configurable source and sink definitions \[N1\]**

*Original checklist line 387*

**BUILD SUB-CHECKPOINTS**

-   Create a versioned schema with typed sections for project settings,
    sources/sinks, summaries, enabled analyses and resource limits.

-   Validate unknown keys, missing fields, defaults and migration
    behavior before starting analysis.

-   Add configuration fixtures for valid, invalid and older-version
    files.

> **DELIVERABLE:** A versioned CLI/configuration/API feature for:
> Configurable source and sink definitions, covered by an integration
> test.
>
> **REFERENCES:** R16 CodeChecker; R17 SARIF 2.1.0; R31 clangd /
> Language Server Protocol
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**13.008 Configurable function summaries \[N1\]**

*Original checklist line 388*

**BUILD SUB-CHECKPOINTS**

-   Create a versioned schema with typed sections for project settings,
    sources/sinks, summaries, enabled analyses and resource limits.

-   Validate unknown keys, missing fields, defaults and migration
    behavior before starting analysis.

-   Add configuration fixtures for valid, invalid and older-version
    files.

> **DELIVERABLE:** A versioned CLI/configuration/API feature for:
> Configurable function summaries, covered by an integration test.
>
> **REFERENCES:** R16 CodeChecker; R17 SARIF 2.1.0; R31 clangd /
> Language Server Protocol
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**13.009 Configurable analysis scope \[N1\]**

*Original checklist line 389*

**BUILD SUB-CHECKPOINTS**

-   Create a versioned schema with typed sections for project settings,
    sources/sinks, summaries, enabled analyses and resource limits.

-   Validate unknown keys, missing fields, defaults and migration
    behavior before starting analysis.

-   Add configuration fixtures for valid, invalid and older-version
    files.

> **DELIVERABLE:** A versioned CLI/configuration/API feature for:
> Configurable analysis scope, covered by an integration test.
>
> **REFERENCES:** R16 CodeChecker; R17 SARIF 2.1.0; R31 clangd /
> Language Server Protocol
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**13.010 JSON output \[N1\]**

*Original checklist line 390*

**BUILD SUB-CHECKPOINTS**

-   Define versioned schemas and stable IDs; use SARIF for findings and
    a documented graph/provenance schema for richer relationships.

-   Implement serializers and validate output against schemas/consumer
    tools.

-   Round-trip representative results and test unknown optional fields.

> **DELIVERABLE:** A versioned CLI/configuration/API feature for: JSON
> output, covered by an integration test.
>
> **REFERENCES:** R16 CodeChecker; R17 SARIF 2.1.0; R31 clangd /
> Language Server Protocol
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**13.011 SARIF output for compatible security tooling \[N1\]**

*Original checklist line 391*

**BUILD SUB-CHECKPOINTS**

-   Define versioned schemas and stable IDs; use SARIF for findings and
    a documented graph/provenance schema for richer relationships.

-   Implement serializers and validate output against schemas/consumer
    tools.

-   Round-trip representative results and test unknown optional fields.

> **DELIVERABLE:** A versioned CLI/configuration/API feature for: SARIF
> output for compatible security tooling, covered by an integration
> test.
>
> **REFERENCES:** R16 CodeChecker; R17 SARIF 2.1.0; R31 clangd /
> Language Server Protocol
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**13.012 Graph export \[N1\]**

*Original checklist line 392*

**BUILD SUB-CHECKPOINTS**

-   Define versioned schemas and stable IDs; use SARIF for findings and
    a documented graph/provenance schema for richer relationships.

-   Implement serializers and validate output against schemas/consumer
    tools.

-   Round-trip representative results and test unknown optional fields.

> **DELIVERABLE:** A versioned CLI/configuration/API feature for: Graph
> export, covered by an integration test.
>
> **REFERENCES:** R13 Joern Code Property Graph; R14 Frama-C Scope; R15
> Frama-C Dive; R18 Cytoscape.js
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**13.013 Machine-readable analysis API \[N1\]**

*Original checklist line 393*

**BUILD SUB-CHECKPOINTS**

-   Define versioned schemas and stable IDs; use SARIF for findings and
    a documented graph/provenance schema for richer relationships.

-   Implement serializers and validate output against schemas/consumer
    tools.

-   Round-trip representative results and test unknown optional fields.

> **DELIVERABLE:** A versioned CLI/configuration/API feature for:
> Machine-readable analysis API, covered by an integration test.
>
> **REFERENCES:** R16 CodeChecker; R17 SARIF 2.1.0; R31 clangd /
> Language Server Protocol
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**13.014 IDE integration, potentially VS Code \[N1\]**

*Original checklist line 394*

**BUILD SUB-CHECKPOINTS**

-   Use LSP/clangd for editor navigation or CI artifact formats rather
    than inventing a proprietary integration protocol.

-   Map requests and diagnostics to stable symbol/finding IDs and source
    locations; support cancellation.

-   Demonstrate one end-to-end editor action or CI job consuming SARIF.

> **DELIVERABLE:** A versioned CLI/configuration/API feature for: IDE
> integration, potentially VS Code, covered by an integration test.
>
> **REFERENCES:** R16 CodeChecker; R17 SARIF 2.1.0; R31 clangd /
> Language Server Protocol
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**13.015 CI integration \[N1\]**

*Original checklist line 395*

**BUILD SUB-CHECKPOINTS**

-   Use LSP/clangd for editor navigation or CI artifact formats rather
    than inventing a proprietary integration protocol.

-   Map requests and diagnostics to stable symbol/finding IDs and source
    locations; support cancellation.

-   Demonstrate one end-to-end editor action or CI job consuming SARIF.

> **DELIVERABLE:** A versioned CLI/configuration/API feature for: CI
> integration, covered by an integration test.
>
> **REFERENCES:** R16 CodeChecker; R17 SARIF 2.1.0; R31 clangd /
> Language Server Protocol
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

# 14. Testing, benchmarking, and validation

34 checkpoints • Original source lines 396--436

## Synthetic test suite

**14.001 Basic assignment tests \[N2\]**

*Original checklist line 400*

**BUILD SUB-CHECKPOINTS**

-   Create a minimized source fixture with an expected
    relationship/result and a safe or unrelated negative control.

-   Run it in CI with lit/FileCheck or a structured fact assertion and
    pin compiler/backend versions.

-   Retain every discovered false positive/negative as a permanent
    regression case.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: Basic
> assignment tests, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.002 Function argument and return tests \[N2\]**

*Original checklist line 401*

**BUILD SUB-CHECKPOINTS**

-   Create a minimized source fixture with an expected
    relationship/result and a safe or unrelated negative control.

-   Run it in CI with lit/FileCheck or a structured fact assertion and
    pin compiler/backend versions.

-   Retain every discovered false positive/negative as a permanent
    regression case.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: Function
> argument and return tests, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.003 Pointer aliasing tests \[N2\]**

*Original checklist line 402*

**BUILD SUB-CHECKPOINTS**

-   Create a minimized source fixture with an expected
    relationship/result and a safe or unrelated negative control.

-   Run it in CI with lit/FileCheck or a structured fact assertion and
    pin compiler/backend versions.

-   Retain every discovered false positive/negative as a permanent
    regression case.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: Pointer
> aliasing tests, with labelled expected results.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.004 Pointer-to-pointer tests \[N2\]**

*Original checklist line 403*

**BUILD SUB-CHECKPOINTS**

-   Create a minimized source fixture with an expected
    relationship/result and a safe or unrelated negative control.

-   Run it in CI with lit/FileCheck or a structured fact assertion and
    pin compiler/backend versions.

-   Retain every discovered false positive/negative as a permanent
    regression case.

> **DELIVERABLE:** A reproducible benchmark/test artifact for:
> Pointer-to-pointer tests, with labelled expected results.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.005 Structure-field tests \[N2\]**

*Original checklist line 404*

**BUILD SUB-CHECKPOINTS**

-   Create a minimized source fixture with an expected
    relationship/result and a safe or unrelated negative control.

-   Run it in CI with lit/FileCheck or a structured fact assertion and
    pin compiler/backend versions.

-   Retain every discovered false positive/negative as a permanent
    regression case.

> **DELIVERABLE:** A reproducible benchmark/test artifact for:
> Structure-field tests, with labelled expected results.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.006 Global-state tests \[N2\]**

*Original checklist line 405*

**BUILD SUB-CHECKPOINTS**

-   Create a minimized source fixture with an expected
    relationship/result and a safe or unrelated negative control.

-   Run it in CI with lit/FileCheck or a structured fact assertion and
    pin compiler/backend versions.

-   Retain every discovered false positive/negative as a permanent
    regression case.

> **DELIVERABLE:** A reproducible benchmark/test artifact for:
> Global-state tests, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.007 Heap-memory tests \[N2\]**

*Original checklist line 406*

**BUILD SUB-CHECKPOINTS**

-   Create a minimized source fixture with an expected
    relationship/result and a safe or unrelated negative control.

-   Run it in CI with lit/FileCheck or a structured fact assertion and
    pin compiler/backend versions.

-   Retain every discovered false positive/negative as a permanent
    regression case.

> **DELIVERABLE:** A reproducible benchmark/test artifact for:
> Heap-memory tests, with labelled expected results.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.008 Function-pointer tests \[N2\]**

*Original checklist line 407*

**BUILD SUB-CHECKPOINTS**

-   Create a minimized source fixture with an expected
    relationship/result and a safe or unrelated negative control.

-   Run it in CI with lit/FileCheck or a structured fact assertion and
    pin compiler/backend versions.

-   Retain every discovered false positive/negative as a permanent
    regression case.

> **DELIVERABLE:** A reproducible benchmark/test artifact for:
> Function-pointer tests, with labelled expected results.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.009 Virtual-dispatch tests \[N2\]**

*Original checklist line 408*

**BUILD SUB-CHECKPOINTS**

-   Create a minimized source fixture with an expected
    relationship/result and a safe or unrelated negative control.

-   Run it in CI with lit/FileCheck or a structured fact assertion and
    pin compiler/backend versions.

-   Retain every discovered false positive/negative as a permanent
    regression case.

> **DELIVERABLE:** A reproducible benchmark/test artifact for:
> Virtual-dispatch tests, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.010 Callback tests \[N2\]**

*Original checklist line 409*

**BUILD SUB-CHECKPOINTS**

-   Create a minimized source fixture with an expected
    relationship/result and a safe or unrelated negative control.

-   Run it in CI with lit/FileCheck or a structured fact assertion and
    pin compiler/backend versions.

-   Retain every discovered false positive/negative as a permanent
    regression case.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: Callback
> tests, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.011 Recursion tests \[N2\]**

*Original checklist line 410*

**BUILD SUB-CHECKPOINTS**

-   Create a minimized source fixture with an expected
    relationship/result and a safe or unrelated negative control.

-   Run it in CI with lit/FileCheck or a structured fact assertion and
    pin compiler/backend versions.

-   Retain every discovered false positive/negative as a permanent
    regression case.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: Recursion
> tests, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.012 Control-flow tests \[N2\]**

*Original checklist line 411*

**BUILD SUB-CHECKPOINTS**

-   Create a minimized source fixture with an expected
    relationship/result and a safe or unrelated negative control.

-   Run it in CI with lit/FileCheck or a structured fact assertion and
    pin compiler/backend versions.

-   Retain every discovered false positive/negative as a permanent
    regression case.

> **DELIVERABLE:** A reproducible benchmark/test artifact for:
> Control-flow tests, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.013 Validation tests \[N2\]**

*Original checklist line 412*

**BUILD SUB-CHECKPOINTS**

-   Create a minimized source fixture with an expected
    relationship/result and a safe or unrelated negative control.

-   Run it in CI with lit/FileCheck or a structured fact assertion and
    pin compiler/backend versions.

-   Retain every discovered false positive/negative as a permanent
    regression case.

> **DELIVERABLE:** A reproducible benchmark/test artifact for:
> Validation tests, with labelled expected results.
>
> **REFERENCES:** R09 Clang Static Analyzer; R10 Clang FlowSensitive
> Dataflow; R12 IKOS; R22 Z3
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.014 Unknown-function tests \[N2\]**

*Original checklist line 413*

**BUILD SUB-CHECKPOINTS**

-   Create a minimized source fixture with an expected
    relationship/result and a safe or unrelated negative control.

-   Run it in CI with lit/FileCheck or a structured fact assertion and
    pin compiler/backend versions.

-   Retain every discovered false positive/negative as a permanent
    regression case.

> **DELIVERABLE:** A reproducible benchmark/test artifact for:
> Unknown-function tests, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.015 Negative tests for unrelated values \[N2\]**

*Original checklist line 414*

**BUILD SUB-CHECKPOINTS**

-   Create a minimized source fixture with an expected
    relationship/result and a safe or unrelated negative control.

-   Run it in CI with lit/FileCheck or a structured fact assertion and
    pin compiler/backend versions.

-   Retain every discovered false positive/negative as a permanent
    regression case.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: Negative
> tests for unrelated values, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.016 Tests for uncertainty and truncation \[N2\]**

*Original checklist line 415*

**BUILD SUB-CHECKPOINTS**

-   Create a minimized source fixture with an expected
    relationship/result and a safe or unrelated negative control.

-   Run it in CI with lit/FileCheck or a structured fact assertion and
    pin compiler/backend versions.

-   Retain every discovered false positive/negative as a permanent
    regression case.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: Tests for
> uncertainty and truncation, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

## Comparative testing

**14.017 Establish a baseline using Nyx \[N1\]**

*Original checklist line 417*

**BUILD SUB-CHECKPOINTS**

-   Pin tool versions/options and run Nyx, CodeQL, SVF, Clang Static
    Analyzer or other selected baselines on identical project/build
    inputs.

-   Normalize results while recording tool-specific semantics; classify
    each case as found, missed, unsupported or unresolved.

-   Publish invocation logs, raw outputs and a disagreement report.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: Establish
> a baseline using Nyx, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**14.018 Compare results with CodeQL \[N1\]**

*Original checklist line 418*

**BUILD SUB-CHECKPOINTS**

-   Pin tool versions/options and run Nyx, CodeQL, SVF, Clang Static
    Analyzer or other selected baselines on identical project/build
    inputs.

-   Normalize results while recording tool-specific semantics; classify
    each case as found, missed, unsupported or unresolved.

-   Publish invocation logs, raw outputs and a disagreement report.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: Compare
> results with CodeQL, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**14.019 Compare relevant pointer-analysis behavior with SVF \[N1\]**

*Original checklist line 419*

**BUILD SUB-CHECKPOINTS**

-   Pin tool versions/options and run Nyx, CodeQL, SVF, Clang Static
    Analyzer or other selected baselines on identical project/build
    inputs.

-   Normalize results while recording tool-specific semantics; classify
    each case as found, missed, unsupported or unresolved.

-   Publish invocation logs, raw outputs and a disagreement report.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: Compare
> relevant pointer-analysis behavior with SVF, with labelled expected
> results.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**14.020 Compare selected diagnostics with Clang Static Analyzer
\[N1\]**

*Original checklist line 420*

**BUILD SUB-CHECKPOINTS**

-   Pin tool versions/options and run Nyx, CodeQL, SVF, Clang Static
    Analyzer or other selected baselines on identical project/build
    inputs.

-   Normalize results while recording tool-specific semantics; classify
    each case as found, missed, unsupported or unresolved.

-   Publish invocation logs, raw outputs and a disagreement report.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: Compare
> selected diagnostics with Clang Static Analyzer, with labelled
> expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**14.021 Explain disagreements between tools \[N1\]**

*Original checklist line 421*

**BUILD SUB-CHECKPOINTS**

-   Pin tool versions/options and run Nyx, CodeQL, SVF, Clang Static
    Analyzer or other selected baselines on identical project/build
    inputs.

-   Normalize results while recording tool-specific semantics; classify
    each case as found, missed, unsupported or unresolved.

-   Publish invocation logs, raw outputs and a disagreement report.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: Explain
> disagreements between tools, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**14.022 Record false positives \[N1\]**

*Original checklist line 422*

**BUILD SUB-CHECKPOINTS**

-   Create a minimized source fixture with an expected
    relationship/result and a safe or unrelated negative control.

-   Run it in CI with lit/FileCheck or a structured fact assertion and
    pin compiler/backend versions.

-   Retain every discovered false positive/negative as a permanent
    regression case.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: Record
> false positives, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**14.023 Record missed relationships \[N1\]**

*Original checklist line 423*

**BUILD SUB-CHECKPOINTS**

-   Create a minimized source fixture with an expected
    relationship/result and a safe or unrelated negative control.

-   Run it in CI with lit/FileCheck or a structured fact assertion and
    pin compiler/backend versions.

-   Retain every discovered false positive/negative as a permanent
    regression case.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: Record
> missed relationships, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

**14.024 Measure runtime and memory consumption \[N1\]**

*Original checklist line 424*

**BUILD SUB-CHECKPOINTS**

-   Define metric formulas and ground-truth labels, including how
    unknown/unresolved results are scored.

-   Collect per-feature recall/precision, alias/target coverage,
    unresolved rate, path metrics and resource cost.

-   Generate a reproducible report with dataset version and tool
    configuration.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: Measure
> runtime and memory consumption, with labelled expected results.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** The individual capability has substantial prior
> art. Our contribution is a reliable adapter, C/C++ coverage, tests, or
> integration with the shared provenance model.

## Evaluation metrics

**14.025 Data-flow relationship recall \[N2\]**

*Original checklist line 426*

**BUILD SUB-CHECKPOINTS**

-   Define metric formulas and ground-truth labels, including how
    unknown/unresolved results are scored.

-   Collect per-feature recall/precision, alias/target coverage,
    unresolved rate, path metrics and resource cost.

-   Generate a reproducible report with dataset version and tool
    configuration.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: Data-flow
> relationship recall, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.026 False relationship rate \[N2\]**

*Original checklist line 427*

**BUILD SUB-CHECKPOINTS**

-   Define metric formulas and ground-truth labels, including how
    unknown/unresolved results are scored.

-   Collect per-feature recall/precision, alias/target coverage,
    unresolved rate, path metrics and resource cost.

-   Generate a reproducible report with dataset version and tool
    configuration.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: False
> relationship rate, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.027 Pointer-target precision \[N2\]**

*Original checklist line 428*

**BUILD SUB-CHECKPOINTS**

-   Define metric formulas and ground-truth labels, including how
    unknown/unresolved results are scored.

-   Collect per-feature recall/precision, alias/target coverage,
    unresolved rate, path metrics and resource cost.

-   Generate a reproducible report with dataset version and tool
    configuration.

> **DELIVERABLE:** A reproducible benchmark/test artifact for:
> Pointer-target precision, with labelled expected results.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.028 Indirect-call target coverage \[N2\]**

*Original checklist line 429*

**BUILD SUB-CHECKPOINTS**

-   Define metric formulas and ground-truth labels, including how
    unknown/unresolved results are scored.

-   Collect per-feature recall/precision, alias/target coverage,
    unresolved rate, path metrics and resource cost.

-   Generate a reproducible report with dataset version and tool
    configuration.

> **DELIVERABLE:** A reproducible benchmark/test artifact for:
> Indirect-call target coverage, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.029 Path completeness \[N2\]**

*Original checklist line 430*

**BUILD SUB-CHECKPOINTS**

-   Define metric formulas and ground-truth labels, including how
    unknown/unresolved results are scored.

-   Collect per-feature recall/precision, alias/target coverage,
    unresolved rate, path metrics and resource cost.

-   Generate a reproducible report with dataset version and tool
    configuration.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: Path
> completeness, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.030 Unresolved relationship rate \[N2\]**

*Original checklist line 431*

**BUILD SUB-CHECKPOINTS**

-   Define metric formulas and ground-truth labels, including how
    unknown/unresolved results are scored.

-   Collect per-feature recall/precision, alias/target coverage,
    unresolved rate, path metrics and resource cost.

-   Generate a reproducible report with dataset version and tool
    configuration.

> **DELIVERABLE:** A reproducible benchmark/test artifact for:
> Unresolved relationship rate, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.031 Vulnerability detection precision and recall \[N2\]**

*Original checklist line 432*

**BUILD SUB-CHECKPOINTS**

-   Define metric formulas and ground-truth labels, including how
    unknown/unresolved results are scored.

-   Collect per-feature recall/precision, alias/target coverage,
    unresolved rate, path metrics and resource cost.

-   Generate a reproducible report with dataset version and tool
    configuration.

> **DELIVERABLE:** A reproducible benchmark/test artifact for:
> Vulnerability detection precision and recall, with labelled expected
> results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.032 Analysis time \[N2\]**

*Original checklist line 433*

**BUILD SUB-CHECKPOINTS**

-   Define metric formulas and ground-truth labels, including how
    unknown/unresolved results are scored.

-   Collect per-feature recall/precision, alias/target coverage,
    unresolved rate, path metrics and resource cost.

-   Generate a reproducible report with dataset version and tool
    configuration.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: Analysis
> time, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.033 Peak memory usage \[N2\]**

*Original checklist line 434*

**BUILD SUB-CHECKPOINTS**

-   Define metric formulas and ground-truth labels, including how
    unknown/unresolved results are scored.

-   Collect per-feature recall/precision, alias/target coverage,
    unresolved rate, path metrics and resource cost.

-   Generate a reproducible report with dataset version and tool
    configuration.

> **DELIVERABLE:** A reproducible benchmark/test artifact for: Peak
> memory usage, with labelled expected results.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

**14.034 Incremental-analysis performance \[N2\]**

*Original checklist line 435*

**BUILD SUB-CHECKPOINTS**

-   Define metric formulas and ground-truth labels, including how
    unknown/unresolved results are scored.

-   Collect per-feature recall/precision, alias/target coverage,
    unresolved rate, path metrics and resource cost.

-   Generate a reproducible report with dataset version and tool
    configuration.

> **DELIVERABLE:** A reproducible benchmark/test artifact for:
> Incremental-analysis performance, with labelled expected results.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N2:** Most tests are not novel; a carefully labelled
> C/C++ pointer-and-provenance benchmark can become a distinctive,
> publishable engineering artifact.

# 15. Documentation and engineering quality

14 checkpoints • Original source lines 437--452

## Documentation and engineering quality

**15.001 Architecture documentation \[N1\]**

*Original checklist line 439*

**BUILD SUB-CHECKPOINTS**

-   Write the relevant design/API/feature document alongside the
    implementation, including a runnable example and exact supported
    behavior.

-   Record dependencies, version assumptions, references, known
    limitations and links to the tests that enforce the behavior.

-   Verify the instructions from a clean checkout and keep docs
    synchronized with release changes.

> **DELIVERABLE:** A verified documentation artifact for: Architecture
> documentation, linked to an implementation and regression test.
>
> **REFERENCES:** R26 LLVM Testing Guide / lit / FileCheck; R03 Clang
> AST / SourceManager; R04 LLVM Language Reference
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**15.002 Internal representation documentation \[N1\]**

*Original checklist line 440*

**BUILD SUB-CHECKPOINTS**

-   Write the relevant design/API/feature document alongside the
    implementation, including a runnable example and exact supported
    behavior.

-   Record dependencies, version assumptions, references, known
    limitations and links to the tests that enforce the behavior.

-   Verify the instructions from a clean checkout and keep docs
    synchronized with release changes.

> **DELIVERABLE:** A verified documentation artifact for: Internal
> representation documentation, linked to an implementation and
> regression test.
>
> **REFERENCES:** R26 LLVM Testing Guide / lit / FileCheck; R03 Clang
> AST / SourceManager; R04 LLVM Language Reference
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**15.003 Memory model documentation \[N1\]**

*Original checklist line 441*

**BUILD SUB-CHECKPOINTS**

-   Write the relevant design/API/feature document alongside the
    implementation, including a runnable example and exact supported
    behavior.

-   Record dependencies, version assumptions, references, known
    limitations and links to the tests that enforce the behavior.

-   Verify the instructions from a clean checkout and keep docs
    synchronized with release changes.

> **DELIVERABLE:** A verified documentation artifact for: Memory model
> documentation, linked to an implementation and regression test.
>
> **REFERENCES:** R05 LLVM MemorySSA; R06 LLVM Alias Analysis; R07 SVF;
> R08 PhASAR
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**15.004 Points-to analysis documentation \[N1\]**

*Original checklist line 442*

**BUILD SUB-CHECKPOINTS**

-   Write the relevant design/API/feature document alongside the
    implementation, including a runnable example and exact supported
    behavior.

-   Record dependencies, version assumptions, references, known
    limitations and links to the tests that enforce the behavior.

-   Verify the instructions from a clean checkout and keep docs
    synchronized with release changes.

> **DELIVERABLE:** A verified documentation artifact for: Points-to
> analysis documentation, linked to an implementation and regression
> test.
>
> **REFERENCES:** R26 LLVM Testing Guide / lit / FileCheck; R03 Clang
> AST / SourceManager; R04 LLVM Language Reference
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**15.005 Data-flow semantics documentation \[N1\]**

*Original checklist line 443*

**BUILD SUB-CHECKPOINTS**

-   Write the relevant design/API/feature document alongside the
    implementation, including a runnable example and exact supported
    behavior.

-   Record dependencies, version assumptions, references, known
    limitations and links to the tests that enforce the behavior.

-   Verify the instructions from a clean checkout and keep docs
    synchronized with release changes.

> **DELIVERABLE:** A verified documentation artifact for: Data-flow
> semantics documentation, linked to an implementation and regression
> test.
>
> **REFERENCES:** R26 LLVM Testing Guide / lit / FileCheck; R03 Clang
> AST / SourceManager; R04 LLVM Language Reference
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**15.006 Function-summary format specification \[N1\]**

*Original checklist line 444*

**BUILD SUB-CHECKPOINTS**

-   Write the relevant design/API/feature document alongside the
    implementation, including a runnable example and exact supported
    behavior.

-   Record dependencies, version assumptions, references, known
    limitations and links to the tests that enforce the behavior.

-   Verify the instructions from a clean checkout and keep docs
    synchronized with release changes.

> **DELIVERABLE:** A verified documentation artifact for:
> Function-summary format specification, linked to an implementation and
> regression test.
>
> **REFERENCES:** R26 LLVM Testing Guide / lit / FileCheck; R03 Clang
> AST / SourceManager; R04 LLVM Language Reference
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**15.007 Security rule documentation \[N1\]**

*Original checklist line 445*

**BUILD SUB-CHECKPOINTS**

-   Write the relevant design/API/feature document alongside the
    implementation, including a runnable example and exact supported
    behavior.

-   Record dependencies, version assumptions, references, known
    limitations and links to the tests that enforce the behavior.

-   Verify the instructions from a clean checkout and keep docs
    synchronized with release changes.

> **DELIVERABLE:** A verified documentation artifact for: Security rule
> documentation, linked to an implementation and regression test.
>
> **REFERENCES:** R26 LLVM Testing Guide / lit / FileCheck; R03 Clang
> AST / SourceManager; R04 LLVM Language Reference
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**15.008 Supported-language-feature documentation \[N1\]**

*Original checklist line 446*

**BUILD SUB-CHECKPOINTS**

-   Write the relevant design/API/feature document alongside the
    implementation, including a runnable example and exact supported
    behavior.

-   Record dependencies, version assumptions, references, known
    limitations and links to the tests that enforce the behavior.

-   Verify the instructions from a clean checkout and keep docs
    synchronized with release changes.

> **DELIVERABLE:** A verified documentation artifact for:
> Supported-language-feature documentation, linked to an implementation
> and regression test.
>
> **REFERENCES:** R26 LLVM Testing Guide / lit / FileCheck; R03 Clang
> AST / SourceManager; R04 LLVM Language Reference
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**15.009 Known limitations documentation \[N1\]**

*Original checklist line 447*

**BUILD SUB-CHECKPOINTS**

-   Write the relevant design/API/feature document alongside the
    implementation, including a runnable example and exact supported
    behavior.

-   Record dependencies, version assumptions, references, known
    limitations and links to the tests that enforce the behavior.

-   Verify the instructions from a clean checkout and keep docs
    synchronized with release changes.

> **DELIVERABLE:** A verified documentation artifact for: Known
> limitations documentation, linked to an implementation and regression
> test.
>
> **REFERENCES:** R26 LLVM Testing Guide / lit / FileCheck; R03 Clang
> AST / SourceManager; R04 LLVM Language Reference
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**15.010 Reproducible benchmark instructions \[N1\]**

*Original checklist line 448*

**BUILD SUB-CHECKPOINTS**

-   Write the relevant design/API/feature document alongside the
    implementation, including a runnable example and exact supported
    behavior.

-   Record dependencies, version assumptions, references, known
    limitations and links to the tests that enforce the behavior.

-   Verify the instructions from a clean checkout and keep docs
    synchronized with release changes.

> **DELIVERABLE:** A verified documentation artifact for: Reproducible
> benchmark instructions, linked to an implementation and regression
> test.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**15.011 Installation and build instructions \[N1\]**

*Original checklist line 449*

**BUILD SUB-CHECKPOINTS**

-   Write the relevant design/API/feature document alongside the
    implementation, including a runnable example and exact supported
    behavior.

-   Record dependencies, version assumptions, references, known
    limitations and links to the tests that enforce the behavior.

-   Verify the instructions from a clean checkout and keep docs
    synchronized with release changes.

> **DELIVERABLE:** A verified documentation artifact for: Installation
> and build instructions, linked to an implementation and regression
> test.
>
> **REFERENCES:** R26 LLVM Testing Guide / lit / FileCheck; R03 Clang
> AST / SourceManager; R04 LLVM Language Reference
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**15.012 Example projects \[N1\]**

*Original checklist line 450*

**BUILD SUB-CHECKPOINTS**

-   Write the relevant design/API/feature document alongside the
    implementation, including a runnable example and exact supported
    behavior.

-   Record dependencies, version assumptions, references, known
    limitations and links to the tests that enforce the behavior.

-   Verify the instructions from a clean checkout and keep docs
    synchronized with release changes.

> **DELIVERABLE:** A verified documentation artifact for: Example
> projects, linked to an implementation and regression test.
>
> **REFERENCES:** R26 LLVM Testing Guide / lit / FileCheck; R03 Clang
> AST / SourceManager; R04 LLVM Language Reference
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**15.013 Technical design decisions \[N1\]**

*Original checklist line 451*

**BUILD SUB-CHECKPOINTS**

-   Write the relevant design/API/feature document alongside the
    implementation, including a runnable example and exact supported
    behavior.

-   Record dependencies, version assumptions, references, known
    limitations and links to the tests that enforce the behavior.

-   Verify the instructions from a clean checkout and keep docs
    synchronized with release changes.

> **DELIVERABLE:** A verified documentation artifact for: Technical
> design decisions, linked to an implementation and regression test.
>
> **REFERENCES:** R26 LLVM Testing Guide / lit / FileCheck; R03 Clang
> AST / SourceManager; R04 LLVM Language Reference
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

**15.014 Regression test documentation \[N1\]**

*Original checklist line 452*

**BUILD SUB-CHECKPOINTS**

-   Write the relevant design/API/feature document alongside the
    implementation, including a runnable example and exact supported
    behavior.

-   Record dependencies, version assumptions, references, known
    limitations and links to the tests that enforce the behavior.

-   Verify the instructions from a clean checkout and keep docs
    synchronized with release changes.

> **DELIVERABLE:** A verified documentation artifact for: Regression
> test documentation, linked to an implementation and regression test.
>
> **REFERENCES:** R20 NIST Juliet C/C++ 1.3; R21 SV-COMP; R26 LLVM
> Testing Guide / lit / FileCheck; R27 Nyx repository
>
> **NOVELTY --- N1:** Primarily engineering integration and
> productization; no algorithmic novelty is expected.

# Integration order and release gates

This is a dependency-aware execution order. It does not replace the
original sequential checklist; it explains which milestones must exist
before later checkpoints can be meaningfully completed.

**Gate 0 --- backend compatibility** --- Pin Clang/LLVM and select SVF
or PhASAR using the compatibility spike. Record license and dependency
obligations.

**Gate 1 --- source truth** --- Project ingestion, compile database
handling, AST, CFG, LLVM IR and reliable source mapping work on a real
project.

**Gate 2 --- memory facts** --- The selected engine emits tested
points-to, alias, field, load/store and interprocedural facts.
Uncertainty is represented.

**Gate 3 --- provenance core** --- A project-owned graph joins values,
memory objects, calls and source locations. Forward/backward queries
work without the GUI.

**Gate 4 --- semantic properties** --- Path conditions, ranges, nullness
and validation-property transfer are implemented as separate semantic
analyses.

**Gate 5 --- detector layer** --- Security rules are modular queries
over the shared facts. Unknown effects and incomplete paths remain
visible.

**Gate 6 --- investigation UI** --- The graph and source viewer expose
backend evidence, allow arbitrary-value exploration and preserve exact
navigation.

**Gate 7 --- robustness** --- Incremental scans, reproducible
comparisons, benchmarks, configuration, SARIF, docs and CI are complete.

# What should be your own engineering contribution?

-   Project-owned normalized provenance graph spanning source values,
    abstract memory objects, call boundaries and evidence.

-   A unified effect-summary schema for external functions: argument
    reads/writes, return flow, memory effects, pointer retention,
    allocation/deallocation, source/sink behavior and validation
    properties.

-   An explicit certainty/evidence model that distinguishes must, may,
    unknown, unsupported and truncated results.

-   An arbitrary-value and memory-location investigation workflow, not
    restricted to existing vulnerability findings.

-   Validation-to-use property tracking across copies, aliases,
    arithmetic, conversions, function calls and memory operations.

-   A public C/C++ pointer/provenance benchmark with paired positive,
    negative and unresolved tests, compared against Nyx and selected
    established analyzers.

# Important limits on claims

-   Never promise complete enumeration of all runtime paths for
    arbitrary C/C++ programs.

-   Do not equate parser acceptance with semantic coverage by the
    analysis backend.

-   Do not treat a static analyzer finding as proof of exploitability or
    a missing finding as proof of safety.

-   Do not report a path as infeasible unless a supported solver/domain
    actually proves it under recorded assumptions.

-   Do not describe a component as novel merely because it is
    implemented in your own repository; novelty is about the capability
    relative to prior art.

# Source checklist coverage

This blueprint expands all 379 checkbox items from the user-supplied
master checklist, preserving section order and recording the original
checklist line for traceability. Non-checkbox explanatory prose was
retained as section context and architectural guardrails.
