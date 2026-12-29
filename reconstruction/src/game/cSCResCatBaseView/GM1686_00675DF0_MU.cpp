//@@block 00675DF0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
char* FUN_0090cf54_00675DF0(int);
void FUN_0090cf63_00675DF0(void*);
extern char PTR_FUN_00a80810_00675DF0;
struct BStr_00675DF0 {
    void* vt; char* b; char* e; char* c; int f;
    __forceinline void Init() {
        b = 0; e = 0; c = 0;
        char* p = FUN_0090cf54_00675DF0(8);
        b = p; e = p; c = p + 8; *p = 0;
        vt = &PTR_FUN_00a80810_00675DF0; f = 0;
    }
    __forceinline void Fini() {
        vt = &PTR_FUN_00a80810_00675DF0;
        if (b) FUN_0090cf63_00675DF0(b);
    }
};
struct BSrc_00675DF0 { V4 V4 V4 virtual int Info(); };
struct BBuf_00675DF0 {
    int f0; BSrc_00675DF0* src; char pad_0xad[0x28];
    void FUN_00602b70(int, int, int, int, int);
    void FUN_00602be0();
};
struct BWin_00675DF0 {
    V16 V16 V16 V4 V1 virtual void Size(int, int);
    V1 V1 virtual void Move(int, int);
};
struct BBtn_00675DF0 {
    V1 V1 virtual void Release(); virtual BWin_00675DF0* Win();
    V1 virtual void Flag(int, int);
    V16 V4 V4 V4 V1 virtual void SetId(int);
};
struct BWm_00675DF0 { V4 V4 V1 V1 virtual BBtn_00675DF0* Create(int, int, BStr_00675DF0*, BSrc_00675DF0*, int, int); };
BWm_00675DF0* FUN_00913c72_00675DF0();
struct BView_00675DF0 {
    V4 V4 V4 V1 V1 virtual void Add(BWin_00675DF0*);
    BWin_00675DF0* createButton(int, int, int, int, int, int);
};
#pragma code_seg(".text$00675DF0")
BWin_00675DF0* BView_00675DF0::createButton(int x, int y, int a3, int a4, int a5, int a6)
{
    BBuf_00675DF0 buf;
    BStr_00675DF0 str;
    BBtn_00675DF0* btn;
    buf.FUN_00602b70(0, a4, a3, 1, 0);
    str.Init();
    BSrc_00675DF0* src = buf.src;
#define wm FUN_00913c72_00675DF0()
    if (src)
    {
        btn = wm->Create(2, a5, &str, src, src->Info(), 0);
    }
    else
    {
        btn = wm->Create(2, a5, &str, 0, 0, 0);
        btn->Win()->Size(0x1a, 0x10);
    }
    btn->Flag(0x100, 1);
    btn->Flag(0x200, 0);
    btn->Flag(0x400, 0);
    btn->SetId(a6);
    Add(btn->Win());
    btn->Win()->Move(x, y);
    btn->Release();
    BWin_00675DF0* r = btn->Win();
    str.Fini();
    buf.FUN_00602be0();
    return r;
}
#pragma code_seg()




