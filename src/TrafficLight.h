#ifndef TRAFFICLIGHT_H
#define TRAFFICLIGHT_H

#include <mutex>
#include <deque>
#include <condition_variable>
#include "TrafficObject.h"

// forward declarations to avoid include cycle
class Vehicle;

// FP.1 : enum for traffic light phases
enum TrafficLightPhase
{
    red = 0,
    green
};

// FP.3 : MessageQueue class with send and receive
class MessageQueue
{
public:
    void send(TrafficLightPhase &&message);
    TrafficLightPhase receive();

private:
    std::deque<TrafficLightPhase> _queue;
    std::condition_variable _condition;
    std::mutex _mtx;
};

// FP.1 : TrafficLight as child of TrafficObject
class TrafficLight : public TrafficObject
{
public:
    // constructor / destructor
    TrafficLight();
    ~TrafficLight();

    // getters / setters
    TrafficLightPhase getCurrentPhase();
    double getCycleDuration();

    // typical behaviour methods
    void waitForGreen();
    void simulate();

private:
    // typical behaviour methods
    void cycleThroughPhases();

    // FP.4b : private MessageQueue member for TrafficLightPhase messages
    MessageQueue _msgQueue;

    TrafficLightPhase _currentPhase;
    std::condition_variable _condition;
    std::mutex _mutex;
};

#endif
