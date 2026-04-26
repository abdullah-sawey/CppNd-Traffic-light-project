#include <iostream>
#include <random>
#include <chrono>
#include <thread>
#include "TrafficLight.h"

/* Implementation of class "MessageQueue" */

// FP.4a : send uses lock_guard and notify_one to add message and notify
void MessageQueue::send(TrafficLightPhase &&msg)
{
    std::lock_guard<std::mutex> lck(_mtx);
    _queue.clear();
    _queue.push_back(std::move(msg));
    _condition.notify_one();
}

// FP.5a : receive uses unique_lock and condition.wait, pulls from queue with move semantics
TrafficLightPhase MessageQueue::receive()
{
    std::unique_lock<std::mutex> lck(_mtx);
    _condition.wait(lck, [this] { return !_queue.empty(); });
    TrafficLightPhase msg = std::move(_queue.front());
    _queue.pop_front();
    return msg;
}

/* Implementation of class "TrafficLight" */

// FP.1 : constructor sets initial phase to red
TrafficLight::TrafficLight()
{
    _currentPhase = TrafficLightPhase::red;
}

TrafficLight::~TrafficLight()
{
}

// FP.1 : getter for current phase
TrafficLightPhase TrafficLight::getCurrentPhase()
{
    return _currentPhase;
}

// helper: random cycle duration between 4000 and 6000 ms
double TrafficLight::getCycleDuration()
{
    return (rand() % (6000 - 4000 + 1) + 4000);
}

// FP.5b : waitForGreen loops and waits until green phase is received
void TrafficLight::waitForGreen()
{
    while (true)
    {
        TrafficLightPhase phase = _msgQueue.receive();
        if (phase == TrafficLightPhase::green)
        {
            return;
        }
    }
}

// FP.2b : simulate starts cycleThroughPhases in a thread using the base class thread queue
void TrafficLight::simulate()
{
    threads.emplace_back(std::thread(&TrafficLight::cycleThroughPhases, this));
}

// FP.2a : infinite loop toggling phase between red/green with random 4-6s cycle,
//         sleeps 1ms per iteration, sends phase update to message queue via move semantics
void TrafficLight::cycleThroughPhases()
{
    double cycleDuration = getCycleDuration();

    std::chrono::time_point<std::chrono::system_clock> lastTime;
    lastTime = std::chrono::system_clock::now();

    while (true)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));

        long cycleDiff = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now() - lastTime).count();

        if (cycleDiff >= cycleDuration)
        {
            if (_currentPhase == TrafficLightPhase::red)
            {
                _currentPhase = TrafficLightPhase::green;
            }
            else
            {
                _currentPhase = TrafficLightPhase::red;
            }

            // FP.4b : send new phase into message queue using move semantics
            TrafficLightPhase phase = _currentPhase;
            _msgQueue.send(std::move(phase));

            lastTime = std::chrono::system_clock::now();
            cycleDuration = getCycleDuration();
        }
    }
}
