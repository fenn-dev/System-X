#include "GEI.hpp"
#include <cstdint>
#include <expected>
#include <filesystem>
#include <fstream>
#include <vector>
#include <algorithm>
#include <formats/vxe.hpp>
#include <ARCH_Macro.hpp>

namespace fs = std::filesystem;

auto LoadVXEFile(const std::vector<std::byte>& buffer, const Directory& dir) -> std::expected<GenericExecutableInterface, std::string_view> {
    if (buffer.size() < sizeof(VXE_Header) + sizeof(VXE_ArchEntry)) {
        return std::unexpected("File too small");
    }

    const auto* header = reinterpret_cast<const VXE_Header*>(buffer.data());
    
    // Check magic signature
    if (header->magic[0] != 'V' || header->magic[1] != 'X' || 
        header->magic[2] != 'E' || header->magic[3] != 0x01) {
        return std::unexpected("Invalid VXE magic signature");
    }

    const auto* archTable = reinterpret_cast<const VXE_ArchEntry*>(buffer.data() + 0x30);
    for (uint32_t i = 0; i < header->archCounts; ++i) {
        if (archTable[i].archID == CURRENT_ARCH) {
            if (archTable[i].codeOffset + archTable[i].codeSize > buffer.size()) {
                return std::unexpected("Code segment bounds error");
            }

            GenericExecutableInterface gei;
            gei.dir = dir;
            gei.bytes.assign(buffer.begin() + archTable[i].codeOffset, 
                             buffer.begin() + archTable[i].codeOffset + archTable[i].codeSize);
            return gei;
        }
    }
    return std::unexpected("No compatible architecture");
}

auto SetupFromFile(Directory dir) -> std::expected<GenericExecutableInterface, std::string_view> {
    const fs::path path(dir.path);
    if (!fs::exists(path)) return std::unexpected("File does not exist");

    std::ifstream exec(path, std::ios::binary | std::ios::ate);
    const std::streamsize size = exec.tellg();
    if (size < 4) return std::unexpected("File empty or invalid");
    
    exec.seekg(0, std::ios::beg);
    std::vector<std::byte> buffer(static_cast<size_t>(size));
    if (!exec.read(reinterpret_cast<char*>(buffer.data()), size)) {
        return std::unexpected("File read failed");
    }

    const std::byte vxe_Magic[] = { std::byte{'V'}, std::byte{'X'}, std::byte{'E'}, std::byte{0x01} };
    if (path.extension() == ".vxe" || std::equal(std::begin(vxe_Magic), std::end(vxe_Magic), buffer.begin())) {
        return LoadVXEFile(buffer, dir);
    }
    
    return std::unexpected("Format requires specific loader not yet implemented");
}