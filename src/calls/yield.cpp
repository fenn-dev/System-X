#include <SystemX_calls.hpp>
#include <sysmacro.hpp>

#if CURRENT_OS == OS_WINDOWS
    #include <windows.h>
#else
    #error "Platform not yet implemented for SystemX::Calls::yield"
#endif

extern LPVOID main_fiber;
extern LPVOID spawned_fiber;

namespace {
    IMPL_WINDOWS(
        static void yield_windows() {
            if (!IsThreadAFiber()) {
                ConvertThreadToFiber(nullptr);
            }
            LPVOID current_fiber = GetCurrentFiber();
            if (current_fiber == main_fiber) {
                if (spawned_fiber) {
                    SwitchToFiber(spawned_fiber);
                }
            } else {
                if (main_fiber) {
                    SwitchToFiber(main_fiber);
                }
            }
        }
    )
} // namespace

// Explicit initialization function
void SystemX::Calls::InitYield() {
    IMPL_WINDOWS(
        SystemX::Calls::yield = &yield_windows;
    )
}