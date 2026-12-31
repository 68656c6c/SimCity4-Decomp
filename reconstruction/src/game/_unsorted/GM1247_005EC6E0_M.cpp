void RZSTLFree(void *block);
struct G6E0H { void* p; ~G6E0H() { if (p) RZSTLFree(p); } };
struct G6E0 {
    int pad04[4];
    G6E0H a;      // +0x14
    int pad18[5];
    G6E0H b;      // +0x2C
    virtual ~G6E0();
};
#pragma code_seg(".text$005EC6E0")
G6E0::~G6E0() {}
#pragma code_seg()



