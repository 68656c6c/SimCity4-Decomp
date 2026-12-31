struct Q649_00649B30 {
    virtual void aa(); virtual void ab(); virtual void ac(); virtual void ad();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void c0(); virtual void c1(); virtual void c2();
    virtual void g(int*);
};
struct P649_00649B30 {
    virtual void aa(); virtual void ab(); virtual void ac(); virtual void ad();
    virtual Q649_00649B30* get();
};
extern char D649a[];
extern char D649b[];
struct S649_00649B30 {
    char pad_u1[0x24]; P649_00649B30 p; char pad_u2[0xbc]; char* e4;
    void F();
};
#pragma code_seg(".text$00649B30")
void S649_00649B30::F() {
    Q649_00649B30* q = p.get();
    int a[3];
    a[0] = 0; a[1] = 0; a[2] = 0;
    q->g(a);
    switch (((unsigned)a[2] >> 8) & 0xf) {
    case 1: case 2:
        e4 = D649a;
        break;
    case 3: case 4:
        e4 = D649b;
        break;
    }
}
#pragma code_seg()
