#include <stdarg.h>
#include <stdio.h>
#include "cParseError.h"

extern char sBuf_0067A180_0067A180[0x800];

#pragma code_seg(".text$0067A180")
nSCRes::cParseError::cParseError(uint32_t errorCode, const char *format, ...)
    : code(errorCode)
{
    va_list arguments;
    va_start(arguments, format);
    _vsnprintf(sBuf_0067A180_0067A180, 0x800, format, arguments);
    message = cRZString(sBuf_0067A180_0067A180);
}
#pragma code_seg()
