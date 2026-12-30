#pragma once

#include <iostream>
#include <cstdint>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

class directory_service
{
    private:

    int16_t directory_nesting_count_;
    // for styling
    int16_t total_nesting_count_;
    bool    is_first_directory_;

    public:
    
    directory_service();

    void crawl_directory(const fs::path& path, const int16_t recursion_depth, bool show_hidden_directories);

};