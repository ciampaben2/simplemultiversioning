#include <fstream>
#include <filesystem>
#include <string>
#include <sstream>

#include "../include/fileio.hpp"
#include "../include/enums.hpp"

FileErrCode readTextFile(std::string& contents, const std::string& path) {
    std::error_code ec;

    if (!std::filesystem::exists(path, ec)) return FileErrCode::DoesNotExist;
    if (ec) return FileErrCode::CouldNotCheckPath;

    std::uintmax_t file_size = std::filesystem::file_size(path, ec);
    if (ec) return FileErrCode::CouldNotCheckSize;

    contents.clear();

    if (file_size != 0) { // skip reading if the file is empty
        if (file_size > contents.max_size()) return FileErrCode::FileTooLarge;

        std::ifstream file(path);
        if (!file) return FileErrCode::CouldNotOpen;
        
        std::ostringstream oss;
        oss << file.rdbuf();
        if (!file) return FileErrCode::CouldNotRead;
        contents = oss.str();

        file.close();
        if (!file) return FileErrCode::CouldNotClose;
    }

    return FileErrCode::Success;
}

FileErrCode writeTextFile(const std::string& path, const std::string& contents) {
    std::ofstream file(path);
    if (!file) return FileErrCode::CouldNotOpen;

    file << contents;
    if (!file) return FileErrCode::CouldNotWrite;

    file.close();
    if (!file) return FileErrCode::CouldNotClose;
    
    return FileErrCode::Success;
}

// assumes the path exists
ErrCode goToDirectoryOfAFile(const std::string& path) {
    std::filesystem::path target_directory = std::filesystem::path(path).parent_path();

    if (target_directory.empty()) return 0;

    std::error_code ec;
    std::filesystem::current_path(target_directory, ec);

    if (!ec) {
        return 0;
    } else {
        return 1;
    }
}