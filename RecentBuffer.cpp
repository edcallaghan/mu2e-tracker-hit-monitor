// Ed Callaghan
// A wall-time based buffer --- when ``resolved,'' stale entries are dropped
// July 2025

#include "RecentBuffer.h"

using DoubleVectorPtr = std::shared_ptr< std::vector< double > >;
template<>
void RecentBuffer<DoubleVectorPtr>::FillAxes(std::vector<double>& x,
                                             std::vector<
                                                std::vector< double >
                                             >& y){
    x.resize(this->size());
    y.resize(this->size());

    std::lock_guard<std::mutex> guard(this->mutex);
    size_t i = 0;
    for (const auto& item: this->list){
        x[i] = (static_cast<double>(item.first));
        y[i] = *item.second;
        i++;
    }
}
