#include <iostream>
#include <thread>
#include <chrono>

void tick()
{
    std::cout << "ticking..." << std::endl;
}

int main()
{
    std::cout << "Hello World from program" << std::endl;
    for (;;) {
        tick();
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    return 0;
}
