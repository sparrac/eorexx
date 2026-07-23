#include "CommandLine.hpp"

namespace eorexx
{

CommandLine::CommandLine(int argc, char *argv[])
{
    parse(argc, argv);
}


void CommandLine::parse(int argc, char *argv[])
{
    if (argc < 2)
    {
        m_action = Action::Help;
        return;
    }

    bool endOfOptions = false;

    for (int i = 1; i < argc; ++i)
    {
        std::string arg(argv[i]);

        //
        // End of option processing
        //

        if (!endOfOptions && arg == "--")
        {
            endOfOptions = true;
            continue;
        }

        //
        // Options
        //

        if (!endOfOptions && !arg.empty())
        {
            //
            // Help
            //

            if (arg == "-h" || arg == "--help")
            {
                m_action = Action::Help;
                return;
            }

            if (arg == "--help-all")
            {
                m_action = Action::HelpAll;
                return;
            }
            
            if (arg == "--help-examples")
            {
                m_action = Action::HelpExamples;
                return;
            }
            
            //
            // Versions
            //

            if (arg == "-v" || arg == "--version")
            {
                m_action = Action::Version;
                return;
            }

            if (arg == "--version-cli")
            {
                m_action = Action::VersionCli;
                return;
            }

            if (arg == "--version-rexx")
            {
                m_action = Action::VersionRexx;
                return;
            }

            if (arg == "--version-engine")
            {
                m_action = Action::VersionEngine;
                return;
            }
            
            //
            // Time
            //
            
            if (arg == "--time")
            {
                m_time = true;
                continue;
            }
            
            //
            // Pause
            //
                        
            if (arg == "--pause")
            {
                m_pause = true;
                continue;
            }

            //
            // Read program from stdin
            //

            if (arg == "-" || arg == "--stdin")
            {
                m_action = Action::Stdin;
                continue;
            }

            //
            // Evaluate string
            //

            if (arg == "-e" || arg == "--eval")
            {
                if (++i >= argc)
                {
                    m_valid = false;
                    m_error = "missing program string after --eval";
                    return;
                }

                m_action = Action::Eval;
                m_evalString = argv[i];
                continue;
            }
            
            //
            // Execute for each input line
            //
            
            if (arg == "--each")
            {
                if (++i >= argc)
                {
                    m_valid = false;
                    m_error = "missing code after --each";
                    return;
                }
            
                m_action = Action::Each;
                m_eachString = argv[i];
                continue;
            }
            
            //
            // Injection of directives
            //
            
            if (arg == "-d" || arg == "--directive")
            {
                if (++i >= argc)
                {
                    m_valid = false;
                    m_error = "missing directive";
                    return;
                }
            
                m_directive = argv[i];
                continue;
            }
            
            if (arg == "--directive-all")
            {
                if (++i >= argc)
                {
                    m_valid = false;
                    m_error = "missing directive";
                    return;
                }
            
                m_directive = argv[i];
                m_globalDirective = true;
                continue;
            }
            
            if (arg == "-t" || arg == "--trace")
            {
                if (++i >= argc)
                {
                    m_valid = false;
                    m_error = "missing trace setting";
                    return;
                }
            
                m_directive = "TRACE ";
                m_directive += argv[i];
            
                continue;
            }
        }

        //
        // Positional arguments
        //

        if (m_action == Action::Eval)
        {
            m_arguments.emplace_back(arg);
            continue;
        }

        if (m_action == Action::Stdin)
        {
            m_arguments.emplace_back(arg);
            continue;
        }

        if (m_script.empty())
        {
            m_script = arg;
        }
        else
        {
            m_arguments.emplace_back(arg);
        }
    }

    //
    // Deduce default action
    //

    if (m_action == Action::None)
    {
        if (!m_script.empty())
        {
            m_action = Action::Script;
        }
        else
        {
            m_action = Action::Help;
        }
    }

    //
    // Validation
    //

    switch (m_action)
    {
        case Action::Script:

            if (m_script.empty())
            {
                m_valid = false;
                m_error = "missing script filename";
            }

            break;

        default:
            break;
    }
}

} // namespace eorexx
