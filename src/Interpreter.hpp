#ifndef EOREXX_INTERPRETER_HPP_INCLUDED
#define EOREXX_INTERPRETER_HPP_INCLUDED

#include <string>
#include <vector>
#include <iostream>

#include <oorexxapi.h>

namespace eorexx
{

class Interpreter
{
public:

    Interpreter();

    ~Interpreter();

    //
    // Non copyable
    //

    Interpreter(const Interpreter &) = delete;

    Interpreter &operator=(const Interpreter &) = delete;

    //
    // Execute
    //

    int runScript(const std::string &script,
                  const std::vector<std::string> &arguments,
                  const std::string &directive = "",
                  bool globalDirective = false);

    int runString(const std::string &program,
                  const std::vector<std::string> &arguments);

    int runStdin(const std::vector<std::string> &arguments);

private:

    RexxArrayObject buildArguments(const std::vector<std::string> &arguments);

    void buildSysArgs(const std::vector<std::string> &arguments);
    
    void applyDirective(const std::string &directive,
                        bool globalDirective);

    std::string normalizeDirective(const std::string &directive) const;
    
private:

    RexxInstance      *m_instance;

    RexxThreadContext *m_context;
};

} // namespace eorexx

#endif
