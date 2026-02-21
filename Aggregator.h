// Ed Callaghan
// Interface for aggregating hits into time-binned metrics
// July 2025

#ifndef AGGREGATOR_H
#define AGGREGATOR_H

#include <chrono>
#include <mutex>
#include <thread>
#include "Hit.h"
#include "RecentBuffer.h"

template<typename T>
class Aggregator{
  public:
    Aggregator();
    void Initialize();
    void Consume(Hit);
    void DigestInto(RecentBuffer<T>&);

  protected:
    std::mutex mutex;

    // beginning, middle, and end of calculating a bin's metric
    virtual void reinitialize() = 0;
    virtual void consume(Hit)   = 0;
    virtual void postprocess()  = 0;

    T state;
    inline T snapshot(){ return this->state; };

  private:
    /**/
};

template<typename T>
Aggregator<T>::Aggregator(){
    /**/
}

template<typename T>
void Aggregator<T>::Initialize(){
    // first, initialize state
    this->reinitialize();
}

template<typename T>
void Aggregator<T>::Consume(Hit hit){
    // protect state and defer to user implementation
    std::lock_guard<std::mutex> guard(this->mutex);
    this->consume(hit);
};

template<typename T>
void Aggregator<T>::DigestInto(RecentBuffer<T>& buffer){
    // lock state while flushing to buffer
    std::lock_guard<std::mutex> guard(this->mutex);
    this->postprocess();
    auto snapshot = this->snapshot();
    buffer.Insert(snapshot);
    this->reinitialize();
}

#endif
