// flags: o1
// f191: hex dump writer of a text stream object (virtual slot 14 writes a string).
#include <stdio.h>

struct sTextOut191 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0;
	virtual bool Write(const char *text) = 0;   // slot 14
	unsigned SetVoid(const char *data, unsigned count);
};

#pragma code_seg(".text$0092B36F")
unsigned sTextOut191::SetVoid(const char *data, unsigned count)
{
	char line[256];
	bool ok = Write("\nHEXDUMP:\n");
	for (unsigned i = 0; i < count; i++) {
		if (!ok)
			return 0;
		sprintf(line, "%02x ", data[i]);
		ok = Write(line) != 0;
		if ((i + 1) % 25 == 0) {
			if (ok && Write("\n"))
				ok = true;
			else
				ok = false;
		}
	}
	if (ok && Write("\n"))
		return 1;
	return 0;
}
#pragma code_seg()
