#pragma once
#include <cstddef>
#include <string_view>
#include <vector>
#include <expected>
#include <filesystem>

struct Directory {
    std::string_view path = "";

    Directory(std::string_view path = "") : path(path) {}
    ~Directory() = default;
    
    std::string getName() const {
        return std::filesystem::path(path).filename().string();
    }

    std::string getType() const {
        std::string ext = std::filesystem::path(path).extension().string();
        if (!ext.empty() && ext[0] == '.') {
            ext = ext.substr(1);
        }
        
        std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c){ 
            return std::tolower(c); 
        });
        return ext;
    }
};

struct GenericExecutableInterface {
    Directory dir = {};
    bool requiresRelocation = false;
    std::vector<std::byte> bytes;
};

auto SetupFromFile(Directory) -> std::expected<GenericExecutableInterface, std::string_view>;