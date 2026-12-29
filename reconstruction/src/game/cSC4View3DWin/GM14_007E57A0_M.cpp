struct G14Cam { int Get(); };
struct G14Z { char pad_u1[0xf0]; G14Cam* cam; char q[0x364-0xf4]; int lim; bool CanZoomOut(); };
#pragma code_seg(".text$007E57A0")
bool G14Z::CanZoomOut() { return cam->Get() > lim; }
#pragma code_seg()
