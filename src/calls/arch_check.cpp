#include <SystemX_calls.hpp>
#include <sysmacro.hpp>

namespace {
    static constexpr SystemX::RCX native_arch_check() {
            return 
                IMPL_X64(ARCH_X64)
                IMPL_X86(ARCH_X86)
                IMPL_ARM64(ARCH_ARM64)
                IMPL_UNKNOWN_ARCH(ARCH_UNDEFINED)
            ;
        }
} // namespace

// Explicit initialization function
void SystemX::Calls::InitArchCheck() {
    SystemX::Calls::arch_check = &native_arch_check;
}