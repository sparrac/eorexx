#include "Version.hpp"
#include "config.hpp"

#include <oorexxapi.h>

#include <string>
#include <cstring>

namespace eorexx
{

std::string getCliVersion()
{
    return std::string(CLI_NAME) + " " + CLI_VERSION;
}


std::string getEngineVersion()
{
    char *buffer = RexxGetVersionInformation();

    if (buffer == nullptr)
    {
        return {};
    }

    std::string version(buffer);

    RexxFreeMemory(buffer);

    return version;
}


std::string getRexxVersion()
{
    RexxInstance* instance = nullptr;
    RexxThreadContext* context = nullptr;

    // 1. Create interpreter
    RexxCreateInterpreter(&instance, &context, nullptr);

    // 2. Execute "parse version v; return v"
    const char* code = "parse version v; return v";
    RexxRoutineObject routine = context->NewRoutine("version", code, std::strlen(code));
    RexxObjectPtr result = context->CallRoutine(routine, nullptr);

    // 3. Convert result from RexxObjectPtr to std::string
    std::string version = context->ObjectToStringValue(result);

    // 4. Free the instance
    instance->Terminate();

    return version;
}


std::string getVersion()
{
    return getCliVersion() + ' ' + getRexxVersion();
}

} // namespace eorexx
