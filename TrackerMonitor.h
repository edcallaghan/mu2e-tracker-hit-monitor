// Ed Callaghan
// Listen for hits streaming in via internet sockets, and sort into per-panel-per-channel aggregators
// July 2025

#ifndef TRACKERMONITOR_H
#define TRACKERMONITOR_H

#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stddef.h>
#include <map>
#include <memory>
#include <utility>
#include "Aggregator.h"
#include "HitConnection.h"
#include "PanelCounter.h"
#include "PanelCharge.h"
#include "RecentBuffer.h"
#include "TimeseriesManager.h"

using InterfaceTuple = std::pair< std::vector<double>,
                                  std::vector< std::vector< double > >
                                >;
class TrackerMonitor{
  public:
    TrackerMonitor(unsigned int, unsigned int, unsigned int, unsigned int);
    void Listen(std::thread&);
    void Listen();

    InterfaceTuple Snapshot(unsigned int, const char*);
    unsigned int HandlerCount();

  protected:
    unsigned int port;
    unsigned int backlog;
    std::map<uint16_t, std::vector< std::shared_ptr< Aggregator<DoubleVectorPtr> > > > aggregators;
    std::map<uint16_t, std::map< std::string, RecentBuffer<DoubleVectorPtr> > > buffers;
    std::map<uint16_t, std::map< std::string, TimeseriesManager<DoubleVectorPtr> > > managers;
    unsigned int handler_count;
    std::mutex mutex;

    int sfd;
    int initialize_server(unsigned int, unsigned int);
    void foyer();
    void handler(HitConnection);

  private:
    /**/
};

#endif
