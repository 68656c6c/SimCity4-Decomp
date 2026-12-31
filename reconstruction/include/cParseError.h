#ifndef SC4_CPARSEERROR_H
#define SC4_CPARSEERROR_H
// nSCRes::cParseError: thrown by the command parser and its commands when a line of a script cannot be read. 0x1c bytes.
// Original names: the class and its namespace (type descriptor 0x00B0A548), the first two constructors (names/mac64_pairs.tsv).
// The names of the members are ours.
#include "cIGZExceptionBase.h"
#include "cRZString.h"
#include "gzcom.h"

namespace nSCRes
{
class cParseError : public cIGZExceptionBase   // vtable 0x00AA0328
{
public:
	cParseError(uint32_t errorCode, const char *format, ...);   // 0x0067A180
	cParseError(const char *format, ...);                       // 0x0067A250: the code is 1
	cParseError(const cParseError &other);                      // 0x0059BD70
	~cParseError();                                             // 0x005998C0
	virtual const char *What() const { return message.c_str(); }   // 0x00517F70, the name is ours

	uint32_t code;       // +0x04
	cRZString message;   // +0x08
};
}

#endif
