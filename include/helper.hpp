#pragma once

#include <string>
#include <cstdint>

namespace helper
{
    std::string repeat_string(std::string_view string, const int16_t count) noexcept;

    std::string get_indentation_styling(const std::string& dir_marker_symbol, 
                                        const int16_t nesting_count) 
                                        noexcept;

    [[nodiscard]]
    bool try_convert_string_to_integer(std::string_view string, int16_t& value_to_initialize) noexcept;
}