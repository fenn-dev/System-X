#include <SystemX_calls.hpp>
#include <sysmacro.hpp>

namespace {
    static constexpr SystemX::RCX native_os_check() {
        return
            IMPL_WINDOWS(OS_WINDOWS)
            IMPL_LINUX(OS_LINUX)
            IMPL_MACOS(OS_MACOS)
            IMPL_ALOPEX(OS_ALOPEX)
            IMPL_DEFAULT(OS_UNDEFINED)
            ;  
    }
} // namespace

// Explicit initialization function
void SystemX::Calls::InitOSCheck() {
    SystemX::Calls::os_check = &native_os_check;
}