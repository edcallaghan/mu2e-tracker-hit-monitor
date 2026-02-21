// Ed Callaghan
// Listen for hits streaming in via internet sockets, and sort into per-panel-per-channel aggregators
// July 2025

#include "TrackerMonitor.h"

TrackerMonitor::TrackerMonitor(unsigned int port, unsigned int backlog,
                               unsigned int window, unsigned int lifetime):
        port(port), backlog(backlog), handler_count(0){
    // fixed...
    unsigned int npanels = 216;

    // initialize containers for aggregators, buffers, update managers...
    for (unsigned int i = 0 ; i < npanels ; i++){
        this->aggregators[i] = std::vector< std::shared_ptr< Aggregator<DoubleVectorPtr> > >();
        this->buffers[i] = std::map< std::string, RecentBuffer<DoubleVectorPtr> >();
        this->managers[i] = std::map< std::string, TimeseriesManager<DoubleVectorPtr> >();
    }

    // instantiate book-keeping for occupancy
    for (unsigned int i = 0 ; i < npanels ; i++){
        auto aggregator = std::make_shared<PanelCounter>();
        this->aggregators.at(i).push_back(aggregator);
        this->buffers.at(i).emplace("count", lifetime);
        this->managers.at(i).emplace(std::piecewise_construct,
                                     std::forward_as_tuple("count"),
                                     std::forward_as_tuple(
                                         *aggregator,
                                         this->buffers.at(i).at("count"),
                                         window
                                     ));
    }

    // instantiate book-keeping for aggregate charge
    for (unsigned int i = 0 ; i < npanels ; i++){
        auto aggregator = std::make_shared<PanelCharge>();
        this->aggregators.at(i).push_back(aggregator);
        this->buffers.at(i).emplace("charge", lifetime);
        this->managers.at(i).emplace(std::piecewise_construct,
                                     std::forward_as_tuple("charge"),
                                     std::forward_as_tuple(
                                         *aggregator,
                                         this->buffers.at(i).at("charge"),
                                         window
                                     ));
    }
}

void TrackerMonitor::Listen(std::thread& rv){
    this->sfd = this->initialize_server(this->port, this->backlog);
    auto f = [this] () {
        this->foyer();
    };
    rv = std::thread(f);
}

void TrackerMonitor::Listen(){
    std::thread dummy;
    this->Listen(dummy);
    dummy.detach();
}

int TrackerMonitor::initialize_server(unsigned int port, unsigned int backlog){
    // get socket
    int rv = socket(AF_INET, SOCK_STREAM, 0);
    if (rv < 0){
        throw std::runtime_error("bad socket fd");
    }

    // set options (set individually; some platforms reject OR'd optname)
    int opt = 1;
    if (setsockopt(rv, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) != 0){
        throw std::runtime_error("failed to set SO_REUSEADDR");
    }
#ifdef SO_REUSEPORT
    if (setsockopt(rv, SOL_SOCKET, SO_REUSEPORT, &opt, sizeof(opt)) != 0){
        throw std::runtime_error("failed to set SO_REUSEPORT");
    }
#endif

    // bind to port
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);
    if (bind(rv, (struct sockaddr*) &address, sizeof(address)) < 0){
        throw std::runtime_error("failed to bind to port" + std::to_string(port));
    }

    // listen
    if (listen(rv, backlog) < 0){
        throw std::runtime_error("failed to begin listening");
    }

    return rv;
}

void TrackerMonitor::foyer(){
    int cfd;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    auto f = [this] (HitConnection connection) {
        this->handler(connection);
    };

    while (true){
        cfd = accept(sfd, (struct sockaddr*) &address, (socklen_t*) &addrlen);
        if (cfd < 0){
            throw std::runtime_error("bad client connection");
        }

        std::cout << "connection made" << std::endl;
        HitConnection connection(cfd, address, addrlen);
        std::thread child(f, connection);
        child.detach();
    }
}

void TrackerMonitor::handler(HitConnection connection){
    {std::lock_guard<std::mutex> guard(this->mutex); this->handler_count++;}
    Hit hit;
    while (connection.Next(hit)){
        uint16_t plane = (hit.StrawId() & 0xFC00) >> 10;
        uint16_t panel = (hit.StrawId() & 0x0380) >>  7;
        panel += 6 * plane;

        for (auto aggregator: this->aggregators.at(panel)){
            aggregator->Consume(hit);
        }
    }
    connection.Close();
    {std::lock_guard<std::mutex> guard(this->mutex); this->handler_count--;}
}

InterfaceTuple TrackerMonitor::Snapshot(unsigned int panel, const char* label){
    RecentBuffer<DoubleVectorPtr>& buffer = this->buffers.at(panel).at(std::string(label));
    buffer.Resolve();
    std::vector<double> times;
    std::vector< std::vector< double > > values;
    buffer.FillAxes(times, values);
    auto rv = std::make_pair(std::move(times), std::move(values));
    return rv;
}

unsigned int TrackerMonitor::HandlerCount(){
    std::lock_guard<std::mutex> guard(this->mutex);
    auto rv = this->handler_count;
    return rv;
}
