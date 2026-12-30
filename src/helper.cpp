#include <string>
#include <cstdint>

std::string repeat_string(std::string_view string, const int16_t count) noexcept
{
    std::string result;

    result.reserve(string.size() * count);

    for (int16_t i{}; i < count; ++i)
        result += string;

    return result;
}

std::string get_indentation_styling(const std::string& dir_marker_symbol, 
                                    const int16_t nesting_count) 
                                    noexcept
{
    std::string indent_styling = "\u2502" + std::string(3, ' ');

    return repeat_string(indent_styling, nesting_count) + dir_marker_symbol;
}