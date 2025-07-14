// Ed Callaghan
// Manage periodic flushing of an aggregate into a buffer
// July 2025

#ifndef TIMESERIESMANAGER_H
#define TIMESERIESMANAGER_H

#include <chrono>
#include "Aggregator.h"
#include "RecentBuffer.h"

template<typename T>
class TimeseriesManager{
  public:
    TimeseriesManager(Aggregator<T>&, RecentBuffer<T>&, unsigned int);
    std::chrono::milliseconds Interval();

  protected:
    Aggregator<T>& aggregator;
    RecentBuffer<T>& buffer;
    std::chrono::milliseconds interval;

  private:
    /**/
};

template<typename T>
TimeseriesManager<T>::TimeseriesManager(Aggregator<T>& aggregator,
                                        RecentBuffer<T>& buffer,
                                        unsigned int interval):
        aggregator(aggregator),
        buffer(buffer),
        interval(interval){
    // then, spawn loop to periodically postprocess and flush state to buffer
    auto f = [this] () {
        while (true) {
            std::this_thread::sleep_for(this->Interval());
            this->aggregator.DigestInto(this->buffer);
        }
    };
    std::thread flushing(f);
    flushing.detach();
}

template<typename T>
std::chrono::milliseconds TimeseriesManager<T>::Interval(){
    auto rv = this->interval;
    return rv;
}

#endif
