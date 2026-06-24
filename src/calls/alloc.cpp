#include <SystemX_calls.hpp>
#include <sysmacro.hpp>

#include <cstdlib>

namespace {
    static void* native_alloc(SystemX::RCX size) {
        return std::malloc(size);
    }
} // namespace

// Explicit initialization function
void SystemX::Calls::InitAlloc() {
    SystemX::Calls::alloc = &native_alloc;
}