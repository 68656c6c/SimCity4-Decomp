#ifndef SC4_CRZCMDLINE_H
#define SC4_CRZCMDLINE_H

#include <vector>
#include "cRZString.h"

// Command line; built by 0x914E14, destroyed by 0x419490.
class cRZCmdLine
{
public:
	void ConvertStringArrayToString(const std::vector<cRZString> &array, cRZString &str);
	cRZCmdLine();
	void Construct(const char*);
	void Destruct();
	int argc() const;                                // 0x913E8A
	bool IsSwitchPresent(const cIGZString &name, cIGZString &value, bool) const;   // 0x009143CB
	bool IsSwitchPresent(const cIGZString &name) const;   // 0x00913EC2
	bool EraseArgument(int index);                    // 0x00914C25
	void ConvertStringToStringArray(const cRZString &str, std::vector<cRZString> &array);
	cRZCmdLine(const char *text);   // 0x914E14
	~cRZCmdLine();                  // 0x419490
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual const cRZString &GetArgument(int index) const;   // +0x40
	// The original calls GetArgument through the vtable of its local object, so through an inline wrapper.
	const cRZString &operator[](int index) const { return GetArgument(index); }
private:
	int field_0x04;
	std::vector<cRZString> arguments;   // +0x08
	cRZString field_0x14, field_0x28;
};

#endif
