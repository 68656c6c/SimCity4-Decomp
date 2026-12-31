struct O743_00743840 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void add();
    virtual void s16(int*);
};
extern float K743;
struct C743_00743840 {
    char pad_u1[0x100]; O743_00743840* o;
    void F(const int* in);
};
#pragma code_seg(".text$00743840")
void C743_00743840::F(const int* in) {
    if (o) {
        int out[4];
        out[0] = (int)(in[0] * K743);
        out[1] = (int)(in[1] * K743);
        out[2] = (int)(in[2] * K743);
        out[3] = (int)(in[3] * K743);
        o->s16(out);
    }
}
#pragma code_seg()
