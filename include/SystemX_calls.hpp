#ifndef SYSTEMX_CALLS_HPP
#define SYSTEMX_CALLS_HPP

#if __has_include(<cstdint>)
#include <cstdint>
namespace SystemX { using uintptr_t = std::uintptr_t; }
#else
namespace SystemX { using uintptr_t = __UINTPTR_TYPE__; }
#endif

namespace SystemX {

    using RAX = uintptr_t;
    using RCX = uintptr_t;
    using RDX = uintptr_t;
    using R8  = uintptr_t;

    // Define aliases for the function signatures to make them readable
    using ExitFn      = void (RCX /* exit code*/);
    using YieldFn     = void (void);
    using SpawnFn     = void (RCX /* entry point */, RDX /* stack pointer */);
    using OSCheckFn   = RCX  (void);
    using ArchCheckFn = RCX  (void);
    using SyscallFn   = RCX  (RCX /* a */, RDX /* b */, RCX /* c */);
    using AllocFn     = void*(RCX /* size */);
    using FreeFn      = void (RCX /* pointer */);
    using MemcpyFn    = void*(RCX /* dest */, RDX /* src */, RCX /* count */);
    using MemsetFn    = void*(RCX /* ptr */, RDX /* value */, RCX /* count */);
    using CliRwFn     = void (RCX /* fd */, RDX /* buf */, R8 /* len */);
    using Timerfn     = void (RCX /* duration_ms */);
    using DelayFn     = void (RCX /* duration_ms */);

    struct Calls {
        static ExitFn*      exit;
        static YieldFn*     yield;
        static SpawnFn*     spawn;
        static OSCheckFn*   os_check;
        static ArchCheckFn* arch_check;
        static SyscallFn*   syscall;
        static AllocFn*     alloc;
        static FreeFn*      free;
        static MemcpyFn*    memcpy;
        static MemsetFn*    memset;
        static CliRwFn*     cli_write;
        static CliRwFn*     cli_read;
        static Timerfn*     timer;
        static DelayFn*     delay;

        // Initialization functions for each call, to be called during setup
        static void InitExit     ();
        static void InitYield    ();
        static void InitSpawn    ();
        static void InitOSCheck  ();
        static void InitArchCheck();
        static void InitSyscall  ();
        static void InitAlloc    ();
        static void InitFree     ();
        static void InitMemcpy   ();
        static void InitMemset   ();
        static void InitCli      ();
        static void InitTimer    ();
        static void InitDelay    ();
    };

    // Clean, readable definitions
    inline ExitFn*      Calls::exit       = nullptr;
    inline YieldFn*     Calls::yield      = nullptr;
    inline SpawnFn*     Calls::spawn      = nullptr;
    inline OSCheckFn*   Calls::os_check   = nullptr;
    inline ArchCheckFn* Calls::arch_check = nullptr;
    inline SyscallFn*   Calls::syscall    = nullptr;
    inline AllocFn*     Calls::alloc      = nullptr;
    inline FreeFn*      Calls::free       = nullptr;
    inline MemcpyFn*    Calls::memcpy     = nullptr;
    inline MemsetFn*    Calls::memset     = nullptr;
    inline CliRwFn*     Calls::cli_write  = nullptr;
    inline CliRwFn*     Calls::cli_read   = nullptr;
    inline Timerfn*     Calls::timer      = nullptr;
    inline DelayFn*     Calls::delay      = nullptr;
} // namespace SystemX

#endif