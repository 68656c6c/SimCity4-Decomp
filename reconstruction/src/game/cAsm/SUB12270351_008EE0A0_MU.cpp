// Software rasterizer run-time assembler: conditional jump with a 32 bit displacement (names inferred).
#include <deque>
#include <string.h>
typedef unsigned char u8_008EE0A0;
typedef unsigned int u32_008EE0A0;

struct sInst_008EE0A0
{
	u32_008EE0A0 len;
	u32_008EE0A0 id;
	u8_008EE0A0 code[16];
	u32_008EE0A0 x0, x1, x2, x3;
	void Append(const u8_008EE0A0 &b) { code[len] = b; len++; }
	void Reset() { len = 0; id++; }
};

class cAsm_008EE0A0
{
public:
	u32_008EE0A0 pad0;
	u8_008EE0A0 *out;
	sInst_008EE0A0 cur;
	std::deque<sInst_008EE0A0> q;
	void Put(const u8_008EE0A0 &b) { cur.Append(b); }
	void Flush();                                       // 0x008ECCA0
	void WriteOut_008EE0A0()
	{
		u8_008EE0A0 *p = out;
		for (int i = 0; i < (int)cur.len; i++)
			*p++ = cur.code[i];
		out = p;
	}
	void JccRel32To(int cc, u8_008EE0A0 *target);  // 0x008EE0A0
};

#pragma code_seg(".text$008EE0A0")
void cAsm_008EE0A0::JccRel32To(int cc, u8_008EE0A0 *target)
{
    Flush();
    cur.Reset();
    Put(0xf);
    Put((u8_008EE0A0)(cc + 0x80));
    Put(0);
    Put(0);
    Put(0);
    Put(0);
    cur.x3 = 1;
    cur.x0 = 3;
    // read and write masks through references, as in the integrated emitters of this class
    u32_008EE0A0 &rd = cur.x1;
    u32_008EE0A0 &wr = cur.x2;
    rd = 0;
    wr = 0;
    Flush();
    WriteOut_008EE0A0();
    u8_008EE0A0 *displacement = out - 4;
    if (displacement)
        *reinterpret_cast<int *>(displacement) = target - displacement - 4;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
