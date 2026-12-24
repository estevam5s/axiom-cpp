#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <cstring>
#include "lexer/Lexer.h"
#include "parser/Parser.h"
#include "semantic/SemanticAnalyzer.h"
#include "codegen/LLVMBackend.h"

namespace axiom {

class Compiler {
private:
    std::unique_ptr<SourceManager> SourceMgr;
    std::unique_ptr<Lexer> LexerPtr;
    std::unique_ptr<Parser> ParserPtr;
    std::unique_ptr<SemanticAnalyzer> SemanticPtr;
    std::unique_ptr<LLVMBackend> BackendPtr;
    
    bool EmitLLVM;
    bool EmitCPP;
    bool Optimize;
    std::string OutputFile;
    std::string TargetTriple;
    int OptimizationLevel;
    
public:
    Compiler() : EmitLLVM(false), EmitCPP(false), Optimize(true), 
                 OptimizationLevel(3), TargetTriple("x86_64-apple-darwin") {}
    
    int compile(const std::string& filename);
    int run(const std::string& filename);
    
    void setEmitLLVM(bool value) { EmitLLVM = value; }
    void setEmitCPP(bool value) { EmitCPP = value; }
    void setOptimize(bool value) { Optimize = value; }
    void setOptimizationLevel(int level) { OptimizationLevel = level; }
    void setOutputFile(const std::string& file) { OutputFile = file; }
    void setTarget(const std::string& triple) { TargetTriple = triple; }
};

int Compiler::compile(const std::string& filename) {
    std::cout << "Axiom++ Compiler v1.0.0" << std::endl;
    std::cout << "Compiling: " << filename << std::endl;
    
    SourceMgr = std::make_unique<SourceManager>();
    if (!SourceMgr->loadFile(filename)) {
        std::cerr << "Error: Cannot open file: " << filename << std::endl;
        return 1;
    }
    
    std::cout << "  [1/5] Lexer... ";
    LexerPtr = std::make_unique<Lexer>(*SourceMgr);
    auto tokens = LexerPtr->tokenize();
    std::cout << "OK (" << tokens.size() << " tokens)" << std::endl;
    
    std::cout << "  [2/5] Parser... ";
    ParserPtr = std::make_unique<Parser>(tokens);
    auto module = ParserPtr->parse();
    if (ParserPtr->hasErrors()) {
        std::cerr << "FAILED" << std::endl;
        for (const auto& err : ParserPtr->getErrors()) {
            std::cerr << "  Error: " << err << std::endl;
        }
        return 1;
    }
    std::cout << "OK" << std::endl;
    
    std::cout << "  [3/5] Semantic Analysis... ";
    SemanticPtr = std::make_unique<SemanticAnalyzer>(*SourceMgr);
    if (!SemanticPtr->analyze(*module)) {
        std::cerr << "FAILED" << std::endl;
        for (const auto& err : SemanticPtr->getErrors()) {
            std::cerr << "  Error: " << err << std::endl;
        }
        return 1;
    }
    std::cout << "OK" << std::endl;
    
    std::cout << "  [4/5] Code Generation... ";
    BackendPtr = std::make_unique<LLVMBackend>(*SourceMgr);
    BackendPtr->setTarget(TargetTriple);
    BackendPtr->setOptimizationLevel(OptimizationLevel);
    
    if (!BackendPtr->generate(*module)) {
        std::cerr << "FAILED" << std::endl;
        return 1;
    }
    std::cout << "OK" << std::endl;
    
    std::cout << "  [5/5] Linking... ";
    if (!BackendPtr->emitBinary(OutputFile.empty() ? "a.out" : OutputFile)) {
        std::cerr << "FAILED" << std::endl;
        return 1;
    }
    std::cout << "OK" << std::endl;
    
    std::cout << "Build complete!" << std::endl;
    return 0;
}

int Compiler::run(const std::string& filename) {
    int result = compile(filename);
    if (result != 0) {
        return result;
    }
    
    std::cout << "\nRunning: " << (OutputFile.empty() ? "a.out" : OutputFile) << std::endl;
    return system((OutputFile.empty() ? "./a.out" : ("./" + OutputFile)).c_str());
}

} // namespace axiom

void printUsage(const char* program) {
    std::cout << "Usage: " << program << " [options] <file.axpp>" << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "  -o <file>         Output file" << std::endl;
    std::cout << "  --emit-llvm       Output LLVM IR" << std::endl;
    std::cout << "  --emit-cpp        Output transpiled C++" << std::endl;
    std::cout << "  --release         Optimized build" << std::endl;
    std::cout << "  -O<level>         Optimization level (0-3)" << std::endl;
    std::cout << "  --target <triple> Target triple" << std::endl;
    std::cout << "  -h, --help        Show this help" << std::endl;
    std::cout << "  -v, --version     Show version" << std::endl;
}

void printVersion() {
    std::cout << "Axiom++ Compiler v1.0.0" << std::endl;
    std::cout << "LLVM: 15.0.0" << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }
    
    axiom::Compiler compiler;
    std::string inputFile;
    
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        
        if (arg == "-o" && i + 1 < argc) {
            compiler.setOutputFile(argv[++i]);
        } else if (arg == "--emit-llvm") {
            compiler.setEmitLLVM(true);
        } else if (arg == "--emit-cpp") {
            compiler.setEmitCPP(true);
        } else if (arg == "--release") {
            compiler.setOptimize(true);
            compiler.setOptimizationLevel(3);
        } else if (arg.rfind("-O", 0) == 0 && arg.length() > 2) {
            compiler.setOptimizationLevel(std::stoi(arg.substr(2)));
        } else if (arg == "--target" && i + 1 < argc) {
            compiler.setTarget(argv[++i]);
        } else if (arg == "-h" || arg == "--help") {
            printUsage(argv[0]);
            return 0;
        } else if (arg == "-v" || arg == "--version") {
            printVersion();
            return 0;
        } else if (arg.rfind("-", 0) != 0) {
            inputFile = arg;
        }
    }
    
    if (inputFile.empty()) {
        std::cerr << "Error: No input file specified" << std::endl;
        return 1;
    }
    
    return compiler.compile(inputFile);
}
