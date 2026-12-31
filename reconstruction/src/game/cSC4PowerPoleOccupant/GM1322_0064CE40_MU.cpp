#define F64_0064CE40(T, o) (*(T*)((char*)this + (o)))
struct S8_64_0064CE40 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void Init3(); virtual void vfn_0x10(); virtual bool IsInit(); };
struct S24_64_0064CE40 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void SetOcc(int a); };
struct G43_64_0064CE40 { char unknown_0x00[0xc]; int c; int d; };
extern G43_64_0064CE40* g_b43dd8_0064CE40;
extern char g_b46764_0064CE40;
bool StaticInit64_0064CE40();
struct Tag64_0064CE40 { Tag64_0064CE40() {} };
extern "C" void* __cdecl Clear64_0064CE40(void* first, void* last, void* result, const Tag64_0064CE40& tag, int* z);
struct Vec64_0064CE40 {
    void *b, *e, *c;
    void *erase(void *first, void *last) { e = Clear64_0064CE40(last, e, first, Tag64_0064CE40(), (int*)0); return first; }
    void clear() { erase(b, e); }
};
struct PP64_0064CE40 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void Show(int a);
    bool Init(int a, int b);
    bool LoadModel_0064CE40();
    void InitConnectionPoints_0064CE40();
};
#pragma code_seg(".text$0064CE40")
bool PP64_0064CE40::Init(int a, int b)
{
    if (!g_b46764_0064CE40) StaticInit64_0064CE40();
    S8_64_0064CE40* s8 = (S8_64_0064CE40*)((char*)this + 8);
    if (!s8->IsInit()) {
        s8->Init3();
        F64_0064CE40(int, 0xc0) = g_b43dd8_0064CE40->d;
        F64_0064CE40(int, 0xc4) = g_b43dd8_0064CE40->c;
        F64_0064CE40(int, 0xb8) = b;
        ((S24_64_0064CE40*)((char*)this + 0x24))->SetOcc(a);
        LoadModel_0064CE40();
        InitConnectionPoints_0064CE40();
        F64_0064CE40(Vec64_0064CE40, 0xe8).clear();
        F64_0064CE40(Vec64_0064CE40, 0xf4).clear();
        F64_0064CE40(Vec64_0064CE40, 0x100).clear();
        F64_0064CE40(char, 0x54) = 0;
        F64_0064CE40(char, 0x55) = 0;
        F64_0064CE40(float, 0x64) = 1.0f;
        if (F64_0064CE40(char, 0x112)) Show(1);
    }
    return true;
}
#pragma code_seg()










