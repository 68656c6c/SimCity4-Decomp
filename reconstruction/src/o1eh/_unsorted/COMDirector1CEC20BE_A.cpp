// flags: o1 eh
// The window-list factory and the wave stream factory (class 0x1104 bytes,
// vtable 0x00AD4ED8), cRZWinList slot 3 (creates a wave stream by name)
// and the COM director 0x1CEC20BE that registers both (exception handling
// functions).
#include <windows.h>
#include <string.h>
#include <string>
#include <list>
#include "gzcom.h"
#include "cIGZString.h"
#include "GZCOMDirectorSupport.h"

#include "gzcom.h"
#include "cIGZString.h"
#include "cRZAutoRefCount.h"

class cIGZWin;

class __declspec(novtable) cIGZWinList : public cIGZUnknown
{
public:
	virtual bool Slot3(const cIGZString &name, uint32_t iid, void **outPtr) = 0;
};

class cRZWinList : public cIGZWinList
{
public:
	cRZWinList();   // 0x0094A437
	virtual ~cRZWinList();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Slot3(const cIGZString &name, uint32_t iid, void **outPtr);

protected:
	uint32_t refCount;               // +0x04
	std::list<cIGZWin *> windows;    // +0x08
};

#pragma code_seg(".text$0094A4A6")
cIGZUnknown *CreateWinList()
{
	return new cRZWinList;
}

// CreateWaveStream (0x0094AB94, "return new cWaveStream;") is not in this file: its EH handler stub is the same
// code as CreateWinList's, and the original's linker folded both into one stub at 0x00A6F162. Two such
// file-local stubs can't both be placed there.

#pragma code_seg()
