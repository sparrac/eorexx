#include "Interpreter.hpp"

#include <cstring>

namespace eorexx
{

//---------------------------------------------------------------
// Constructor
//---------------------------------------------------------------

Interpreter::Interpreter()
    : m_instance(nullptr),
      m_context(nullptr)
{
    RexxCreateInterpreter(&m_instance,
                          &m_context,
                          nullptr);
}


//---------------------------------------------------------------
// Destructor
//---------------------------------------------------------------

Interpreter::~Interpreter()
{
    if (m_instance != nullptr)
    {
        m_instance->Terminate();
    }
}


//---------------------------------------------------------------
// Build ARG()
//---------------------------------------------------------------

RexxArrayObject Interpreter::buildArguments(
    const std::vector<std::string> &arguments)
{
    if (arguments.empty())
    {
        return m_context->NewArray(0);
    }

    //
    // ooRexx mantiene la compatibilidad con ARG():
    //
    // ARG(1) contiene todos los argumentos como una única cadena.
    //

    std::string argString;

    for (std::size_t i = 0; i < arguments.size(); ++i)
    {
        if (!argString.empty())
        {
            argString += ' ';
        }

        argString += arguments[i];
    }

    RexxArrayObject array = m_context->NewArray(1);

    m_context->ArrayPut(
        array,
        m_context->NewStringFromAsciiz(argString.c_str()),
        1);

    return array;
}


//---------------------------------------------------------------
// Build .local~SYSCARGS
//---------------------------------------------------------------

void Interpreter::buildSysArgs(
    const std::vector<std::string> &arguments)
{
    RexxDirectoryObject local =
        (RexxDirectoryObject)m_context->GetLocalEnvironment();

    RexxArrayObject array =
        m_context->NewArray(arguments.size());

    for (std::size_t i = 0; i < arguments.size(); ++i)
    {
        m_context->ArrayPut(
            array,
            m_context->NewStringFromAsciiz(arguments[i].c_str()),
            i + 1);
    }

    m_context->DirectoryPut(
        local,
        array,
        "SYSCARGS");
}


//---------------------------------------------------------------
// Execute script
//---------------------------------------------------------------

int Interpreter::runScript(
    const std::string &script,
    const std::vector<std::string> &arguments,
    const std::string &directive,
    bool globalDirective)
{
    RexxArrayObject rxArgs = buildArguments(arguments);

    buildSysArgs(arguments);

    if (!directive.empty())
    {
        applyDirective(directive, globalDirective);
    }
    
    RexxObjectPtr result =
        m_context->CallProgram(
            script.c_str(),
            rxArgs);

    int rc = (int)m_context->DisplayCondition();

    if (rc != 0)
    {
        return -rc;
    }

    if (result != NULLOBJECT)
    {
        m_context->ObjectToInt32(result, &rc);
    }

    return rc;
}


//---------------------------------------------------------------
// Execute string
//---------------------------------------------------------------

int Interpreter::runString(
    const std::string &program,
    const std::vector<std::string> &arguments)
{
    // New API

//    RexxArrayObject rxArgs = buildArguments(arguments);
//
//    buildSysArgs(arguments);
//
//    RexxRoutineObject routine =
//        m_context->NewRoutine(
//            "INSTORE",
//            program.c_str(),
//            program.length());
//
//    RexxObjectPtr result =
//        m_context->CallRoutine(
//            routine,
//            rxArgs);
//
//    int rc = (int)m_context->DisplayCondition();
//
//    if (rc != 0)
//    {
//        return -rc;
//    }
//
//    if (result != NULLOBJECT)
//    {
//        m_context->ObjectToInt32(result, &rc);
//    }
//
//    return rc;

    // Old API
    
    std::string argString;

    for (std::size_t i = 0; i < arguments.size(); ++i)
    {
        if (!argString.empty())
        {
            argString += ' ';
        }

        argString += arguments[i];
    }

    CONSTRXSTRING rxArgument;
    MAKERXSTRING(rxArgument,
                 const_cast<char *>(argString.c_str()),
                 argString.length());

    RXSTRING instore[2];

    instore[0].strptr =
        const_cast<char *>(program.c_str());

    instore[0].strlength =
        program.length();

    instore[1].strptr = nullptr;
    instore[1].strlength = 0;

    short rexxrc = 0;

    int rc = RexxStart(
        arguments.empty() ? 0 : 1,
        arguments.empty() ? nullptr : &rxArgument,
        "INSTORE",
        instore,
        nullptr,
        RXCOMMAND,
        nullptr,
        &rexxrc,
        nullptr);

    return rc ? rc : rexxrc;
}

int Interpreter::runStdin(const std::vector<std::string> &arguments)
{
    std::string program;
    std::string line;

    while (std::getline(std::cin, line))
    {
        program += line;
        program += '\n';
    }

    return runString(program, arguments);
}

//---------------------------------------------------------------
// Normalize package directive
//---------------------------------------------------------------

std::string Interpreter::normalizeDirective(
    const std::string &directive) const
{
    if (directive.empty())
    {
        return {};
    }

    //
    // Already a package directive?
    //

    if (directive.front() == ':')
    {
        return directive;
    }

    //
    // Otherwise prepend ::OPTIONS
    //

    return "::OPTIONS " + directive;
}

//---------------------------------------------------------------
// Apply package directive
//---------------------------------------------------------------

void Interpreter::applyDirective(
    const std::string &directive,
    bool globalDirective)
{
    if (directive.empty())
    {
        return;
    }

    std::string normalized =
        normalizeDirective(directive);

    RexxObjectPtr package =
        m_context->FindClass("PACKAGE");

    //
    // Define default package options
    //

    m_context->SendMessage2(
        package,
        "DEFAULTOPTIONS",
        m_context->CString("D"),
        m_context->NewStringFromAsciiz(
            normalized.c_str()));

    //
    // Apply once or globally
    //

    m_context->SendMessage2(
        package,
        "DEFAULTOPTIONS",
        m_context->CString("C"),
        m_context->Int64ToObject(
            globalDirective ? -1 : 1));
}

} // namespace eorexx
