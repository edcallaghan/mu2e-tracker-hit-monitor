// Ed Callaghan
// Interface for receiving stream of hits from art filter module
// July 2025

#include "HitConnection.h"

HitConnection::HitConnection(int fd,
                             struct sockaddr_in address,
                             socklen_t addrlen):
        fd(fd), address(address), addrlen(addrlen){
    /**/
}

bool HitConnection::Next(Hit& hit){
    size_t nread;
    size_t tbr = 4*sizeof(uint64_t);
    if ((nread = read(this->fd, this->buff, tbr)) < tbr){
        return false;
    }
    hit = Hit(buff[0], buff[1], buff[2], buff[3]);
    return true;
}

void HitConnection::Close(){
    close(this->fd);
}
