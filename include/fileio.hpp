#pragma once

#include <string>

#include "enums.hpp"

FileErrCode readTextFile(std::string& contents, const std::string& path);
FileErrCode writeTextFile(const std::string& path, const std::string& contents);

ErrCode goToDirectoryOfAFile(const std::string& path);