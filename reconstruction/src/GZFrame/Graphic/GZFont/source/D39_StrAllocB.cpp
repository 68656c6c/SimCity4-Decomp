// flags: o2
// d23 drafts: font/T2K glue (0x88F130, 0x894060, 0x8940A7, 0x897F04, 0x89883F, 0x89893F, 0x899BCA,
// 0x89DC9A, 0x89EFD1). Names inferred; offsets via F() where the class is not modelled.
// 0x893021 is the catch-continuation fragment of 0x892EA0 (d17CpuRec) and is not drafted separately.
#include <setjmp.h>
#define F(T, p, o) (*(T *)((char *)(p) + (o)))

// ---------------------------------------------------------------- 0x894060 / 0x8940A7
// STLport-style string storage helper: [0] allocator slot, [1] data pointer
void __stdcall F407E50(unsigned n);                         // length check (throws)
char *__cdecl F893DB8(int a, unsigned n, int *tag);        // allocate n bytes

struct d23Str
{
	int a0;
	char *p1;
	int p2;
	void Alloc(unsigned n, int d1, int d2);      // 0x894060 (ret 0xc: n plus two dummy args)
	d23Str(int d1, int d2, int d3);              // 0x8940A7 (ret 8 in the binary: two stack args)
};

#pragma code_seg(".text$00894060")
void d23Str::Alloc(unsigned n, int d1, int d2)
{
	F407E50(n + 1);
	int a = a0;
	char *p = F893DB8(a, n, &d1);
	p1 = p;
	*p = 0;
}


// 0x897F04: vector<T> (sizeof(T) == 0x24) _M_insert_overflow(pos, x, __true_type, n, at_end)
// 0x89893F: the font object has a std::string at +0x0C and one at +0x20
// Shaper object (0x896425, 0x899665, 0x899A15): six (begin, end, cap) vectors at +0x90
#pragma code_seg()
