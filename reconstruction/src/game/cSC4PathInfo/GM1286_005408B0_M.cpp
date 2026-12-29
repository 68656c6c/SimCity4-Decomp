// cSC4PathInfo shared model (gm339). Windows layout. vptr +0; hash set of paths at +0x1c.
// +0x04 secondary vptr (base at +4, constructor 0x00975633), +0x1c hash set (begin +0x20, end +0x24,
// capacity +0x28, count +0x2c), +0x30 flag, +0x31..+0x38 two unaligned dwords.
// Hash set node: next, key (path id / flags at +4), payload at +8.

#define PIV(n) virtual void v##n();

//@@block 005408B0
#include <hash_map>
class cISC4PathInfo_005408B0 {
public:
	virtual void v0();
};
class cGZPersistResource_005408B0 {
public:
	cGZPersistResource_005408B0();
	virtual void w0();
	int d[5];
};
class cSC4PathInfo_005408B0 : public cISC4PathInfo_005408B0, public cGZPersistResource_005408B0 {
public:
	cSC4PathInfo_005408B0(const cSC4PathInfo_005408B0& o);
	virtual void v0();
	virtual void w0();
	std::hash_map<unsigned long, float> set;   // +0x1c
	unsigned char f30;
	unsigned char f31[8];
};
#pragma code_seg(".text$005408B0")
cSC4PathInfo_005408B0::cSC4PathInfo_005408B0(const cSC4PathInfo_005408B0& o) : set(o.set), f30(o.f30)
{
	int i = 0;
	do {
		f31[i] = o.f31[i];
	} while (++i < 8);
}
#pragma code_seg()




