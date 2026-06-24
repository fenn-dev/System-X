#include <SystemX_calls.hpp>
#include <sysmacro.hpp>

#include <cstring>
namespace {
    static void* native_memset(SystemX::RCX dest, SystemX::RDX c, SystemX::RCX n) {
        return std::memset(reinterpret_cast<void*>(dest), static_cast<int>(c), n);
    }
} // namespace

// Explicit initialization function
void SystemX::Calls::InitMemset() {
    SystemX::Calls::memset = &native_memset;
}