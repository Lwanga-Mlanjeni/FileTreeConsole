#include <string>
#include <cstdint>
#include <charconv>
#include <system_error>
#include "helper.hpp"

std::string helper::repeat_string(std::string_view string, const int16_t count) noexcept
{
    std::string result;

    result.reserve(string.size() * count);

    for (int16_t i{}; i < count; ++i)
        result += string;

    return result;
}

std::string helper::get_indentation_styling(const std::string& dir_marker_symbol, 
                                    const int16_t nesting_count) 
                                    noexcept
{
    std::string indent_styling = "\u2502" + std::string(3, ' ');

    return helper::repeat_string(indent_styling, nesting_count) + dir_marker_symbol;
}

bool helper::try_convert_string_to_integer(std::string_view string, int16_t& value_to_initialize) noexcept
{
    std::from_chars_result conversion_result
        = std::from_chars(string.data(), string.data() + string.size(), value_to_initialize);

    if (conversion_result.ec == std::errc()) { return true; }
    else                                     { return false; }
}