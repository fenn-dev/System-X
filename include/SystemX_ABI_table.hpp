#pragma once
#include <SystemX_calls.hpp>
#include <cstdint>
#include <stdio.h>

// 1. Define a generic dispatcher type that covers the maximum number of arguments
typedef void (*SyscallDispatcher)(uint64_t, uint64_t, uint64_t);

// Increase size to accommodate new syscalls like Paging (0x30) or Hibernation (0x31)
void* SYSCALL_DISPATCH_TABLE[0x40] = { nullptr };

void BindSyscalls() {
    SYSCALL_DISPATCH_TABLE[0x00] = (void*)SystemX::Calls::syscall;
    SYSCALL_DISPATCH_TABLE[0x01] = (void*)SystemX::Calls::exit;
    SYSCALL_DISPATCH_TABLE[0x02] = (void*)SystemX::Calls::yield;
    SYSCALL_DISPATCH_TABLE[0x03] = (void*)SystemX::Calls::spawn;
    SYSCALL_DISPATCH_TABLE[0x04] = (void*)SystemX::Calls::os_check;
    SYSCALL_DISPATCH_TABLE[0x05] = (void*)SystemX::Calls::arch_check;
    SYSCALL_DISPATCH_TABLE[0x10] = (void*)SystemX::Calls::alloc;
    SYSCALL_DISPATCH_TABLE[0x11] = (void*)SystemX::Calls::free;
    SYSCALL_DISPATCH_TABLE[0x12] = (void*)SystemX::Calls::memcpy;
    SYSCALL_DISPATCH_TABLE[0x13] = (void*)SystemX::Calls::memset;
    SYSCALL_DISPATCH_TABLE[0x14] = (void*)SystemX::Calls::timer;
    SYSCALL_DISPATCH_TABLE[0x15] = (void*)SystemX::Calls::delay;
    SYSCALL_DISPATCH_TABLE[0x20] = (void*)SystemX::Calls::cli_write;
    SYSCALL_DISPATCH_TABLE[0x21] = (void*)SystemX::Calls::cli_read;
}

extern "C" void SystemX_Gatekeeper(uint64_t syscall_id, uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t* cb_base) {
    // Validate Signature
    if (cb_base[0] != 0x584D4554535953) {
        return;
    }

    // Direct jump table execution
    if (syscall_id < 0x40 && SYSCALL_DISPATCH_TABLE[syscall_id] != nullptr) {
        SyscallDispatcher func = (SyscallDispatcher)SYSCALL_DISPATCH_TABLE[syscall_id];
        func(arg1, arg2, arg3);
    } else {
        printf("Invalid or Unimplemented Syscall ID: 0x%llX\n", syscall_id);
    }
}