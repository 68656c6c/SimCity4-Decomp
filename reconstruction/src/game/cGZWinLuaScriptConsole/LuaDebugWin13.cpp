typedef unsigned int uint32_t;





#include "cRZAutoRefCount.h"

struct cI12c
{
	virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
	virtual int s9(uint32_t);
	virtual int vfn_0x28(uint32_t);
	virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual bool s20(uint32_t, int, int, int, int *, int, int);
};


struct Obj14
{
	int Get8B09E0();
	void fn8B1110();
	char unknown_0x00[0x12c]; cI12c *field_0x12c;
};

#pragma code_seg(".text$008B1110")
void Obj14::fn8B1110()
{
	int id = Get8B09E0();
	if (id != -1)
	{
		int n = 0;
		if (field_0x12c->s20(id, 0, 0, 0, &n, 0, 0))
		{
			if (n == 0)
			{
				field_0x12c->s9(id);
				return;
			}
			while (n > 0)
				n = field_0x12c->vfn_0x28(id);
		}
	}
}
#pragma code_seg()
