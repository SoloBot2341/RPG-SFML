#include "Timer.hpp"
#include <chrono>
#include "pch.hpp"

using namespace std::chrono;

Timer::Timer() : spd(1.0)
{
    start = steady_clock::now();
    currentTime = 100;
}
Timer::Timer(double spd) : spd(spd)
{
    start = steady_clock::now();
    currentTime = 100;
}
void Timer::update(float deltaTime)
{
    if (deltaTime <= 0.0f) return; // safeguard
    currentTime += (spd * deltaTime) / spd;
}
float Timer::getElapsedTime(float referenceTime) const
{
    float elapsed = currentTime - referenceTime;
    return std::max(0.0f, elapsed); // clamp to non-negative
}
