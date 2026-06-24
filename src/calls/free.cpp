#include <SystemX_calls.hpp>
#include <sysmacro.hpp>

#include <cstdlib>

namespace {
    static void native_free(SystemX::RCX ptr) {
        std::free(reinterpret_cast<void*>(ptr));
    }
} // namespace

// Explicit initialization function
void SystemX::Calls::InitFree() {
    SystemX::Calls::free = &native_free;
}