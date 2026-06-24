#include <SystemX_calls.hpp>
#include <sysmacro.hpp>

#if CURRENT_OS == OS_WINDOWS
    #include <windows.h>
#else
    #error "Platform not yet implemented for SystemX::Calls::spawn"
#endif

LPVOID main_fiber = nullptr;
LPVOID spawned_fiber = nullptr;

namespace {
    // Keep this internal to this translation unit
    IMPL_WINDOWS(
        LPVOID ensure_main_fiber() {
            if (!main_fiber) {
                if (!IsThreadAFiber()) {
                    main_fiber = ConvertThreadToFiber(nullptr);
                } else {
                    main_fiber = GetCurrentFiber();
                }
            }
            return main_fiber;
        }

        void CALLBACK spawn_wrapper(LPVOID lpParameter) {
            auto entry_point = reinterpret_cast<void(*)()>(lpParameter);
            entry_point();

            spawned_fiber = nullptr;
            if (main_fiber) {
                SwitchToFiber(main_fiber);
            }
        }

        static void spawn_windows(SystemX::RCX entry_point, [[maybe_unused]] SystemX::RDX stack_pointer) {
            ensure_main_fiber();
            spawned_fiber = CreateFiber(0, spawn_wrapper, reinterpret_cast<LPVOID>(entry_point));
            SwitchToFiber(spawned_fiber);
        }
    )
} // namespace

// Explicit initialization function
void SystemX::Calls::InitSpawn() {
    IMPL_WINDOWS(
        SystemX::Calls::spawn = &spawn_windows;
    )
}