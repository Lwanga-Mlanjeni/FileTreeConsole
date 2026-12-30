#include <iostream>
#include <cstdint>
#include <string>
#include <filesystem>

#include "directory_service.hpp"
#include "helper.hpp"

namespace fs = std::filesystem;

directory_service::directory_service() : directory_nesting_count_{}, total_nesting_count_{}, is_first_directory_(true)
{} 

void directory_service::crawl_directory(const fs::path& path, const int16_t recursion_depth, bool show_hidden_directories)  
{
    for (const auto& entry : fs::directory_iterator{path})
    {
        if (!show_hidden_directories && entry.path().filename().string().starts_with('.')) continue;

        if (entry.is_directory() && directory_nesting_count_ < (recursion_depth - 1))
        {
            std::cout << (is_first_directory_ ? helper::get_indentation_styling("\u256D\u2500\u25A0 ", directory_nesting_count_) : helper::get_indentation_styling("\u251C\u2500\u25A0 ", directory_nesting_count_))
                    << entry.path().filename().string() 
                    << '\n';

            directory_nesting_count_++;
            total_nesting_count_++;
            is_first_directory_ = false;

            crawl_directory(entry.path(), recursion_depth, is_first_directory_);

            directory_nesting_count_--;
        }
        else
        {
            std::cout << (is_first_directory_ ? helper::get_indentation_styling("\u256D\u2500\u25CB ", directory_nesting_count_) : helper::get_indentation_styling("\u251C\u2500\u25CB ", directory_nesting_count_))
                    << entry.path().filename().string() 
                    << '\n';
        }

        is_first_directory_ = false;
    }
}