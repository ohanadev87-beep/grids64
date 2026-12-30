#pragma once
#include "grids64/parameters.hpp"
#include <span>

namespace grids64 {
std::span<const ParameterInfo> parameterRegistry();
}
