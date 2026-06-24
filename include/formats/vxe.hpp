#include <cstdint>

#pragma pack(push, 1) // Force 1-byte alignment
struct VXE_ArchEntry {
    uint64_t archID;     // Offset 0x00
    uint64_t codeOffset; // Offset 0x08
    uint64_t codeSize;   // Offset 0x10
    uint64_t entryPoint; // Offset 0x18
}; // Total size: 32 bytes

struct VXE_Header {
    uint8_t  magic[4];     // Offset 0x00
    uint32_t archCounts;   // Offset 0x04
    uint8_t  padding[40];  // Offset 0x08 to 0x30
};

#pragma pack(pop)