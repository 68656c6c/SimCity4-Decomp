// Copy constructor of cIGZExceptionBase, the abstract base of nSCRes::cParseError. It is
// called only through the catchable type table of the thrown cParseError (0x00B024B0, type
// name at 0x00B0A530).
#include "cIGZExceptionBase.h"

#pragma code_seg(".text$00596740")
cIGZExceptionBase::cIGZExceptionBase(const cIGZExceptionBase &other)
{
}
#pragma code_seg()
