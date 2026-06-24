#include <SystemX_calls.hpp>
#include <SystemX_ABI_table.hpp>
#include <GEI.hpp>
#include <cstdint>
#include <windows.h>
#include <stdio.h>

struct SystemX_CB {
    uint64_t signature;
    void* entry_point;
};

static SystemX_CB g_cb;

void InitSystem() {
    if (!IsThreadAFiber()) {
        ConvertThreadToFiber(nullptr);
    }

    SystemX::Calls::InitExit();
    SystemX::Calls::InitYield();
    SystemX::Calls::InitSpawn();
    SystemX::Calls::InitOSCheck();
    SystemX::Calls::InitArchCheck();
    SystemX::Calls::InitSyscall();
    SystemX::Calls::InitAlloc();
    SystemX::Calls::InitFree();
    SystemX::Calls::InitMemcpy();
    SystemX::Calls::InitMemset();
    SystemX::Calls::InitCli();
    SystemX::Calls::InitTimer();
    SystemX::Calls::InitDelay();
}

extern "C" void SystemX_GatekeeperCaller(uint64_t id, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5) {
    SystemX_Gatekeeper(id, a1, a2, a3, a4, a5, reinterpret_cast<uint64_t*>(&g_cb));
}

void ExecuteGEI(const GenericExecutableInterface& gei) {
    const size_t stack_size = 1024 * 1024;
    
    void* exec_mem = VirtualAlloc(NULL, gei.bytes.size(), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    void* vxe_stack = VirtualAlloc(NULL, stack_size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    
    memcpy(exec_mem, gei.bytes.data(), gei.bytes.size());

    uint64_t stack_top = reinterpret_cast<uint64_t>(vxe_stack) + stack_size;
    uint64_t dispatch_ptr = reinterpret_cast<uint64_t>(SYSCALL_DISPATCH_TABLE);
    uint64_t target_addr = reinterpret_cast<uint64_t>(exec_mem);

    unsigned char thunk[] = {
        0x48, 0xBC, 0,0,0,0,0,0,0,0, // mov rsp, imm64
        0x48, 0xBF, 0,0,0,0,0,0,0,0, // mov rdi, dispatch_ptr
        0x48, 0xB8, 0,0,0,0,0,0,0,0, // mov rax, target_addr
        0xFF, 0xE0                   // jmp rax
    };

    memcpy(thunk + 2,  &stack_top,    8);
    memcpy(thunk + 12, &dispatch_ptr, 8);
    memcpy(thunk + 22, &target_addr,  8);

    void* thunk_mem = VirtualAlloc(NULL, sizeof(thunk), MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    memcpy(thunk_mem, thunk, sizeof(thunk));
    
    FlushInstructionCache(GetCurrentProcess(), thunk_mem, sizeof(thunk));
    FlushInstructionCache(GetCurrentProcess(), exec_mem, gei.bytes.size());

    ((void (*)())thunk_mem)();

    VirtualFree(thunk_mem, 0, MEM_RELEASE);
    VirtualFree(exec_mem, 0, MEM_RELEASE);
    VirtualFree(vxe_stack, 0, MEM_RELEASE);
}

auto main(int argc, char **argv) -> int {
    if (argc < 2) return 2;

    InitSystem();
    BindSyscalls();

    g_cb.signature = 0x584D4554535953ULL;
    g_cb.entry_point = nullptr;

    auto result = SetupFromFile({argv[1]});
    if (!result) {
        printf("Error: %s\n", result.error().data());
        return 1;
    }

    ExecuteGEI(*result);
    return 0;
}