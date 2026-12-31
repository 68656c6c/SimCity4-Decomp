// flags: o1
// DirectSound driver: picks the device to open. With two records the second one if the first
// is the "Primary" entry, with more the first record that has no GUID or one whose first
// three fields are zero, otherwise record 0.
#include <string.h>
#include <string>
#include <vector>
#include "gzcom.h"

struct sGuid_00874F7C { uint32_t data1; uint16_t data2; uint16_t data3; uint8_t data4[8]; };

class cBrowserString_00874F7C
{
public:
	~cBrowserString_00874F7C();   // 0x00414250
	virtual void vfn_0x00();
	std::string text;      // +0x04
	uint32_t pad_0x10;       // +0x10
};

struct sDevRec_00874F7C       // 0x2C bytes
{
	sGuid_00874F7C *guid;
	cBrowserString_00874F7C description;  // +0x04
	cBrowserString_00874F7C module;       // +0x18
};

struct V0_00874F7C {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0;
	virtual void OpenDevice(uint32_t a, uint32_t b, uint32_t deviceIndex);   // slot 24
	void SelectDev(uint32_t a, uint32_t b);

	uint8_t pad_0x04[0x90];
	std::vector<sDevRec_00874F7C> devices;   // +0x94
};

#pragma code_seg(".text$00874F7C")
void V0_00874F7C::SelectDev(uint32_t a, uint32_t b)
{
	if (devices.size() == 1)
	{
		OpenDevice(a, b, 0);
		return;
	}
	if (devices.size() == 2)
	{
		if (_strnicmp(devices[0].description.text.c_str(), "Primary", 7) == 0)
		{
			OpenDevice(a, b, 1);
			return;
		}
		OpenDevice(a, b, 0);
		return;
	}
	uint32_t count = devices.size();
	for (uint32_t i = 0; i < count; i++)
	{
		const sGuid_00874F7C *guid = devices[i].guid;
		if (!guid || (guid->data1 == 0 && guid->data2 == 0 && guid->data3 == 0))
		{
			OpenDevice(a, b, i);
			return;
		}
	}
	OpenDevice(a, b, 0);
}

#pragma code_seg()
