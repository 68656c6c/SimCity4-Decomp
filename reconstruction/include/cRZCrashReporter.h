#ifndef SC4_CRZCRASHREPORTER_H
#define SC4_CRZCRASHREPORTER_H
// The framework's crash reporter (0x12C bytes): it installs an unhandled exception filter and writes a minidump.
// Names are inferred from what the code does; the layout is only partly known. cSC4App holds one at +0x1E8.
#include <list>
#include "cIGZMessageTarget2.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"

struct _EXCEPTION_POINTERS;

class cRZCrashSub
{
public:
	~cRZCrashSub();   // 0x00472DC0
	uint8_t data[0xB4];
};

class cRZCrashReporter
{
public:
	~cRZCrashReporter();                                    // 0x0091E524
	void SetDirectory(const cRZString &directory);          // 0x0091EFF9
	void SetOption(uint32_t index, bool value);             // 0x0091DEFE
	bool SetHooked(bool hooked);                            // 0x0091DF5C
	void WriteMiniDump(_EXCEPTION_POINTERS *exception);
	long HandleException(_EXCEPTION_POINTERS *exception);   // 0x00920415
	bool HasFiles();                                        // 0x0091F8B9
	void Notify(uint32_t type);
	void RemoveTarget(cIGZMessageTarget2 *target);
	void AddTarget(cIGZMessageTarget2 *target);             // 0x0091E137
	static long __stdcall UnhandledFilter(_EXCEPTION_POINTERS *exception);

	cRZString name0;             // +0x00
	cRZString name1;             // +0x14
	cRZString name2;             // +0x28
	cRZString name3;             // +0x3C
	cRZString dumpFileName;      // +0x50
	cRZCrashSub sub;             // +0x64
	bool options[8];             // +0x118
	bool hooked;                 // +0x120
	std::list<cRZAutoRefCount<cIGZMessageTarget2> > targets;   // +0x124
	long (__stdcall *previousFilter)(_EXCEPTION_POINTERS *);   // +0x128
};

#endif
