// flags: o1
// Text run sub-object of an HTML text item (inferred names): Layout and AtEnd.
#include "cRZRect.h"
#include "cHTMLDrawContext.h"

struct sStrA
{
	const char *start, *finish;
	int size() const { return finish - start; }
	char operator[](int n) const { return start[n]; }
};
struct cRunB
{
	char pre[8];
	sStrA str;        // +8
	int width;        // +0x10
	int height;       // +0x14
	int align;        // +0x18
	char unknown_0x1c[4];
	char flag;        // +0x20
	char unknown_0x21[7];
	int pos;          // +0x28
	cRZRect &Area() { return *(cRZRect *)((char *)this - 0x10); }
	char &Done() { return *((char *)this - 0x13); }
	bool Layout(cHTMLDrawContext *ctx);   // 0x0090962B
	bool AtEnd();                 // 0x00909A11
};
#pragma code_seg(".text$00909A11")
bool cRunB::AtEnd()
{
	int size = str.size();
	if (!flag) {
		if (pos < size) {
			do {
				if (str[pos] != ' ')
					break;
				++pos;
			} while (pos < size);
			if (pos < size)
				return false;
		}
		Done() = 1;
		return true;
	}
	return false;
}
#pragma code_seg()
