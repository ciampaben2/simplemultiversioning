#pragma once

#include <string_view>

#include "classes.hpp"
#include "enums.hpp"

ErrCode parseConfig(OverallConfig& output, const std::string& input);