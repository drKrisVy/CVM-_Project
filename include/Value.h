#pragma once
#include <variant>
#include <cstddef>
#include <cstdint> // <-- ADD THIS for int64_t

struct StringId { size_t poolIndex; };

using NativeFn = int (*)();

using Value = std::variant<int64_t, bool, StringId, NativeFn>;