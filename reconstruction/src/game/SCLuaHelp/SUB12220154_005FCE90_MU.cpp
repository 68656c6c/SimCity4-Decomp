#include <map>
#include <vector>

#include <ctype.h>
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"

struct IScriptStack_005FCE90
{
	virtual void vfn_0x00_005FCE90(); virtual void vfn_0x04_005FCE90(); virtual void vfn_0x08_005FCE90(); virtual void vfn_0x0c_005FCE90();
	virtual void vfn_0x10_005FCE90(); virtual void vfn_0x14_005FCE90(); virtual void vfn_0x18_005FCE90(); virtual void vfn_0x1c_005FCE90();
	virtual void vfn_0x20_005FCE90(); virtual void vfn_0x24_005FCE90(); virtual void vfn_0x28_005FCE90();
	virtual void Pop(int count);                                // +0x02C
	virtual void vfn_0x30_005FCE90(); virtual void vfn_0x34_005FCE90(); virtual void vfn_0x38_005FCE90(); virtual void vfn_0x3c_005FCE90();
	virtual void vfn_0x40_005FCE90(); virtual void vfn_0x44_005FCE90(); virtual void vfn_0x48_005FCE90(); virtual void vfn_0x4c_005FCE90();
	virtual void vfn_0x50_005FCE90(); virtual void vfn_0x54_005FCE90(); virtual void vfn_0x58_005FCE90(); virtual void vfn_0x5c_005FCE90();
	virtual const char *ToText(int index);                      // +0x060
	virtual void vfn_0x64_005FCE90(); virtual void vfn_0x68_005FCE90(); virtual void vfn_0x6c_005FCE90(); virtual void vfn_0x70_005FCE90();
	virtual void vfn_0x74_005FCE90(); virtual void vfn_0x78_005FCE90(); virtual void vfn_0x7c_005FCE90(); virtual void vfn_0x80_005FCE90();
	virtual void vfn_0x84_005FCE90(); virtual void vfn_0x88_005FCE90(); virtual void vfn_0x8c_005FCE90(); virtual void vfn_0x90_005FCE90();
	virtual void vfn_0x94_005FCE90(); virtual void vfn_0x98_005FCE90(); virtual void vfn_0x9c_005FCE90();
	virtual void PushElement(int tableIndex, int element);      // +0x0A0
	virtual void vfn_0xa4_005FCE90(); virtual void vfn_0xa8_005FCE90(); virtual void vfn_0xac_005FCE90(); virtual void vfn_0xb0_005FCE90();
	virtual void vfn_0xb4_005FCE90(); virtual void vfn_0xb8_005FCE90(); virtual void vfn_0xbc_005FCE90(); virtual void vfn_0xc0_005FCE90();
	virtual void vfn_0xc4_005FCE90(); virtual void vfn_0xc8_005FCE90(); virtual void vfn_0xcc_005FCE90(); virtual void vfn_0xd0_005FCE90();
	virtual void vfn_0xd4_005FCE90(); virtual void vfn_0xd8_005FCE90(); virtual void vfn_0xdc_005FCE90(); virtual void vfn_0xe0_005FCE90();
	virtual void vfn_0xe4_005FCE90(); virtual void vfn_0xe8_005FCE90(); virtual void vfn_0xec_005FCE90(); virtual void vfn_0xf0_005FCE90();
	virtual void vfn_0xf4_005FCE90(); virtual void vfn_0xf8_005FCE90(); virtual void vfn_0xfc_005FCE90();
	virtual int GetElementCount(int tableIndex);                // +0x100
	virtual void vfn_0x104_005FCE90(); virtual void vfn_0x108_005FCE90(); virtual void vfn_0x10c_005FCE90(); virtual void vfn_0x110_005FCE90();
	virtual void vfn_0x114_005FCE90(); virtual void vfn_0x118_005FCE90(); virtual void vfn_0x11c_005FCE90();
	virtual bool IsTable(int index);                            // +0x120
	virtual void vfn_0x124_005FCE90();
	virtual bool IsNil(int index);                              // +0x128
};
typedef std::vector<cRZString> StringVector_005FCE90;
#pragma code_seg(".text$005FCE90")
bool ReadTableAsArray_005FCE90(IScriptStack_005FCE90 *stack, StringVector_005FCE90 &values, int tableIndex)
{
	if (!stack->IsTable(tableIndex))
	{
		values.clear();
		cRZString text(stack->ToText(tableIndex));
		values.push_back(text);
		return true;
	}
	int count = stack->GetElementCount(tableIndex);
	if (count > 0)
	{
		values.resize(count);
		for (int i = 1; i <= count; ++i)
		{
			stack->PushElement(tableIndex, i);
			if (!stack->IsNil(-1))
			{
				cRZString text(stack->ToText(-1));
				values[i - 1] = text;
			}
			stack->Pop(1);
		}
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
