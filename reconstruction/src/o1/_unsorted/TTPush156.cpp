// flags: o1
// Font rasteriser: TrueType-style hinting interpreter instruction handlers (names inferred, FreeType 1.x style).
#define M(T, p, off) (*(T *)((char *)(p) + (off)))
struct Zone {
	int *curX;            // +0
	int *curY;            // +4
	int *orgX;            // +8
	int *orgY;            // +0xc
	short *orusX;         // +0x10
	short *orusY;         // +0x14
	unsigned char *flags; // +0x18
	short nContours;      // +0x1c
	short pad1e;
	short *starts;        // +0x20
	short *ends;          // +0x24
	unsigned char *touch; // +0x28
};
struct Exec;
typedef void (*MoveFn)(Exec *, Zone *, int, int);
typedef int (*ProjFn)(Exec *, int, int);
typedef void (*ProcFn)(Exec *, int, int);
typedef void (*InsFn)(Exec *);
struct Vec { unsigned short x, y; };
struct Exec {
	unsigned char *IP;    // +0
	int opcode;           // +4
	Zone *zp0, *zp1, *zp2; // +8
	Vec proj_;            // +0x14
	Vec free_;            // +0x18
	Vec dual_;            // +0x1c
	int *args;            // +0x20
	Zone *zones;          // +0x24
	char *X;              // +0x28
	InsFn cb2c;           // +0x2c
	int rp0, rp1, rp2;    // +0x30
	short roundState;     // +0x3c
	short loop;           // +0x3e
	short fdotp;          // +0x40
	char unknown_0x42[2];
	MoveFn move;          // +0x44
	ProjFn project;       // +0x48
	ProjFn dualProject;   // +0x4c
	ProcFn fn50;          // +0x50
	int (*readCVT)(Exec *, int); // +0x54
};
#define projX proj_.x
#define projY proj_.y
#define freeX free_.x
#define freeY free_.y
#define dualX dual_.x
#define dualY dual_.y
extern "C" {
#pragma code_seg(".text$008AD313")
static void Push_Values(short n, Exec *exc, int isByte)
{
	int *a = exc->args;
	unsigned char *ip = exc->IP;
	n--;
	if (isByte) {
		for (; n >= 0; n--)
			*a++ = *ip++;
	} else {
		for (; n >= 0; n--) {
			short hi = *ip++;
			short lo = *ip;
			*a++ = (short)((hi << 8) + lo);
			ip++;
		}
	}
	exc->args = a;
	exc->IP = ip;
}
#pragma code_seg(".text$008AD364")
void Ins_PUSHB(Exec *exc)
{
	Push_Values((unsigned short)(exc->opcode - 0xaf), exc, 1);
}
#pragma code_seg(".text$008AD37E")
void Ins_NPUSHB(Exec *exc)
{
	unsigned short n = *exc->IP++;
	Push_Values(n, exc, 1);
}
#pragma code_seg(".text$008AD396")
void Ins_PUSHW(Exec *exc)
{
	Push_Values((unsigned short)(exc->opcode - 0xb7), exc, 0);
}
#pragma code_seg(".text$008AD3B0")
void Ins_NPUSHW(Exec *exc)
{
	unsigned short n = *exc->IP++;
	Push_Values(n, exc, 0);
}
#pragma code_seg()
}
