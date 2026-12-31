#ifndef SC4_CIGZSOUNDCONFIG_H
#define SC4_CIGZSOUNDCONFIG_H

#include "gzcom.h"

class cIGZString;
class cRZString;

class cIGZSoundConfig : public cIGZUnknown
{
public:
	virtual bool EnumDefaultEntries() = 0;       // 0x0093756A
	virtual bool InitDBSegments() = 0;      // 0x00937159
	virtual bool EnumEntries(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context) = 0;
	virtual bool SetPath(const cIGZString &path) = 0;
	virtual bool ReadEntry(const cRZString &section, const cRZString &key, cRZString &value) = 0;
};

#endif
