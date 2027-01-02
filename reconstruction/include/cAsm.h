#ifndef SC4_CASM_H
#define SC4_CASM_H
// cAsm: the assembler of the software rasterizer's runtime code generator (0x008EC000-0x008F0000). The layout is read from the
// emitter functions; all names here are ours.
#include <deque>

typedef unsigned char u8;
typedef unsigned int u32;

struct sCell { u8 v; sCell &operator=(const sCell &o) { v = o.v; return *this; } sCell &operator=(u8 b) { v = b; return *this; } };
struct sEnc
{
	u32 mask;
	u8 n;
	u8 modrm;
	u8 bytes[10];
};
struct sInst
{
	u32 len;
	u32 id;
	sCell code[16];
	u32 x0, x1, x2, x3;
	void Append(u8 b) { code[len] = b; len++; }
	void Reset() { len = 0; id++; }
};

class cAsm
{
public:
	u32 pad0;
	u8 *out;
	sInst cur;
	std::deque<sInst> q;

	void Put(u8 b) { sInst *c = &cur; c->code[c->len] = b; c->len++; }
	void WriteOut() { u8 *p = out; for (int i = 0; i < (int)cur.len; i++) *p++ = cur.code[i].v; out = p; }
	void Put32(u32 v) { sInst *c = &cur; u8 *p = (u8*)&v; c->code[c->len] = p[0]; c->code[c->len + 1] = p[1]; c->code[c->len + 2] = p[2]; c->code[c->len + 3] = p[3]; c->len += 4; }

