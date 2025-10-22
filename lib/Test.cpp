#include <iostream>
#include <cstdint>
#include <fstream>
#include <exception>
#include <string>
#include <cstring>
#include <array>
#include <string_view>

constexpr std::string_view TARGET_NAME = "program";
constexpr uintptr_t TICK_FUNCTION_OFFSET = 0x201;

void tick_hook()
{
    std::cout << "tick_hook()" << std::endl;
}

class Test {
public:
    static uintptr_t m_detour_ptr;

    static uintptr_t get_proc_base_addr()
    {
        auto mem_maps_file = std::ifstream("/proc/self/maps", std::ios::binary | std::ios::in);
        if (!mem_maps_file.is_open()) {
            throw std::runtime_error("Could not open /proc/self/maps");
        }

        std::string line;
        bool found = false;
        for (;;) {
            if (mem_maps_file.eof()) {
                break;
            }

            std::getline(mem_maps_file, line);
            if (line.find("r-xp") != -1 && line.find(TARGET_NAME) != -1) {
                found = true;
                break;
            }
        }
        mem_maps_file.close();

        if (!found) {
            throw std::runtime_error("Could not retrieve the process address space");
        }

        auto base_addr_str = line.substr(0, line.find("-"));
        std::cout << ".text address: " << base_addr_str << std::endl;

        return static_cast<uintptr_t>(std::stoll(base_addr_str, nullptr, 16));
    }

    static void detour_function(uintptr_t hook_addr, uintptr_t target_addr)
    {
        std::cout << "tick_hook addr: 0x" << std::hex << hook_addr << std::endl;
        std::array<uint8_t, 5> call_in = { 0xE9 };
        struct {
            uint8_t op = 0xE9;
            uint32_t addr;
        } jmp;
        jmp.addr = target_addr;

        std::memcpy(reinterpret_cast<void*>(call_in.data()), reinterpret_cast<void*>(hook_addr), call_in.size());
        // std::array<uint8_t, 5> call_in = { 0 };
        // std::memcpy(reinterpret_cast<void*>(call_in.data()), reinterpret_cast<void*>(hook_addr), call_in.size());
        // for (const auto& byte : call_in) {
        //     std::cout << std::hex << static_cast<int>(byte);
        // }
        // std::cout << std::endl;
    }

    static void apply_hooks()
    {
        auto base_addr = get_proc_base_addr(); // .text offset
        detour_function(base_addr + TICK_FUNCTION_OFFSET, reinterpret_cast<uintptr_t>(tick_hook));
    }

    // ENTRY POINT
    Test()
    {
        std::cout << "Test::Test() from libtest.so" << std::endl;
        try {
            apply_hooks();
        } catch (const std::exception& e) {
            std::cerr << "[libtest.so] ERROR: " << e.what() << std::endl;
        }
    }
} test;
