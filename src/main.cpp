#include <iostream>

#include "config.hpp"
#include "CommandLine.hpp"
#include "Interpreter.hpp"
#include "Help.hpp"
#include "Version.hpp"
#include "Timer.hpp"

using namespace eorexx;

static void pauseIfRequested(bool pause)
{
    if (!pause)
    {
        return;
    }

    std::cout << "\nPress Enter to continue...";
    std::cin.get();
}

static std::string makeEachProgram(const std::string &code)
{
    return
        "linenumber = 0\n"
        "do while lines() > 0\n"
        "    line = linein()\n"
        "    linenumber += 1\n"
        + code +
        "\nend";
}

int main(int argc, char *argv[])
{
    CommandLine cmd(argc, argv);

    if (!cmd.ok())
    {
        std::cerr << CLI_NAME << ": "
                  << cmd.error() << std::endl;
        return 1;
    }
    
    switch (cmd.action())
    {
        case CommandLine::Action::Help:
            showHelp();
            return 0;
            
        case CommandLine::Action::HelpAll:
            showHelpAll();
            return 0;

        case CommandLine::Action::HelpExamples:
            showHelpExamples();
            return 0;

        case CommandLine::Action::Version:
            std::cout << getVersion() << std::endl;
            return 0;

        case CommandLine::Action::VersionCli:
            std::cout << getCliVersion() << std::endl;
            return 0;

        case CommandLine::Action::VersionRexx:
            std::cout << getRexxVersion() << std::endl;
            return 0;

        case CommandLine::Action::VersionEngine:
            std::cout << getEngineVersion() << std::endl;
            return 0;

        case CommandLine::Action::Eval:
        {
            Clock::time_point start;
            
            if (cmd.time())
            {
                start = Clock::now();
            }
            
            Interpreter interpreter;
            int rc = interpreter.runString(
                cmd.evalString(),
                cmd.arguments());
                
            if (cmd.time())
            {
                showElapsed(start);
            }
            
            pauseIfRequested(cmd.pause());
            
            return rc;
        }

        case CommandLine::Action::Script:
        {
        
            Clock::time_point start;
            
            if (cmd.time())
            {
                start = Clock::now();
            }
                    
            Interpreter interpreter;
            int rc = interpreter.runScript(
                cmd.script(),
                cmd.arguments(),
                cmd.directive(),
                cmd.globalDirective());
                
            if (cmd.time())
            {
                showElapsed(start);
            }
            
            pauseIfRequested(cmd.pause());
            
            return rc;
        }

        case CommandLine::Action::Stdin:
        {
        
            Clock::time_point start;
            
            if (cmd.time())
            {
                start = Clock::now();
            }
        
            Interpreter interpreter;
            int rc = interpreter.runStdin(
                cmd.arguments());

            if (cmd.time())
            {
                showElapsed(start);
            }
            
            pauseIfRequested(cmd.pause());
            
            return rc;

        }
        
        case CommandLine::Action::Each:
        {
            Interpreter interpreter;
        
            Clock::time_point start;
            
            if (cmd.time())
            {
                start = Clock::now();
            }
        
            std::string program =
                makeEachProgram(cmd.eachString());
                
            int rc = interpreter.runString(
                program,
                cmd.arguments());

            if (cmd.time())
            {
                showElapsed(start);
            }
            
            pauseIfRequested(cmd.pause());
        
            return rc;
        }

        default:
            return 1;
    }
}
