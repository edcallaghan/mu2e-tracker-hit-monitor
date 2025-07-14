// Ed Callaghan
// Sum waveform amplitudes in fixed time windows
// July 2025

#ifndef PANELCHARge_H
#define PANELCHARge_H

#include <iostream>
#include <memory>
#include <vector>
#include <string.h>
#include "Aggregator.h"
#include "RecentBuffer.h"

using DoubleVector    = std::vector<double>;
using DoubleVectorPtr = std::shared_ptr<DoubleVector>;
class PanelCharge: public Aggregator<DoubleVectorPtr>{
  public:
    PanelCharge(): Aggregator(){
        this->Initialize();
    };

  protected:
    void reinitialize(){
        this->state = std::make_shared<DoubleVector>(96, 0.0);
    };
    void consume(Hit hit){
        unsigned int channel = (hit.StrawId() & 0x7F);
        this->state->at(channel) += hit.Amplitude();
    };
    void postprocess(){
        /**/
    };
};

#endif
