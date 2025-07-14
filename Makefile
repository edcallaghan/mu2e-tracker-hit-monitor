# Ed Callaghan
# Build recipe
# July 2025

CPPFLAGS=-g -fPIC
OBJS=Hit.o HitConnection.o RecentBuffer.o TrackerMonitor.o
LDFLAGS=

all: backend swig gcc ld

backend: $(OBJS)

swig: TrackerMonitor.i
	swig -debug-typemap -c++ -python TrackerMonitor.i

gcc: backend swig
	g++ -c $(CPPFLAGS) $(shell python3-config --includes) TrackerMonitor_wrap.cxx

ld: gcc
	g++ -shared $(OBJS) TrackerMonitor_wrap.o -o _TrackerMonitor.so

debug: debug.cpp $(OBJS)
	g++ -o $@ $(STD) $(INCLUDE) $^

.cpp.o:
	g++ -c $(CPPFLAGS) $<

clean:
	rm -rf $(OBJS)
	rm -rf TrackerMonitor_wrap.cxx TrackerMonitor.o TrackerMonitor_wrap.o _TrackerMonitor.so __pycache__ *.o debug