	void Flush();   // 0x008ECCA0
	void EmitOp(u8 op, u8 reg, const sEnc *e);   // 0x008EC190
	void IncR(int a);   // 0x008EDCB0
	void Lea(int r, const sEnc *e);   // 0x008EDDB0
	void ImulRM(int r, const sEnc *e);   // 0x008EDE40
	void DecR(int a);   // 0x008EDD30
	void MmxPshufw(int a, int b, u8 imm);   // 0x008EFD70
	void Prefetch(const sEnc *e, u8 hint);   // 0x008EFE30
	void MmxMaskmovq(int a, int b);   // 0x008EFEC0
	void Op23RM(int r, const sEnc *e);   // 0x008ED330
	void Op81RI(int a, u32 imm);   // 0x008ED3C0
	void Op15();   // 0x008ED730
	void Op81RI_8ED670(int a, u32 imm);   // 0x008ED670
	sEnc *MakeEnc(u32 reg, u32 scale, u32 disp);   // 0x008EC150
	void Fn8ECF80(int size, const sEnc *e);   // 0x008ECF80
	void Mmx0FDB_8EE700(int a, int b);   // 0x008EE700
	void Mmx0FDF_8EE850(int a, int b);   // 0x008EE850
	void Mmx0FFD_8EE9D0(int a, int b);   // 0x008EE9D0
	void Mmx0FED_8EEA80(int a, int b);   // 0x008EEA80
	void Mmx0FFE_8EEBD0(int a, int b);   // 0x008EEBD0
	void Mmx0FF9_8EED20(int a, int b);   // 0x008EED20
	void Mmx0FFA_8EEF10(int a, int b);   // 0x008EEF10
	void Mmx0FD5_8EF490(int a, int b);   // 0x008EF490
	void Mmx0FE5_8EF540(int a, int b);   // 0x008EF540
	void Mmx0FF5_8EF690(int a, int b);   // 0x008EF690
	void Mmx0F6B_8EF740(int a, int b);   // 0x008EF740
	void Mmx0F67_8EF7F0(int a, int b);   // 0x008EF7F0
	void Mmx0F60_8EF8A0(int a, int b);   // 0x008EF8A0
	void Mmx0F61_8EF950(int a, int b);   // 0x008EF950
	void Mmx0F62_8EFA00(int a, int b);   // 0x008EFA00
	void Mmx0F68_8EFAB0(int a, int b);   // 0x008EFAB0
	void Mmx0F69_8EFB60(int a, int b);   // 0x008EFB60
	void Mmx0F74_8EFC10(int a, int b);   // 0x008EFC10
	void Mmx0FDB_Mem_8EE7B0(int r, const sEnc *e);   // 0x008EE7B0
	void Mmx0FED_Mem_8EEB30(int r, const sEnc *e);   // 0x008EEB30
	void Mmx0FFE_Mem_8EEC80(int r, const sEnc *e);   // 0x008EEC80
	void Mmx0FE9_Mem_8EEDD0(int r, const sEnc *e);   // 0x008EEDD0
	void Mmx0FD9_Mem_8EEE70(int r, const sEnc *e);   // 0x008EEE70
	void Mmx0FE5_Mem_8EF5F0(int r, const sEnc *e);   // 0x008EF5F0
	void MmxShift0F71_8EEFC0(int a, u8 imm);   // 0x008EEFC0
	void MmxShift0F72_8EF070(int a, u8 imm);   // 0x008EF070
	void MmxShift0F71_8EF120(int a, u8 imm);   // 0x008EF120
	void MmxShift0F72_8EF1D0(int a, u8 imm);   // 0x008EF1D0
	void MmxShift0F73_8EF280(int a, u8 imm);   // 0x008EF280
	void MmxShift0F71_8EF330(int a, u8 imm);   // 0x008EF330
	void MmxShift0F72_8EF3E0(int a, u8 imm);   // 0x008EF3E0
	void Load32(int r, const sEnc *e);   // 0x008ECF80
	void LoadZx8(int r, const sEnc *e);   // 0x008ED010
	void Store16(const sEnc *e, int r);   // 0x008ED150
	void Store32(const sEnc *e, int r);   // 0x008ED1F0
	void Op23RR(int a, int b);   // 0x008ED280
	void Op33RR_8ED480(int a, int b);   // 0x008ED480
	void Op3RR_8ED530(int a, int b);   // 0x008ED530
	void Op2bRR_8ED990(int a, int b);   // 0x008ED990
	void Cmp16RR(int a, int b);   // 0x008ED7B0
	void Cmp16RM(int r, const sEnc *e);   // 0x008ED860
	void Cmp32RM(int r, const sEnc *e);   // 0x008ED900
	void OpC1RI(int a, u8 imm);   // 0x008EDAD0
	void OpC1RI_8EDB70(int a, u8 imm);   // 0x008EDB70
	void OpC1RI_8EDC10(int a, u8 imm);   // 0x008EDC10
	void MovdFromMm(int r, int mm);   // 0x008EE270
	void MovdToMm(int mm, int r);   // 0x008EE320
	void MovdToMmMem(int r, const sEnc *e);   // 0x008EE3D0
	void Mmx0F6F_RR(int mm, int r);   // 0x008EE510
	void Mmx0F76_RR(int mm, int r);   // 0x008EFCC0
	void Mmx0F6F_RM(int r, const sEnc *e);   // 0x008EE5C0
	void LoadZx16(int r, const sEnc *e);   // 0x008ED0B0
	void Mmx0F7E_Store(const sEnc *e, int r);   // 0x008EE470
	void Mmx0F7F_Store(const sEnc *e, int r);   // 0x008EE660
	void OpRM_3_8ED5E0(int r, const sEnc *e);   // 0x008ED5E0
	void OpRM_2b_8EDA40(int r, const sEnc *e);   // 0x008EDA40
	void MovRR(int a, int b);   // 0x008ECE20
	void MovRI(int a, u32 imm);   // 0x008ECEC0
	void Ret();   // 0x008EE200
	void Sfence();   // 0x008EFF70
	void JmpRel32(u8 **patch);   // 0x008EDEE0
	void JccRel32(u8 **patch, int cc);   // 0x008EDF70
	void JccRel8(u8 **patch, int cc);   // 0x008EE020
	void Align16();   // 0x008ECD50
	void JccRel32To(int cc, u8 *target);   // 0x008EE0A0
	void JccRel8To(int cc, u8 *target);   // 0x008EE160
};

#endif
