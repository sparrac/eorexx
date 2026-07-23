#ifndef EOREXX_TIMER_HPP_INCLUDED
#define EOREXX_TIMER_HPP_INCLUDED

#include <chrono>

namespace eorexx
{

using Clock = std::chrono::steady_clock;

void showElapsed(Clock::time_point start);

}

#endif
