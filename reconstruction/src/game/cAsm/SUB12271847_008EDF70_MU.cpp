// Software rasterizer run-time assembler: forward jumps whose displacement is patched later (names inferred).
#include <deque>
#include <string.h>
typedef unsigned char u8_008EDF70;
typedef unsigned int u32_008EDF70;

struct sInst_008EDF70
{
	u32_008EDF70 len;
	u32_008EDF70 id;
	u8_008EDF70 code[16];
	u32_008EDF70 x0, x1, x2, x3;
	void Append(u8_008EDF70 b) { code[len] = b; len++; }
	void Reset() { len = 0; id++; }
};

// Address of a displacement that is filled in when the target is known. Returned through a hidden pointer:
// the caller 0x008EFFF0 passes the address of a temporary first and reads the result through eax.
struct sForwardJump_008EDF70
{
	u8_008EDF70 *displacement;
	sForwardJump_008EDF70(u8_008EDF70 *d) : displacement(d) {}
};

class cAsm_008EDF70
{
public:
	u32_008EDF70 pad0;
	u8_008EDF70 *out;
	sInst_008EDF70 cur;
	std::deque<sInst_008EDF70> q;
	void Put(u8_008EDF70 b) { cur.Append(b); }
	void Flush();                                       // 0x008ECCA0
	void WriteOut()
	{
		u8_008EDF70 *p = out;
		for (int i = 0; i < (int)cur.len; i++)
			*p++ = cur.code[i];
		out = p;
	}
	sForwardJump_008EDF70 JccRel32(int cc);   // 0x008EDF70
};

#pragma code_seg(".text$008EDF70")
sForwardJump_008EDF70 cAsm_008EDF70::JccRel32(int cc)
{
	Flush();
	cur.Reset();
	u8_008EDF70 opcode = (u8_008EDF70)(cc + 0x80);
	Put(0xf);
	Put(opcode);
	Put(0);
	Put(0);
	Put(0);
	Put(0);
	cur.x3 = 1;
	cur.x0 = 3;
	u32_008EDF70 &rd = cur.x1;
	u32_008EDF70 &wr = cur.x2;
	rd = 0;
	wr = 0;
	Flush();
	WriteOut();
	u8_008EDF70 *displacement = out - 4;
	return sForwardJump_008EDF70(displacement);
}

#pragma code_seg()
