#ifndef TIMER_HPP
#define TIMER_HPP

#include <chrono>

class Timer
{
public:
    Timer();                 // default constructor
    Timer(double spd);       // constructor with speed multiplier

    void update(float deltaTime);           // updates current time
    float getElapsedTime(float startTime) const; // returns elapsed time since startTime

    double currentTime;      // stores the current global time
    double spd;              // time speed multiplier (1.0 = normal speed)

private:
    std::chrono::steady_clock::time_point start;  // for timing
};

#endif
