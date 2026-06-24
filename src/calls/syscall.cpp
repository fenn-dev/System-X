#include <SystemX_calls.hpp>
#include <sysmacro.hpp>

#if CURRENT_OS == OS_WINDOWS
    #include <windows.h>
    #include <winternl.h>
#endif

namespace {
    IMPL_LINUX(
        static SystemX::RCX linux_syscall(SystemX::RCX syscall_id, SystemX::RCX arg1, SystemX::RCX arg2) {
            SystemX::RCX result;
            __asm__ volatile (
                "syscall"
                : "=a" (result)
                : "a" (syscall_id), "D" (arg1), "S" (arg2)
                : "rcx", "r11", "memory"
            );
            return result;
        }
    )

    IMPL_WINDOWS(
        static SystemX::RCX windows_dispatcher(SystemX::RCX id, SystemX::RCX a, SystemX::RCX b) {
            static SystemX::SyscallFn* nt_func = []() -> SystemX::SyscallFn* {
                HMODULE hNtdll = GetModuleHandleA("ntdll.dll");
                return reinterpret_cast<SystemX::SyscallFn*>(GetProcAddress(hNtdll, "NtWriteFile"));
            }();

            return nt_func ? nt_func(id, a, b) : 0;
        }
    )
} // namespace

// 3. Explicit binding in the ABI
void SystemX::Calls::InitSyscall() {
    IMPL_LINUX(SystemX::Calls::syscall = &linux_syscall;)
    IMPL_MACOS(SystemX::Calls::syscall = &linux_syscall;)
    IMPL_WINDOWS(SystemX::Calls::syscall = &windows_dispatcher;)
}