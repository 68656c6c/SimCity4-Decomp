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
int FixMul16(int a, int b);              // 8A1C52
int FixDiv16(int a, int b);              // 8A1D6C
#pragma code_seg(".text$008ACC81")
void Ins_IP(Exec *exc)
{
	int b = exc->rp1;
	Zone *z1 = exc->zp1;
	int r = exc->rp2;
	Zone *z0 = exc->zp0;
	Zone *z2 = exc->zp2;
	int curRange, scale = 0x10000, n, pt, org, t;
	curRange = exc->project(exc, z1->curX[r] - z0->curX[b], z1->curY[r] - z0->curY[b]);
	n = exc->dualProject(exc, z1->orgX[r] - z0->orgX[b], z1->orgY[r] - z0->orgY[b]);
	if (n)
		scale = FixDiv16(curRange, n);
	if (exc->loop >= 0) {
		n = (unsigned short)(exc->loop + 1);
		do {
			exc->args--;
			pt = *exc->args;
			Zone *zz = z2;
			t = exc->dualProject(exc, zz->orgX[pt] - z0->orgX[b], zz->orgY[pt] - z0->orgY[b]);
			org = FixMul16(t, scale);
			org -= exc->project(exc, zz->curX[pt] - z0->curX[b], zz->curY[pt] - z0->curY[b]);
			exc->move(exc, z2, pt, org);
		} while (--n);
	}
	exc->loop = 0;
}

#pragma code_seg()
}
