//@@block 007C1A00

struct Rf1303_007C1A00 { virtual void f0(); virtual void AddRef(); virtual void Release(); };
struct Vu1303_007C1A00 { void Update(Rf1303_007C1A00 *p); };
struct R1303_007C1A00 { char pad_0xad[0x8c]; Rf1303_007C1A00 *p8c; char pad_0x90[0x114 - 0x90]; Vu1303_007C1A00 *v114;
    void SetCameraControl(Rf1303_007C1A00 *p); };
#pragma code_seg(".text$007C1A00")
void R1303_007C1A00::SetCameraControl(Rf1303_007C1A00 *p)
{
    if (p8c != p) {
        if (p) p->AddRef();
        if (p8c) p8c->Release();
        p8c = p;
        if (p) v114->Update(p);
    }
}
#pragma code_seg()





