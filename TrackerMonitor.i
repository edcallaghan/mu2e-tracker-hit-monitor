// Ed Callaghan
// Interface spec for compiled monitoring interface
// July 2025

%module TrackerMonitor

%begin %{
    #define SWIG_PYTHON_CAST_MODE
%}

%{
    #include "TrackerMonitor.h"
%}
%include <std_vector.i>
%include <std_pair.i>
%template (DoubleVector) std::vector<double>;
// %template (NestedDoubleVector) std::vector<DoubleVector>;
// %template(InterfaceTuple) std::pair<DoubleVector, std::vector<DoubleVector> >;
 %template(InterfaceTuple) std::pair<std::vector<double>,std::vector<std::vector<double>>>;
%include <TrackerMonitor.h>
