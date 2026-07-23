#ifndef EOREXX_COMMANDLINE_HPP_INCLUDED
#define EOREXX_COMMANDLINE_HPP_INCLUDED

#include <string>
#include <vector>

namespace eorexx
{

class CommandLine
{
public:

    enum class Action
    {
        None,

        Help,
        HelpAll,
        HelpExamples,

        Version,
        VersionCli,
        VersionRexx,
        VersionEngine,

        Script,
        Eval,
        Stdin,
        Each,
        
        Time
    };

public:

    CommandLine(int argc, char *argv[]);

    bool ok() const
    {
        return m_valid;
    }

    Action action() const
    {
        return m_action;
    }

    //
    // Script filename
    //

    const std::string &script() const
    {
        return m_script;
    }

    //
    // String passed to --eval
    //

    const std::string &evalString() const
    {
        return m_evalString;
    }

    //
    // Script arguments
    //

    const std::vector<std::string> &arguments() const
    {
        return m_arguments;
    }

    //
    // Error handling
    //

    const std::string &error() const
    {
        return m_error;
    }
    
    //
    // Time
    //
    
    bool time() const
    {
        return m_time;
    }
    
    //
    // Pause
    //
    
    bool pause() const
    {
        return m_pause;
    }

    //
    // Filter: each
    //
    
    const std::string &eachString() const
    {
        return m_eachString;
    }

    //
    // Directive injection
    //
    
    const std::string &directive() const
    {
        return m_directive;
    }

    bool globalDirective() const
    {
        return m_globalDirective;
    }
    
private:

    void parse(int argc, char *argv[]);

private:

    bool m_valid = true;

    Action m_action = Action::None;

    //
    // Input
    //

    std::string m_script;
    std::string m_evalString;

    //
    // Script arguments
    //

    std::vector<std::string> m_arguments;

    //
    // Error reporting
    //

    std::string m_error;
    
    //
    // Pause
    //
    
    bool m_pause = false;
    
    //
    // Time
    //
    
    bool m_time = false;
    
    //
    // Filter: each
    //
    
    std::string m_eachString;
    
    //
    // Directive injection
    //
    
    std::string m_directive;
    bool m_globalDirective = false;
};

}

#endif
