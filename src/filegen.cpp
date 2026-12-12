#include <cstdint>
#include <string>
#include <vector>
#include <cctype>
#include <ranges>

#include <iostream>

#include "../include/filegen.hpp"
#include "../include/enums.hpp"
#include "../include/classes.hpp"

void replaceWithUnderscore(std::string& str) {
    for (auto& i : str) {
        if (i == '.' || i == '/' || i == '\\') i = '_'; 
    }
}

ErrCode generateFiles(const OverallConfig& cfg, std::string& header, std::string& source) {
    header = "";
    source = "";

    // these are used extensively
    const std::size_t version_count = cfg.versions.size();
    const std::size_t function_count = cfg.function_sigs.size();

    // warn for non-GCC-compatible compilers
    

    // add includes
    for (std::size_t i = 0; i < cfg.includes.size(); i++) {
        source += "#include " + cfg.includes[i] + '\n';
    }

    // open namespaces
    source += R"(
namespace smv {
    namespace cpu_check {)";
    
    // if the config has a fallback (scalar) version, remember that, and don't make a support check function for it
    bool has_fallback_version = false;
    if (cfg.versions[version_count - 1].support_macro == "") has_fallback_version = true;

    // calculate the names of the support check functions
    std::size_t check_function_count = has_fallback_version ? (version_count - 1) : version_count;
    std::vector<std::string> names_of_check_functions(check_function_count);
    for (std::size_t i = 0; i < check_function_count; i++) {
        names_of_check_functions[i] = cfg.versions[i].support_flag;
        replaceWithUnderscore(names_of_check_functions[i]); // __builtin_cpu_supports flags use dots, functions replace the dots with underscores
    }

    // make support check functions
    for (std::size_t i = 0; i < check_function_count; i++) {
        source += R"(
        static bool )" + names_of_check_functions[i] + R"(() {
            #ifdef )" + cfg.versions[i].support_macro + R"(
                return true;
            #else
                return __builtin_cpu_supports(")" + cfg.versions[i].support_flag + R"(");
            #endif
        }
)";
    }
    
    // close cpu_check namespace, start namespace for support variables
    source += R"(    } // namespace cpu_check

    namespace support {
)";

    // make support variables
    for (std::size_t i = 0; i < check_function_count; i++) {
        source += R"(        static const bool )" + names_of_check_functions[i] + R"( = cpu_check::)" + names_of_check_functions[i] + R"(();
)";
    }

    // close namespace for support variables
    source += R"(    } // namespace support
} // namespace smv
)";

    // calculate the names of the backend functions (the user should have defined them using macros according to the instructions)
    std::vector<std::vector<std::string>> backend_function_names(function_count, std::vector<std::string>(version_count));
    for (std::size_t i = 0; i < function_count; i++) {
        for (std::size_t j = 0; j < version_count; j++) {
            backend_function_names[i][j] = cfg.versions[j].version_name + '_' + cfg.function_sigs[i].name;
        }
    }

    // define function dispatch pointers
    for (std::size_t i = 0; i < function_count; i++) {
        // make termary support variable check
        std::string ternary_support_check = "";

        for (std::size_t j = check_function_count; j-- > 0;) {
            ternary_support_check += "smv::support::" + names_of_check_functions[j] + " ? ";
            if (j != 0) ternary_support_check += '(';
        }

        for (std::size_t j = 0; j < version_count; j++) {
            ternary_support_check += backend_function_names[i][j];
            if (j == 0) ternary_support_check += " : ";
            else if (j != (version_count - 1))ternary_support_check += ") : ";
        }

        // open function namespaces
        source += '\n';
        for (auto& i : cfg.function_sigs[i].namespaces) {
            source += "namespace " + i + " {\n";
        }

        // declare backend functions according to their names which were calculated earlier
        for (std::size_t j = 0; j < version_count; j++) {
            source += "    " + cfg.function_sigs[i].return_type + ' ' + backend_function_names[i][j] + cfg.function_sigs[i].param_list + ' ' + cfg.function_sigs[i].suffix  + ";\n";
        }

        // define function dispatch pointer
        source += "\n    extern " + cfg.function_sigs[i].return_type + " (*const " + cfg.function_sigs[i].name + ")" + cfg.function_sigs[i].param_list + ' ' + cfg.function_sigs[i].suffix + " = " + ternary_support_check + ";\n";

        // close function namespaces
        for (auto& _ : cfg.function_sigs[i].namespaces | std::views::reverse) {
            source += "}\n";
        }
    }

    // now for the header

    // make ifndef macro
    std::string header_ifndef = cfg.output_header_path;
    for (char& c : header_ifndef) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    replaceWithUnderscore(header_ifndef);
    header_ifndef += '_';

    header += "#ifndef " + header_ifndef + "\n#define " + header_ifndef + "\n\n";
    
    // add includes
    for (std::size_t i = 0; i < cfg.includes.size(); i++) {
        header += "#include " + cfg.includes[i] + '\n';
    }

    for (std::size_t i = 0; i < function_count; i++) {
        for (std::size_t j = 0; j < cfg.function_sigs[i].namespaces.size(); j++) {
            header += "\nnamespace " + cfg.function_sigs[i].namespaces[j] + " {\n";
        }

        header += "    extern " + cfg.function_sigs[i].return_type + " (*const " + cfg.function_sigs[i].name + ")" + cfg.function_sigs[i].param_list + ' ' + cfg.function_sigs[i].suffix + ";\n";

        for (std::size_t j = 0; j < cfg.function_sigs[i].namespaces.size(); j++) {
            header += "}\n";
        }
    }

    header += "\n#endif // " + header_ifndef + '\n';

    return 0;
}