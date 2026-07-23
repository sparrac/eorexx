#include "Timer.hpp"

#include <iostream>

namespace eorexx
{

void showElapsed(Clock::time_point start)
{
    auto end = Clock::now();

    auto elapsed =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            end - start);

    std::cout << "\nElapsed: "
              << elapsed.count()
              << " ms\n";
}

}
