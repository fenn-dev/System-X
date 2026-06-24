#include <SystemX_calls.hpp>
#include <sysmacro.hpp>

#include <chrono>

namespace {
    static void system_timer(SystemX::RCX duration_ms) {
        auto start = std::chrono::steady_clock::now();
        
        // Cooperative wait: keep yielding until time passes
        while (std::chrono::steady_clock::now() - start < std::chrono::milliseconds(duration_ms)) {
            SystemX::Calls::yield();
        }
    }
} // namespace
    
// Explicit initialization function
void SystemX::Calls::InitTimer() {
    SystemX::Calls::timer = &system_timer;
}