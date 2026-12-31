#include <stdarg.h>
#include <stdio.h>
#include "cParseError.h"

extern char sBuf_0067A250_0067A250_0067A250[0x800];

#pragma code_seg(".text$0067A250")
nSCRes::cParseError::cParseError(const char *format, ...)
    : code(1)
{
    va_list arguments;
    va_start(arguments, format);
    _vsnprintf(sBuf_0067A250_0067A250_0067A250, 0x800, format, arguments);
    message = cRZString(sBuf_0067A250_0067A250_0067A250);
}
#pragma code_seg()
