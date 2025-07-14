// Ed Callaghan
// Interface for receiving stream of hits from art filter module
// July 2025

#ifndef HITCONNECTION_H
#define HITCONNECTION_H

#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stddef.h>
#include <unistd.h>
#include "Hit.h"

class HitConnection{
  public:
    HitConnection(int, struct sockaddr_in, socklen_t);
    bool Next(Hit&);
    void Close();

  protected:
    int fd;
    struct sockaddr_in address;
    socklen_t addrlen;
    uint64_t buff[4];

  private:
    /**/
};

#endif
