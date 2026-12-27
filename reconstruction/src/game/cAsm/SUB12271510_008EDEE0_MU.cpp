// Software rasterizer run-time assembler: forward jumps whose displacement_008EDEE0 is patched later (names inferred).
#include <deque>
#include <string.h>
typedef unsigned char u8_008EDEE0;
typedef unsigned int u32_008EDEE0;

struct sInst_008EDEE0
{
	u32_008EDEE0 len;
	u32_008EDEE0 id;
	u8_008EDEE0 code[16];
	u32_008EDEE0 x0, x1, x2, x3;
	void Append(u8_008EDEE0 b) { code[len] = b; len++; }
	void Reset() { len = 0; id++; }
};

// Address of a displacement_008EDEE0 that is filled in when the target is known. Returned through a hidden pointer:
// the caller 0x008EFFF0 passes the address of a temporary first and reads the result through eax.
struct sForwardJump_008EDEE0
{
	u8_008EDEE0 *displacement_008EDEE0;
	sForwardJump_008EDEE0(u8_008EDEE0 *d) : displacement_008EDEE0(d) {}
};

class cAsm_008EDEE0
{
public:
	u32_008EDEE0 pad0;
	u8_008EDEE0 *out;
	sInst_008EDEE0 cur;
	std::deque<sInst_008EDEE0> q;
	void Put32_008EDEE0(u32_008EDEE0 v)
	{
		cur.code[cur.len] = (u8_008EDEE0)v;
		cur.code[cur.len + 1] = (u8_008EDEE0)(v >> 8);
		cur.code[cur.len + 2] = (u8_008EDEE0)(v >> 16);
		cur.code[cur.len + 3] = (u8_008EDEE0)(v >> 24);
		cur.len += 4;
	}
	void Flush();                                       // 0x008ECCA0
	void WriteOut_008EDEE0()
	{
		u8_008EDEE0 *p = out;
		for (int i = 0; i < (int)cur.len; i++)
			*p++ = cur.code[i];
		out = p;
	}
	sForwardJump_008EDEE0 JmpRel32();           // 0x008EDEE0
	sForwardJump_008EDEE0 JccRel8(int cc);    // 0x008EE020
};

#pragma code_seg(".text$008EDEE0")
sForwardJump_008EDEE0 cAsm_008EDEE0::JmpRel32()
{
	Flush();
	cur.Reset();
	cur.Append(0xe9);
	Put32_008EDEE0(0);
	cur.x3 = 1;
	cur.x0 = 3;
	// read and write masks through references, as in the integrated emitters of this class
	u32_008EDEE0 &rd = cur.x1;
	u32_008EDEE0 &wr = cur.x2;
	rd = 0;
	wr = 0;
	Flush();
	WriteOut_008EDEE0();
	return sForwardJump_008EDEE0(out - 4);
}

#pragma code_seg(".text$008EE020")
sForwardJump_008EDEE0 cAsm_008EDEE0::JccRel8(int cc)
{
	Flush();
	cur.Reset();
	cur.Append((u8_008EDEE0)(cc + 0x70));
	cur.Append(0);
	cur.x3 = 1;
	cur.x0 = 3;
	u32_008EDEE0 &rd = cur.x1;
	u32_008EDEE0 &wr = cur.x2;
	rd = 0;
	wr = 0;
	Flush();
	WriteOut_008EDEE0();
	return sForwardJump_008EDEE0(out - 1);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
