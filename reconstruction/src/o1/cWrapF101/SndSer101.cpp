// flags: o1
// The property value store objects of the sound framework (names inferred):
// two implementations of one serialization interface (slot 3 loads from a
// stream, slot 4 saves): a 12-byte binary one (vtable 0x00AD40F8) and the
// 0x54-byte text (XML) one (cCmdF101, see f101_cmd.cpp, vtable 0x00AD442C).
// ReadObj reads the type tag of a stream and loads the matching object;
// MakeObj creates one by kind and saves through it (both in f101_ser_nm.cpp,
// near misses: register choice); three wrappers.
#include "gzcom.h"
#include "cRZAutoRefCount.h"

struct cHelperF101
{
	uint32_t x, y;
	bool ReadObj(cIGZUnknown *stream, uint32_t arg);   // 0x009408A5
	bool MakeObj(uint32_t a, uint32_t b, bool text);   // 0x00940973
};

struct cWrapF101
{
	bool W0(uint32_t a, uint32_t b, uint32_t c);
	bool W1(uint32_t a, uint32_t b, uint32_t c);
	bool W2(cIGZUnknown *a, uint32_t b, uint32_t c);
};
#pragma code_seg(".text$00941636")
bool cWrapF101::W0(uint32_t a, uint32_t b, uint32_t c)
{
	cHelperF101 h;
	return h.MakeObj(a, (uint32_t)this, false);
}
#pragma code_seg(".text$0094164D")
bool cWrapF101::W1(uint32_t a, uint32_t b, uint32_t c)
{
	cHelperF101 h;
	return h.MakeObj(a, (uint32_t)this, true);
}
#pragma code_seg(".text$00941664")
bool cWrapF101::W2(cIGZUnknown *a, uint32_t b, uint32_t c)
{
	cHelperF101 h;
	return h.ReadObj(a, (uint32_t)this);
}
#pragma code_seg()
