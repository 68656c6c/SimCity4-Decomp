#include "cIGZBuffer.h"
#include "cIGZGDriver.h"
extern cIGZGDriver *DAT_00b4e1ec;
void ReleaseCurrentTexture(cIGZGDriver *driver, int texture);   // 0x00604690
struct G114O_007C26D0 {
	char unknown_0x00[0x50]; cIGZBuffer *obj; void *pic; int w; int h; char flag;
	bool M(void *p, int a, int b, char f);
};
#pragma code_seg(".text$007C26D0")
bool G114O_007C26D0::M(void *p, int a, int b, char f)
{
	flag = f;
	if (p != pic) {
		if (obj) {
			obj->Release();
			obj = 0;
		}
		if (pic) {
			if (DAT_00b4e1ec) ReleaseCurrentTexture(DAT_00b4e1ec, reinterpret_cast<int>(pic));
			pic = 0;
		}
		pic = p;
		w = a;
		h = b;
	}
	return true;
}
#pragma code_seg()
