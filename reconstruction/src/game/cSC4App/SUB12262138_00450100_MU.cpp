// codegen-only: plain form tested (596 B, rel 0.391: extra vtable stores).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"

bool RZFileExists_00450100(const cIGZString &path);                                          // 0x00919E96
bool RZSplitPathStrings_00450100(const cRZString *path, cRZString *parts, int *partCount);   // 0x0091958B

class cIGZFrameWorkHooks_00450100
{
public:
	virtual void vfn_0x00_00450100();
};
class cIGZSystemService
{
public:
	virtual void vfn_0x00_00450100();
};
class cIGZMessageTarget_00450100
{
public:
	virtual void vfn_0x00_00450100();
};
class cISC4App_00450100
{
public:
	virtual void vfn_0x00_00450100();
	virtual void vfn_0x04_00450100();
	virtual void vfn_0x08_00450100();
	virtual void vfn_0x0c_00450100();
	virtual void vfn_0x10_00450100();
	virtual void vfn_0x14_00450100();
	virtual void vfn_0x18_00450100();
	virtual void vfn_0x1c_00450100();
	virtual void vfn_0x20_00450100();
	virtual void vfn_0x24_00450100();
	virtual void vfn_0x28_00450100();
	virtual void vfn_0x2c_00450100();
	virtual void vfn_0x30_00450100();
	virtual void vfn_0x34_00450100();
	virtual void vfn_0x38_00450100();
	virtual void vfn_0x3c_00450100();
	virtual void vfn_0x40_00450100();
	virtual void vfn_0x44_00450100();
	virtual void vfn_0x48_00450100();
	virtual void vfn_0x4c_00450100();
	virtual void vfn_0x50_00450100();
	virtual void vfn_0x54_00450100();
	virtual void vfn_0x58_00450100();
	virtual void vfn_0x5c_00450100();
	virtual void vfn_0x60_00450100();
	virtual void vfn_0x64_00450100();
	virtual void vfn_0x68_00450100();
	virtual void vfn_0x6c_00450100();
	virtual void vfn_0x70_00450100();
	virtual void vfn_0x74_00450100();
	virtual void vfn_0x78_00450100();
	virtual void vfn_0x7c_00450100();
	virtual void vfn_0x80_00450100();
	virtual void vfn_0x84_00450100();
	virtual void vfn_0x88_00450100();
	virtual void vfn_0x8c_00450100();
	virtual void vfn_0x90_00450100();
	virtual void vfn_0x94_00450100();
	virtual void vfn_0x98_00450100();
	virtual void vfn_0x9c_00450100();
	virtual void vfn_0xa0_00450100();
	virtual void vfn_0xa4_00450100();
	virtual void vfn_0xa8_00450100();
	virtual void vfn_0xac_00450100();
	virtual void vfn_0xb0_00450100();
	virtual void vfn_0xb4_00450100();
	virtual void vfn_0xb8_00450100();
	virtual void vfn_0xbc_00450100();
	virtual void vfn_0xc0_00450100();
	virtual void vfn_0xc4_00450100();
	virtual void vfn_0xc8_00450100();
	virtual void vfn_0xcc_00450100();
	virtual void vfn_0xd0_00450100();
	virtual void vfn_0xd4_00450100();
	virtual void vfn_0xd8_00450100();
	virtual void vfn_0xdc_00450100();
	virtual void vfn_0xe0_00450100();
	virtual void vfn_0xe4_00450100();
	virtual void vfn_0xe8_00450100();
	virtual void vfn_0xec_00450100();
	virtual void vfn_0xf0_00450100();
	virtual void vfn_0xf4_00450100();
	virtual void vfn_0xf8_00450100();
	virtual void vfn_0xfc_00450100();
	virtual void vfn_0x100_00450100();
	virtual void vfn_0x104_00450100();
	virtual void GetTestScriptDirectory_00450100(cRZString &path);   // 0x108
};
class cSC4App_00450100 : public cIGZFrameWorkHooks_00450100, public cIGZSystemService, public cIGZMessageTarget_00450100, public cISC4App_00450100
{
public:
	bool FindTestScript(cRZString &fileName);
};
#pragma code_seg(".text$00450100")
// looks for the script as named, then in the script directory, then below the second part of that path
bool cSC4App_00450100::FindTestScript(cRZString &fileName)
{
	if (RZFileExists_00450100(fileName))
		return true;
	cRZString name(fileName);
	cRZString directory;
	GetTestScriptDirectory_00450100(directory);
	fileName = directory + name;
	if (RZFileExists_00450100(fileName))
		return true;
	int partCount = 2;
	cRZString parts[2];
	RZSplitPathStrings_00450100(&directory, parts, &partCount);
	fileName = parts[1] + name;
	if (RZFileExists_00450100(fileName))
		return true;
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
