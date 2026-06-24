#include <SystemX_calls.hpp>
#include <sysmacro.hpp>

#include <cstdlib>

namespace {
    IMPL_WINDOWS(
        static void native_exit(SystemX::RCX exit_code) {
            std::exit(static_cast<int>(exit_code));
        }
    )
} // namespace

// Explicit initialization function
void SystemX::Calls::InitExit() {
    SystemX::Calls::exit = &native_exit;
}