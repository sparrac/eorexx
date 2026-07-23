#include "Help.hpp"

#include "config.hpp"

#include <iostream>

namespace eorexx
{

void showHelp()
{
    using std::cout;
    using std::endl;

    cout << CLI_NAME << " " << CLI_VERSION << endl;
    cout << "Open Object Rexx CLI" << endl;
    cout << endl;

    cout << "Usage:" << endl;
    cout << "  " << CLI_NAME << " [options] SCRIPT [arguments...]" << endl;
    cout << "  " << CLI_NAME << " --eval CODE [arguments...]" << endl;
    cout << "  " << CLI_NAME << " --stdin [arguments...]" << endl;
    cout << endl;

    cout << "General options:" << endl;
    cout << "  -h, --help              Show this help." << endl;
    cout << "      --help-all          Show complete help." << endl;
    cout << "      --help-examples     Show examples." << endl;
    cout << "  -v, --version           Show CLI and ooRexx version." << endl;
    cout << endl;

    cout << "Execution:" << endl;
    cout << "  -e, --eval CODE         Execute CODE as Rexx source." << endl;
    cout << "      --each CODE         Execute CODE for each input line." << endl;
    cout << "  -,  --stdin             Read program from standard input." << endl;
    cout << endl;

    cout << "Examples:" << endl;
    cout << "  " << CLI_NAME << " mean.rex 1 2 3" << endl;
    cout << "  " << CLI_NAME << " --eval \"do arg(1);say 'Hello';end\" 3" << endl;
    cout << "  cat hello.rex | " << CLI_NAME << " -" << endl;
    cout << "  cat input.txt | " << CLI_NAME << " --each \"say right(linenumber, 4) line\"" << endl;
}


void showHelpAll()
{
    using std::cout;
    using std::endl;

    cout << CLI_NAME << " " << CLI_VERSION << endl;
    cout << "Open Object Rexx CLI" << endl;
    cout << endl;

    cout << "Usage:" << endl;
    cout << "  " << CLI_NAME << " [options] SCRIPT [arguments...]" << endl;
    cout << "  " << CLI_NAME << " --eval CODE [arguments...]" << endl;
    cout << "  " << CLI_NAME << " --stdin [arguments...]" << endl;
    cout << endl;

    cout << "General options:" << endl;
    cout << "  -h, --help              Show this help." << endl;
    cout << "      --help-all          Show complete help." << endl;
    cout << "      --help-examples     Show examples." << endl;
    cout << "  -v, --version           Show CLI and ooRexx version." << endl;
    cout << "      --version-cli       Show CLI version." << endl;
    cout << "      --version-rexx      Show PARSE VERSION output." << endl;
    cout << "      --version-engine    Show ooRexx engine version." << endl;
    cout << "      --pause             Wait for Enter before exiting." << endl;
    cout << "  --                      Stop option parsing." << endl;
    cout << "                          Pass remaining arguments to the script." << endl;
    cout << endl;

    cout << "Execution:" << endl;
    cout << "  -e, --eval CODE         Execute CODE as Rexx source." << endl;
    cout << "      --each CODE         Execute CODE for each input line." << endl;
    cout << "  -,  --stdin             Read program from standard input." << endl;
    cout << "      --time              Measure execution time." << endl;
    cout << endl;
    
    cout << "Source transformation:" << endl;
    cout << "  -d, --directive TEXT    Inject a package directive." << endl;
    cout << "                          Starts with \":\" inserted verbatim." << endl;
    cout << "                          Otherwise \":OPTIONS\" is prepended." << endl;
    cout << "      --directive-all     Apply the directive to all packages." << endl;
    cout << "  -t, --trace MODE        Trace options." << endl;
    cout << endl;

    cout << "Examples:" << endl;
    cout << "  " << CLI_NAME << " hello.rex" << endl;
    cout << "  " << CLI_NAME << " mean.rex 1 2 3" << endl;
    cout << "  " << CLI_NAME << " --eval \"say 'Hello'\"" << endl;
    cout << "  " << CLI_NAME << " --eval \"do arg(1);say 'Hello';end\" 3" << endl;
    cout << "  echo \"say 123\" | " << CLI_NAME << " -" << endl;
    cout << "  cat hello.rex | " << CLI_NAME << " -" << endl;
    cout << "  seq 10 | " << CLI_NAME << " -e \"s = 0;do while lines() > 0;s += linein();end;say s\"" << endl;
    cout << "  " << CLI_NAME << " --time hello.rex" << endl;
}

void showHelpExamples()
{
    using std::cout;
    using std::endl;

    cout << CLI_NAME << " " << CLI_VERSION << endl;
    cout << "Open Object Rexx CLI" << endl;

    cout << R"HELP(
Examples

Run a script:
  eorexx hello.rex
  eorexx mean.rex 1 2 3

Evaluate code:
  eorexx --eval "say 'Hello!'"
  eorexx --eval "do arg(1);say 'Repeating...';end" 3

Read from standard input:
  echo "say 1/49" | eorexx -
  cat hello.rex | eorexx -
  curl https://.../hello.rex | eorexx -

Filter input:
  cat input.txt | eorexx --each "say right(linenumber, 4) line"
  seq 10 | eorexx --each "say line ** 2"
  find . -name "*.r*" | eorexx --each "if line~endsWith('rex') then say line"

Measure execution time:
  eorexx --time hello.rex

Inject package directives:
  eorexx --directive "TRACE ?A" hello.rex
  eorexx --directive-all "DIGITS 50" hello.rex
  eorexx --trace "?r" hello.rex

)HELP";

}


} // namespace eorexx
