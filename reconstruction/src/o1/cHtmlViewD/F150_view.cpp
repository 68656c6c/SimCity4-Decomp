// flags: o1
// The in-game browser view object: its destructor and scalar deleting destructor
// (members known only by offset and destructor address; names inferred).
#include <vector>
#define FLD(T, off) (*(T *)((char *)this + (off)))
void RZSTLFree(void *p);   // 0x0090CF63
void operator delete(void *p);   // 0x005E5620 (global, resolved by the project)

struct cLIText
{
	char b[0x14];
	~cLIText();   // 0x00414250
};
struct Vec4
{
	void *s;
	void *e;
	void *c;
	void *x;
	~Vec4()
	{
		if (s)
			RZSTLFree(s);
	}
};
struct HashLike
{
	char b[0x1c];
	~HashLike();   // 0x009001E7
};
struct StrVec
{
	char b[0xc];
	~StrVec();   // 0x00900492
};
struct ListLike
{
	char b[0x10];
	~ListLike();   // 0x009001FF
};
struct LockLike
{
	char b[0xc];
	~LockLike();   // 0x00930B02
};
struct BaseLike
{
	char b[0x2c];
	~BaseLike();   // 0x00662B30
};

struct Vec3
{
	void *s;
	void *e;
	void *c;
	~Vec3()
	{
		if (s)
			RZSTLFree(s);
	}
};

class cHtmlViewD
{
public:
	void *vptr0;                // +0x00
	void *vptr1;                // +0x04
	BaseLike base8;             // +0x08
	LockLike lock34;            // +0x34
	cLIText s40;                // +0x40
	char pad_0xad54[4];
	cLIText s58;                // +0x58
	char pad_0xad6c[4];
	cLIText s70;                // +0x70
	cLIText s84;                // +0x84
	cLIText s98;                // +0x98
	Vec4 vac;                   // +0xac
	Vec3 vbc;                   // +0xbc
	Vec3 vc8;                   // +0xc8
	cLIText sd4;                // +0xd4
	char pad_0xade8[4];
	cLIText sec;                // +0xec
	cLIText s100;               // +0x100
	HashLike h114;              // +0x114
	cLIText s130;               // +0x130
	char pad_0x144[0x15c - 0x144];
	StrVec v15c;                // +0x15c
	Vec3 v168;                  // +0x168
	Vec3 v174;                  // +0x174
	cLIText s180;               // +0x180
	char pad_0xad194[4];
	ListLike l198;              // +0x198

	~cHtmlViewD();
	bool Release();        // 0x00900357
};
// (the scalar deleting destructor 0x009010E1 is placed by F151_gdt.cpp)

#pragma code_seg(".text$009005AD")
cHtmlViewD::~cHtmlViewD()
{
	vptr0 = (void *)0xacd938;
	vptr1 = (void *)0xacd928;
	if (*((char *)this + 0x18))
		Release();
}
#pragma code_seg()
