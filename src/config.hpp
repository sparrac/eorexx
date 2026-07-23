#ifndef EOREXX_CONFIG_HPP_INCLUDED
#define EOREXX_CONFIG_HPP_INCLUDED

//
// eorexx
//
// Global configuration
//

namespace eorexx
{
    //
    // Program information
    //

    inline constexpr char CLI_NAME[]        = "eorexx";
    inline constexpr char CLI_DESCRIPTION[] = "Enhanced Open Object Rexx CLI";
    inline constexpr char CLI_VERSION[]     = "0.1.0";

    //
    // Exit codes
    //

    enum class ExitCode : int
    {
        Success          = 0,
        Failure          = 1,
        InvalidArguments = 2,
        RexxError        = 10
    };

} // namespace eorexx

#endif
