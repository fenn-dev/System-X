#include <SystemX_calls.hpp>
#include <sysmacro.hpp>

#include <cstring>
namespace {
    static void* native_memcpy(SystemX::RCX dest, SystemX::RDX src, SystemX::RCX n) {
        return std::memcpy(reinterpret_cast<void*>(dest), reinterpret_cast<const void*>(src), n);
    }
} // namespace

// Explicit initialization function
void SystemX::Calls::InitMemcpy() {
    SystemX::Calls::memcpy = &native_memcpy;
}