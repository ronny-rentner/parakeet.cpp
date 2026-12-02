#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace pk {
std::vector<int32_t> blocked_tokens_for_scripts(
    const std::vector<std::string>& pieces,
    const std::vector<std::string>& allowed_scripts);
}
