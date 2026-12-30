#include <string>

class cTextTarget_00679E00
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual void vfn_0x64();
	virtual void vfn_0x68();
	virtual void Format(const char *format, ...);   // +0x6c

	std::string text;   // +0x04
};

extern const char kDoubleFormat_00679E00[];   // 0x00AAEC04

#pragma code_seg(".text$00679E00")
// Writes a number and replaces the first decimal comma with a point.
void PrintDouble_00679E00(double value, cTextTarget_00679E00 &target)
{
	target.Format(kDoubleFormat_00679E00, value);
	int length = target.text.size();
	for (int i = 0; i < length; ++i)
	{
		if (target.text[i] == ',')
		{
			target.text[i] = '.';
			return;
		}
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/nSCRes/GM95_00679E00_M.cpp
// replaces-volatile: std::string size() and operator[]
