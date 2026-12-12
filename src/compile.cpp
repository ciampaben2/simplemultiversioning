#include <filesystem>
#include <iostream>

#include <boost/process/v1.hpp>

#include "../include/enums.hpp"
#include "../include/classes.hpp"
#include "../include/compile.hpp"

ErrCode compile(const OverallConfig& cfg) {
    int result;

    for (const auto& i : cfg.versions) {
        std::cout << i.compile_cmd << '\n';
        
        result = boost::process::v1::system(i.compile_cmd);
        if (result) return result;
        
        if (!std::filesystem::exists(i.obj_file_path)) {
            std::clog << "expected command to produce \'" << i.obj_file_path << "\', but it was not found\n";
            return 1;
        }
    }

    return 0;
}