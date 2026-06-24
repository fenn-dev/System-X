#include <SystemX_calls.hpp>
#include <sysmacro.hpp>
#include <stdio.h>

namespace {
    void native_cli_write(SystemX::RCX fd, SystemX::RDX buf, SystemX::R8 len) {
        switch (fd) {
            case 1: // Standard Output
                fwrite(reinterpret_cast<const void*>(buf), 1, static_cast<size_t>(len), stdout);
                fflush(stdout);
                break;
            case 2: // Serial Port (Placeholder)
                break;
            default:
                break;
        }
    }

    void native_cli_read(SystemX::RCX fd, SystemX::RDX buf, SystemX::R8 len) {
        switch (fd) {
            case 1: // Standard Input
                fgets(reinterpret_cast<char*>(buf), static_cast<int>(len), stdin);
                break;
            case 2: // Serial Port (Placeholder)
                break;
            default:
                break;
        }
    }
}

void SystemX::Calls::InitCli() {
    SystemX::Calls::cli_write = native_cli_write;
    SystemX::Calls::cli_read = native_cli_read;
}