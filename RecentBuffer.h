// Ed Callaghan
// A wall-time based buffer --- when ``resolved,'' stale entries are dropped
// July 2025

#ifndef RECENTBUFFER_H
#define RECENTBUFFER_H

#include <time.h>
#include <list>
#include <memory>
#include <mutex>
#include <utility>
#include <vector>

template<typename T>
class RecentBuffer{
  using lifetime_t = time_t;
  using tuple_t = std::pair<lifetime_t, T>;
  public:
    RecentBuffer(lifetime_t);
    void Insert(T);
    void Resolve();
    size_t size();

    void FillAxes(std::vector<double>&, std::vector< std::vector<double> >&);

  protected:
    time_t lifetime;
    std::mutex mutex;
    std::list<tuple_t> list;

    lifetime_t now();

  private:
    /**/
};

template<typename T>
RecentBuffer<T>::RecentBuffer(lifetime_t lifetime):
        lifetime(lifetime){
    /**/
}

template<typename T>
void RecentBuffer<T>::Insert(T item){
    std::lock_guard<std::mutex> guard(mutex);
    this->list.emplace_back(this->now(), item);
}

template<typename T>
void RecentBuffer<T>::Resolve(){
    std::lock_guard<std::mutex> guard(mutex);
    lifetime_t now = this->now();
    auto it = this->list.begin();
    while ((it != this->list.end()) && (lifetime < (now - it->first))){
        it++;
    }
    auto head = this->list.begin();
    this->list.erase(head, it);
}

template<typename T>
size_t RecentBuffer<T>::size(){
    std::lock_guard<std::mutex> guard(mutex);
    auto rv = static_cast<size_t>(this->list.size());
    return rv;
}

template<typename T>
time_t RecentBuffer<T>::now(){
    auto rv = static_cast<lifetime_t>(time(NULL));
    return rv;
}

#endif
