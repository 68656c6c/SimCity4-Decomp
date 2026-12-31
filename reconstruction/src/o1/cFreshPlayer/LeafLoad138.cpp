// flags: o1
// NEAR MISSES (not matching; kept for reference)
// cFreshPlayer (name from the Mac build; class ID 0x3C1CF59E, created by director
// 0xFD53FF17 and by cClassBDDA72DD::LoadChild, 0x4144 bytes, constructor
// 0x009489AE): the leaf implementation of interface 0xDC1CF595 (vtable
// 0x00AD4B48, 37 interface slots and 28 of its own) that cClassBDDA72DD
// manages. It owns a 64x64 grid of cell objects built from a 0x4048-byte
// data record (cFreshScore), a listener position and radius, a volume
// (0..0x400) with a fader thread object, and the same 3x3 grid settings as
// cClassBDDA72DD. Its +4 interface (vtable 0x00AD4B34) is the tick target it
// registers with the 0x23CECBA0 service while started. A static critical
// section (0x00B634AC) guards most methods. The member names below are inferred unless a remark says otherwise.
#include <string.h>
#include <stdlib.h>
#include <list>
#include <string.h>
#include <string>
#include "cRZString.h"
#include "cRZRandom.h"
#include "cRZTimer.h"
#include "cBDDA72DDCellObj.h"
#include "cBDDA72DDPos.h"
#include "cGZPersistResourceKey.h"
#include "cFreshScore.h"
#include "cI5B34F0AF.h"
#include "cIDC1CF595.h"
#include "cRZCriticalSection.h"
#include "cRZPathParts.h"
#include "cFreshPlayer.h"

#pragma intrinsic(memset)

class cFreshPlayer;

// one entry of the data record's grid

// the data record (constructor 0x0094585F, 0x4048 bytes)

struct sStr
{
	void *vt;
	std::string s;
	uint32_t rc;
	sStr(const std::string &o);
	sStr(const sStr &o, uint32_t pos = 0, uint32_t cnt = (uint32_t)-1);
};
struct sData5C { bool Load(sStr path); };

#pragma code_seg(".text$00948CB4")
bool cFreshPlayer::LoadPath(const cIGZString &path)
{
	cRZPathParts parts((const cRZString &)path);
	cRZString dir(parts.GetDirectory());
	cRZString file(parts.GetNameAndExtension());
	return LoadFile(dir, file);
}

#pragma code_seg(".text$00948D5F")
bool cFreshPlayer::LoadFile(const cRZString &directory, const cRZString &fileName)
{
	data = new cFreshScore;
	sStr path((std::string)(directory + fileName));
	((sData5C *)data)->Load(path);
	return SetDataAndName(data, directory);
}

