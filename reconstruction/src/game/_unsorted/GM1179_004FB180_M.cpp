//@@block 004FB180
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct G9a { V16 V4 V1 V1 virtual float H(); };
struct G9b { V64 V16 V4 V4 V1 virtual float X(); virtual float Z(); };
extern G9a* DAT_00b43cf4;
extern G9b* DAT_00b43cec;
#pragma code_seg(".text$004FB180")
void __stdcall FUN_004fb180(float* p)
{
	float my = DAT_00b43cf4->H() + 1000.0f;
	G9b* g = DAT_00b43cec;
	float mx = g->X() + 1000.0f;
	float mz = g->Z() + 1000.0f;
	float f = p[0];
	if (f < -1000.0f) f = -1000.0f;
	else if (f > mx) f = mx;
	p[0] = f;
	f = p[1];
	if (f < 0.0f) f = 0.0f;
	else if (f > my) f = my;
	p[1] = f;
	f = p[2];
	if (f < -1000.0f) f = -1000.0f;
	else if (f > mz) f = mz;
	p[2] = f;
}
#pragma code_seg()







