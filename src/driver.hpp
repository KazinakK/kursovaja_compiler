#pragma once

#include "ast.hpp"

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

namespace mini {

struct CompilerOptions {
    std::filesystem::path input_path;
    std::filesystem::path ir_path;
    std::filesystem::path asm_path;
    std::filesystem::path obj_path;
    std::string target_triple = "mipsel-linux-gnu";
    bool emit_ir = true;
    bool emit_asm = true;
    bool emit_obj = true;
    bool trace = false;
    bool no_clang = false;
};

class Driver {
public:
    Program program;
    std::vector<std::string> errors;

    void error(const std::string& message);
    bool parse_file(const std::filesystem::path& path);
    bool compile(const CompilerOptions& options);
};

} // namespace mini

// The generated flex/bison files use this pointer to access the current driver.
extern mini::Driver* g_driver;
