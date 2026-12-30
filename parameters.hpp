#pragma once
#include <cstdint>
#include <string_view>

namespace grids64 {

enum class ParameterType : std::uint8_t { Float, Integer, Boolean };

struct ParameterInfo {
    std::string_view id;
    std::string_view name;
    ParameterType type;
    float minimum;
    float maximum;
    float defaultValue;
    float step;
    std::string_view unit;
    bool automatable;
    bool modulatable;
};

} // namespace grids64
