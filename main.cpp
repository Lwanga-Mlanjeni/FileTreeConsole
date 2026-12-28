// Going in this blindly
// making a file tree viewer
// No AI 

/// TODO:: Make iterator skip files that it cannot open:

/// TODO: (huge) Implement file traversal within terminal. 
///   Should use nvim movement keys, 'l' to open directory, 'j' to go back one.
///   Activated by some second arg, no recursion here, each termninal refresh is just a loop through current dir level.
///   Opening directories is just a refresh with dir_iterator of the selected path.
///    Perhaps a map is good for this? 
///       j & k keys (up and down) (in)(de)crements a counter, l looks up the key of an items path from our map using the counter variable.

//  ftc show "path"
//  ftc showall "path" (show hidden files)
//  ftc traverse
//  ftc help

#include <iostream>
#include <cstdint>
#include <string>
#include <filesystem>
#include <vector>
#include <charconv>
#include <system_error>
#include <limits>

// Allows us to properly display Unicode symbols on windows.
#ifdef _WIN32
#include <windows.h>
#endif

namespace fs = std::filesystem;

int16_t directory_nesting_count{};
bool is_first_directory = true;
bool show_hidden_dirs = false;

// for styling
int16_t total_nesting_count{};
int32_t recursive_depth_counter {0};

std::string repeat_string(std::string_view string, int16_t count) noexcept
{
    std::string result;

    result.reserve(string.size() * count);

    for (int16_t i{}; i < count; ++i)
        result += string;

    return result;
}

std::string get_indentation_styling(const std::string& dir_marker_symbol) noexcept
{
    std::string indent_styling = "\u2502" + std::string(3, ' ');

    return repeat_string(indent_styling, directory_nesting_count) + dir_marker_symbol;
}

void crawl_directory(const fs::path& path, const int16_t recursion_depth)  
{
    for (const auto& entry : fs::directory_iterator{path})
    {
        if (!show_hidden_dirs && entry.path().filename().string().starts_with('.')) continue;

        if (entry.is_directory() && directory_nesting_count < (recursion_depth - 1))
        {
            std::cout << (is_first_directory ? get_indentation_styling("\u256D\u2500\u25A0 ") : get_indentation_styling("\u251C\u2500\u25A0 "))
                      << entry.path().filename().string() 
                      << '\n';

            directory_nesting_count++;
            total_nesting_count++;

            crawl_directory(entry.path(), recursion_depth);

            directory_nesting_count--;
        }
        else
        {
            std::cout << (is_first_directory ? get_indentation_styling("\u256D\u2500\u25CB ") : get_indentation_styling("\u251C\u2500\u25CB "))
                      << entry.path().filename().string() 
                      << '\n';
        }

        is_first_directory = false;
    }
}

[[nodiscard]]
bool try_convert_string_to_integer(std::string_view string, int16_t& value_to_initialize) noexcept
{
    std::from_chars_result conversion_result
        = std::from_chars(string.data(), string.data() + string.size(), value_to_initialize);

    if (conversion_result.ec == std::errc()) { return true; }
    else                                     { return false; }
}

int main(int argc, char* argv[]) 
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    if (argc < 2) { std::cout  << "No arguments passed. Run <[appname] help> for command list\n"; return 1;};

    // vector (first element, last element)
    const std::vector<std::string_view> args(argv, argv + argc);

    int16_t recursion_depth { (std::numeric_limits<int16_t>::max)() } ;

    if (args[1] == "show")
    {
        fs::path path;

        if (args.size() < 3)
        {
            std::cerr << "Provide path for command '" << args[1] << "'.\n";
            return 1;
        }
        else if (args.size() == 4)
        {
            bool is_conversion_success = try_convert_string_to_integer(args[2], recursion_depth);

            if (!is_conversion_success)
            {
                std::cerr << "Couldn't parse recursion depth number for '" << args[2] << "': Enter a valid recursion depth number. \n";
                return 1;
            }

            path = args[3];
        }
        else { path = args[2]; }

        if (!std::filesystem::exists(path))
        {
            std::cerr << "Cannot open directory " << path << ": No such file or directory" << '\n'; 
            return 1;
        }

        crawl_directory(path, recursion_depth);
    }
    else if (args[1] == "showall")
    {
        show_hidden_dirs = true;

        fs::path path;

        if (args.size() < 3)
        {
            std::cout << "Provide path for command '" << args[1] << "'.\n";
            return 1;
        }
        else if (args.size() == 4)
        {
            bool is_conversion_success = try_convert_string_to_integer(args[2], recursion_depth);

            if (!is_conversion_success)
            {
                std::cerr << "Couldn't parse recursion depth number for '" << args[2] << "': Enter a valid recursion depth number. \n";
                return 1;
            }

            path = args[3];
        }
        else { path = args[2]; }

        if (!std::filesystem::exists(path))
        {
            std::cerr << "Cannot open directory " << path << ": No such file or directory" << '\n'; 
            return 1;
        }

        crawl_directory(path, recursion_depth);
    }
    else if (args[1] == "traverse")
    {
        std::cout << "coming soon!!!!" << '\n';

        // void traverse_directory(const fs::path& from_path)
    }
    else if (args[1] == "help")
    {
        std::cout << "<appname> show <path> - Show all directories and sub-directories \n"
                  << "<appname> show <recursion depth> <path> - Show all directories and sub-directories with a set recursion depth number \n"
                  << "<appname> showall <path>- Show all directories and sub-directories, hidden dirs included \n"
                  << "<appname> showall <recursion depth> <path>- Show all directories and sub-directories, hidden dirs included, with a set recursion depth number \n"
                  << "<appname> traverse - Show and traverse directories"
                  << '\n' ;
    }
    else 
    {
        std::cerr << "Command of '" << args[1] << "' not recognized. Run <[appname] help> for command list" << '\n';

        return 1;
    }

    return 0;
}
