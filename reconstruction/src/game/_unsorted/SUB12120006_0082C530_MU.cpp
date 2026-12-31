struct Rc_82C_0082C530 { int l, t, r, b; };
struct Vw_82C_0082C530 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void Apply();
    virtual void SetXform_0082C530(int a, float x, float y, float sx, float sy);
    virtual void Begin_0082C530();
    virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88();
    virtual void SetClip_0082C530(Rc_82C_0082C530* r);
    void Map(int a, Rc_82C_0082C530* s, Rc_82C_0082C530* d);
};
#pragma code_seg(".text$0082C530")
void Vw_82C_0082C530::Map(int a, Rc_82C_0082C530* s, Rc_82C_0082C530* d)
{
    if (s->r > s->l && s->b > s->t && d->r > d->l && d->b > d->t) {
        SetXform_0082C530(a, (float)(d->l - s->l), (float)(d->t - s->t),
                 (float)(d->r - d->l) / (s->r - s->l), (float)(d->b - d->t) / (s->b - s->t));
        Begin_0082C530();
        SetClip_0082C530(d);
        Apply();
    }
}
#pragma code_seg()
