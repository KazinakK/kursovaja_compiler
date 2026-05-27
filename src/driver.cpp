#include "driver.hpp"
#include "sema.hpp"
#include "codegen.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <cstdlib>
#include <cstdio>

int yyparse(void);
extern FILE* yyin;
extern int yylineno;

mini::Driver* g_driver = nullptr;

namespace mini {

namespace {
std::string shell_quote(const std::filesystem::path& path) {
    std::string s = path.string();
    std::string out = "'";
    for (char c : s) {
        if (c == '\'') {
            out += "'\\''";
        } else {
            out.push_back(c);
        }
    }
    out.push_back('\'');
    return out;
}

bool run_command(const std::string& cmd) {
    std::cerr << "+ " << cmd << "\n";
    int rc = std::system(cmd.c_str());
    return rc == 0;
}
} // namespace

void Driver::error(const std::string& message) {
    std::ostringstream os;
    os << "line " << yylineno << ": " << message;
    errors.push_back(os.str());
}

bool Driver::parse_file(const std::filesystem::path& path) {
    errors.clear();
    program.functions.clear();
    yylineno = 1;

    FILE* f = std::fopen(path.string().c_str(), "rb");
    if (!f) {
        errors.push_back("cannot open input file: " + path.string());
        return false;
    }

    yyin = f;
    g_driver = this;
    int rc = yyparse();
    g_driver = nullptr;
    std::fclose(f);

    return rc == 0 && errors.empty();
}

bool Driver::compile(const CompilerOptions& options) {
    if (!parse_file(options.input_path)) {
        return false;
    }

    SemanticAnalyzer sema(*this);
    if (!sema.analyze(program)) {
        return false;
    }

    LlvmIrGenerator irgen(*this, options.target_triple);
    std::string ir = irgen.generate(program);
    if (!errors.empty()) {
        return false;
    }

    if (options.emit_ir) {
        std::ofstream out(options.ir_path);
        if (!out) {
            errors.push_back("cannot write IR file: " + options.ir_path.string());
            return false;
        }
        out << ir;
    }

    if (options.trace) {
        std::cerr << "===== LLVM IR =====\n" << ir << "\n";
    }

    if (options.no_clang) {
        return true;
    }

    if (options.emit_asm) {
        std::string cmd = "clang -target " + options.target_triple +
            " -Wno-override-module -S -x ir " + shell_quote(options.ir_path) +
            " -o " + shell_quote(options.asm_path);
        if (!run_command(cmd)) {
            errors.push_back("clang failed while emitting assembly");
            return false;
        }
    }

    if (options.emit_obj) {
        std::string cmd = "clang -target " + options.target_triple +
            " -Wno-override-module -c -x ir " + shell_quote(options.ir_path) +
            " -o " + shell_quote(options.obj_path);
        if (!run_command(cmd)) {
            errors.push_back("clang failed while emitting object file");
            return false;
        }
    }

    return true;
}

} // namespace mini
