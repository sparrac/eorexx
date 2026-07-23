#ifndef EOREXX_VERSION_HPP_INCLUDED
#define EOREXX_VERSION_HPP_INCLUDED

#include <string>

namespace eorexx
{

class Interpreter;

std::string getCliVersion();

std::string getRexxVersion();

std::string getEngineVersion();

std::string getVersion();

}

#endif
