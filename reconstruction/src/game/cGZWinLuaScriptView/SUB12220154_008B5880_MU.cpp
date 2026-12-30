#include <string.h>
#include <string>
#include "cRZString.h"
typedef unsigned int uint32_t;

#include <new>
#include "cRZAutoRefCount.h"

class cSCLua_008B5880;
struct cDbgMgr_008B5880
{
	int GetStackDepth(cSCLua_008B5880 *lua);   // 0x8AE780
	bool GetPos(cSCLua_008B5880 *lua, int level, cRZString *source, int *line);   // 0x8B1D60
};
struct cIGZWinListBox { virtual void vfn_0x0_008B5880(); virtual void vfn_0x4_008B5880(); virtual void vfn_0x8_008B5880(); virtual void vfn_0xc_008B5880(); virtual void vfn_0x10_008B5880(); virtual void vfn_0x14_008B5880(); virtual void vfn_0x18_008B5880(); virtual void vfn_0x1c_008B5880(); virtual void vfn_0x20_008B5880(); virtual void vfn_0x24_008B5880(); virtual void vfn_0x28_008B5880(); virtual void vfn_0x2c_008B5880(); virtual void vfn_0x30_008B5880(); virtual void vfn_0x34_008B5880(); virtual void vfn_0x38_008B5880(); virtual void vfn_0x3c_008B5880(); virtual void vfn_0x40_008B5880(); virtual void vfn_0x44_008B5880(); virtual void vfn_0x48_008B5880(); virtual void vfn_0x4c_008B5880(); virtual void vfn_0x50_008B5880(); virtual void vfn_0x54_008B5880(); virtual void vfn_0x58_008B5880(); virtual void vfn_0x5c_008B5880(); virtual void vfn_0x60_008B5880(); virtual void vfn_0x64_008B5880(); virtual void vfn_0x68_008B5880(); virtual void vfn_0x6c_008B5880(); virtual void vfn_0x70_008B5880(); virtual void vfn_0x74_008B5880(); virtual void vfn_0x78_008B5880(); virtual void vfn_0x7c_008B5880(); virtual void vfn_0x80_008B5880(); virtual void vfn_0x84_008B5880(); virtual void vfn_0x88_008B5880(); virtual void vfn_0x8c_008B5880(); virtual void vfn_0x90_008B5880(); virtual void vfn_0x94_008B5880(); virtual void vfn_0x98_008B5880(); virtual void vfn_0x9c_008B5880(); virtual void vfn_0xa0_008B5880(); virtual void vfn_0xa4_008B5880(); virtual void vfn_0xa8_008B5880(); virtual void vfn_0xac_008B5880(); virtual void vfn_0xb0_008B5880(); virtual void vfn_0xb4_008B5880(); virtual void vfn_0xb8_008B5880(); virtual void vfn_0xbc_008B5880(); virtual void vfn_0xc0_008B5880(); virtual void vfn_0xc4_008B5880(); virtual void vfn_0xc8_008B5880(); virtual void vfn_0xcc_008B5880(); virtual void vfn_0xd0_008B5880(); virtual void vfn_0xd4_008B5880(); virtual void vfn_0xd8_008B5880(); virtual void vfn_0xdc_008B5880(); virtual void vfn_0xe0_008B5880(); virtual void vfn_0xe4_008B5880(); virtual void vfn_0xe8_008B5880(); virtual void vfn_0xec_008B5880(); virtual void vfn_0xf0_008B5880(); virtual void vfn_0xf4_008B5880(); virtual void vfn_0xf8_008B5880(); virtual void vfn_0xfc_008B5880(); virtual void vfn_0x100_008B5880(); virtual void vfn_0x104_008B5880(); virtual void vfn_0x108_008B5880(); virtual void vfn_0x10c_008B5880(); virtual void vfn_0x110_008B5880(); virtual void vfn_0x114_008B5880(); virtual void vfn_0x118_008B5880(); virtual void vfn_0x11c_008B5880(); virtual void vfn_0x120_008B5880(); virtual void vfn_0x124_008B5880(); virtual void vfn_0x128_008B5880(); virtual void vfn_0x12c_008B5880(); virtual void vfn_0x130_008B5880(); virtual void vfn_0x134_008B5880(); virtual void vfn_0x138_008B5880(); virtual void vfn_0x13c_008B5880(); virtual void vfn_0x140_008B5880(); virtual void vfn_0x144_008B5880(); virtual void vfn_0x148_008B5880(); virtual void vfn_0x14c_008B5880(); virtual void vfn_0x150_008B5880(); virtual void vfn_0x154_008B5880(); virtual void vfn_0x158_008B5880(); virtual void vfn_0x15c_008B5880(); virtual void vfn_0x160_008B5880(); virtual void vfn_0x164_008B5880(); virtual void vfn_0x168_008B5880(); virtual void vfn_0x16c_008B5880(); virtual void vfn_0x170_008B5880(); virtual void vfn_0x174_008B5880(); virtual void vfn_0x178_008B5880(); virtual void vfn_0x17c_008B5880(); virtual void vfn_0x180_008B5880(); virtual void vfn_0x184_008B5880(); virtual void vfn_0x188_008B5880(); virtual void vfn_0x18c_008B5880(); virtual void vfn_0x190_008B5880(); virtual void vfn_0x194_008B5880(); virtual void vfn_0x198_008B5880(); virtual void vfn_0x19c_008B5880(); virtual void vfn_0x1a0_008B5880(); virtual void vfn_0x1a4_008B5880(); virtual void vfn_0x1a8_008B5880(); virtual void vfn_0x1ac_008B5880(); virtual void vfn_0x1b0_008B5880(); virtual void vfn_0x1b4_008B5880(); virtual void vfn_0x1b8_008B5880(); virtual void vfn_0x1bc_008B5880(); virtual void vfn_0x1c0_008B5880(); virtual void vfn_0x1c4_008B5880(); virtual void vfn_0x1c8_008B5880(); virtual void vfn_0x1cc_008B5880(); virtual void vfn_0x1d0_008B5880(); virtual void vfn_0x1d4_008B5880(); virtual void vfn_0x1d8_008B5880(); virtual void vfn_0x1dc_008B5880(); virtual void vfn_0x1e0_008B5880(); virtual void vfn_0x1e4_008B5880(); virtual void vfn_0x1e8_008B5880(); virtual void vfn_0x1ec_008B5880(); virtual void vfn_0x1f0_008B5880(); virtual void vfn_0x1f4_008B5880(); virtual void vfn_0x1f8_008B5880(); virtual void vfn_0x1fc_008B5880(); virtual void vfn_0x200_008B5880(); virtual void vfn_0x204_008B5880(); virtual void vfn_0x208_008B5880(); virtual void vfn_0x20c_008B5880(); virtual void vfn_0x210_008B5880(); virtual void vfn_0x214_008B5880(); virtual void vfn_0x218_008B5880(); virtual void vfn_0x21c_008B5880(); virtual void vfn_0x220_008B5880(); virtual void vfn_0x224_008B5880(); virtual void vfn_0x228_008B5880(); virtual void vfn_0x22c_008B5880(); virtual void vfn_0x230_008B5880(); virtual void vfn_0x234_008B5880(); virtual void vfn_0x238_008B5880(); virtual void vfn_0x23c_008B5880(); virtual void vfn_0x240_008B5880(); virtual void vfn_0x244_008B5880(); virtual void vfn_0x248_008B5880(); virtual void vfn_0x24c_008B5880(); virtual void vfn_0x250_008B5880(); virtual void vfn_0x254_008B5880(); virtual void vfn_0x258_008B5880(); virtual void vfn_0x25c_008B5880(); virtual void vfn_0x260_008B5880(); virtual void vfn_0x264_008B5880(); virtual void vfn_0x268_008B5880(); virtual void vfn_0x26c_008B5880(); virtual void vfn_0x270_008B5880(); virtual void SelectRow(int row, int flag); };   // slot 157
struct cGZWinLuaScriptView_008B5880
{
	char pad_0x0[0x13c];
	cRZAutoRefCount<cSCLua_008B5880> lua;
	char pad_0x140[4];
	cIGZWinListBox *callStackList;
	char pad_0x148[4];
	cDbgMgr_008B5880 debugManager;
	char pad_0x14d[0x164 - 0x14d];
	int callLevel;

	bool ShowSource_008B5880(cRZString *source, int line);   // 0x8B53C0
	bool SetViewByCallLevel(int level);
};

#pragma code_seg(".text$008B5880")
bool cGZWinLuaScriptView_008B5880::SetViewByCallLevel(int level)
{
	bool found = false;
	if (level < debugManager.GetStackDepth(lua))
	{
		callLevel = level;
		int line;
		cRZString source;
		if (debugManager.GetPos(lua, level, &source, &line))
		{
			ShowSource_008B5880(&source, line);
			found = true;
		}
		if (callStackList)
			callStackList->SelectRow(callLevel, 1);
	}
	return found;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
