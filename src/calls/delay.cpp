#include <SystemX_calls.hpp>
#include <chrono>
#include <thread>

namespace {
    void native_delay(SystemX::RCX duration_ms) {
        std::this_thread::sleep_for(std::chrono::milliseconds(duration_ms));
    }
} 
    
void SystemX::Calls::InitDelay() {
    SystemX::Calls::delay = &native_delay;
}