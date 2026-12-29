// flags: o1
// cBDD9D7A5Base (name inferred from f17_cellplayer): the second base of the
// cell player classes, vtable 0x00AD8FA4 (QI/AddRef/Release pure).
#include <stddef.h>
#include <string>
#include <ctype.h>
#include <stdlib.h>
#include "gzcom.h"
#include "cIGZString.h"

class cBDD9D7A5Base
{
public:
	cBDD9D7A5Base();
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual void IsFileNameValid(cIGZString *name);
	virtual bool Unknown04(cIGZString *name, int32_t *out);
	virtual bool Unknown05(uint32_t);
	virtual void Unknown06(uint32_t);
	virtual ~cBDD9D7A5Base();
private:
	uint32_t value04;
	bool flag08;
	bool flag09;
	uint32_t value0C;
};

#pragma code_seg(".text$00979426")
cBDD9D7A5Base::~cBDD9D7A5Base()
{
}

#pragma code_seg(".text$0097942D")
void cBDD9D7A5Base::IsFileNameValid(cIGZString *name)
{
	int32_t v[3];
	v[0] = 0;
	v[1] = 0;
	v[2] = 0;
	Unknown04(name, v);
}

#pragma code_seg(".text$0097996D")
cBDD9D7A5Base::cBDD9D7A5Base() : value04(0), flag08(true), flag09(false), value0C(0)
{
}

#pragma code_seg()
