#include "cIGZGDriver.h"
struct G87_Cam_007C1980 { virtual void v0(); virtual void AddRef_007C1980(); virtual void Release_007C1980(); void SetF_007FF070(float f); int Cnt_007FF120(); };
extern cIGZGDriver *DAT_00b4e1ec;
struct G87_R_007C1980 {
	char unknown_0x00[0x88]; G87_Cam_007C1980 *cam; int pad2; int last;
	void SetCamera(G87_Cam_007C1980 *c);
};
#pragma code_seg(".text$007C1980")
void G87_R_007C1980::SetCamera(G87_Cam_007C1980 *c)
{
	sGDMode mode;
	if (cam != c) {
		if (c) c->AddRef_007C1980();
		if (cam) cam->Release_007C1980();
		cam = c;
		if (c) {
			DAT_00b4e1ec->GetVideoModeInfo(mode);
			cam->SetF_007FF070(65536.0f);
			last = cam->Cnt_007FF120() - 1;
		}
	}
}
#pragma code_seg()
