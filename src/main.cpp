#include "driver.hpp"

#include <filesystem>
#include <iostream>
#include <string>

using mini::CompilerOptions;
using mini::Driver;

namespace {
void print_usage(const char* argv0) {
    std::cerr
        << "Usage: " << argv0 << " <input.rsx> [options]\n"
        << "Options:\n"
        << "  --ir <file>       Path for LLVM IR output (.ll)\n"
        << "  --asm <file>      Path for MIPS assembly output (.s)\n"
        << "  --obj <file>      Path for MIPS object output (.o)\n"
        << "  --target <triple> Target triple, default: mipsel-linux-gnu\n"
        << "  --trace           Print generated LLVM IR to stderr\n"
        << "  --no-clang        Stop after writing LLVM IR\n";
}

std::filesystem::path with_ext(std::filesystem::path p, const std::string& ext) {
    p.replace_extension(ext);
    return p;
}
} // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    CompilerOptions opts;
    bool input_set = false;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--help" || arg == "-h") {
            print_usage(argv[0]);
            return 0;
        } else if (arg == "--ir" && i + 1 < argc) {
            opts.ir_path = argv[++i];
        } else if (arg == "--asm" && i + 1 < argc) {
            opts.asm_path = argv[++i];
        } else if ((arg == "--obj" || arg == "-o") && i + 1 < argc) {
            opts.obj_path = argv[++i];
        } else if (arg == "--target" && i + 1 < argc) {
            opts.target_triple = argv[++i];
        } else if (arg == "--trace") {
            opts.trace = true;
        } else if (arg == "--no-clang") {
            opts.no_clang = true;
        } else if (!input_set) {
            opts.input_path = arg;
            input_set = true;
        } else {
            std::cerr << "unknown argument: " << arg << "\n";
            print_usage(argv[0]);
            return 1;
        }
    }

    if (!input_set) {
        print_usage(argv[0]);
        return 1;
    }

    if (opts.ir_path.empty()) {
        opts.ir_path = with_ext(opts.input_path, ".ll");
    }
    if (opts.asm_path.empty()) {
        opts.asm_path = with_ext(opts.input_path, ".mips.s");
    }
    if (opts.obj_path.empty()) {
        opts.obj_path = with_ext(opts.input_path, ".mips.o");
    }

    Driver driver;
    if (!driver.compile(opts)) {
        for (const auto& err : driver.errors) {
            std::cerr << "error: " << err << "\n";
        }
        return 1;
    }

    std::cout << "IR:  " << opts.ir_path << "\n";
    if (!opts.no_clang) {
        std::cout << "ASM: " << opts.asm_path << "\n";
        std::cout << "OBJ: " << opts.obj_path << "\n";
    }
    return 0;
}
