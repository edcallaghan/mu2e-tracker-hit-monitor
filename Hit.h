// Ed Callaghan
// Reduced representation of a single digi
// July 2025

#ifndef HIT_H
#define HIT_H

#include <cstdint>

class Hit{
  public:
    Hit() = default;
    Hit(uint64_t, uint64_t, uint64_t, uint64_t);
    Hit(const Hit&) = default;

    inline uint16_t Event(){ return this->event; };
    inline uint16_t StrawId(){ return this->strawid; };
    inline uint64_t TDC(){ return this->tdc; };
    inline uint64_t Amplitude(){ return this->amplitude; };

  protected:
    uint16_t event;
    uint16_t strawid;
    uint64_t tdc;
    uint64_t amplitude;

  private:
    /**/
};

#endif
