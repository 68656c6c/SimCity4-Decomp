// flags: o1
// f191 near miss: 0x0092B468 (cl keeps cnt in a register, original does cmp/dec on memory)
// f191: small framework members: stream-buffer helpers, auto-ref pair copy, locale copy.
#include <deque>

namespace _STL {
}

struct sBuf191
{
	char *ptr;
	int cnt;
};
struct sStream191
{
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual int Underflow();
	sBuf191 *buf;
	int Peek();
};

#pragma code_seg(".text$0092B468")
int sStream191::Peek()
{
	sBuf191 *b = buf;
	if (*(volatile int *)&b->cnt > 0) {
		char *p = b->ptr;
		b->cnt = b->cnt - 1;
		b->ptr = p + 1;
		return (unsigned char)*p;
	}
	return Underflow();
}
#pragma code_seg()
