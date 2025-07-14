// Ed Callaghan
// Count hits in fixed time windows
// July 2025

#ifndef PANELCOUNTER_H
#define PANELCOUNTER_H

#include <iostream>
#include <memory>
#include <vector>
#include <string.h>
#include "Aggregator.h"
#include "RecentBuffer.h"

using DoubleVector    = std::vector<double>;
using DoubleVectorPtr = std::shared_ptr<DoubleVector>;
class PanelCounter: public Aggregator<DoubleVectorPtr>{
  public:
    PanelCounter(): Aggregator(){
        this->Initialize();
    };

    DoubleVectorPtr Count(){
        return this->snapshot();
    };

  protected:
    void reinitialize(){
        this->state = std::make_shared<DoubleVector>(96, 0.0);
    };
    void consume(Hit hit){
        unsigned int channel = (hit.StrawId() & 0x7F);
        this->state->at(channel) += 1;
    };
    void postprocess(){
        /**/
    };
};

#endif
