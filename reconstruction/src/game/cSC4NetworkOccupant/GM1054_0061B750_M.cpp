struct Mat { unsigned char flags; char p[0xf]; float alpha; };
struct VB {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void GetMat(Mat *m); virtual void SetMat(Mat *m); };
struct Notif {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void Notify(unsigned id, int n); };
struct cSC4NetworkOccupant { void SetTranslucency(bool on, unsigned char alpha); };
#define VBASE ((VB *)((char *)this + 0x3c + (*(int **)((char *)this + 0x3c))[1]))
#pragma code_seg(".text$0061B750")
void cSC4NetworkOccupant::SetTranslucency(bool on, unsigned char alpha)
{
    Mat m;
    VBASE->GetMat(&m);
    unsigned char a;
    if (on) {
        a = alpha;
        m.flags |= 2;
    } else {
        a = 0xff;
        m.flags &= ~2;
    }
    unsigned char *p = (unsigned char *)this + 0xab;
    int n = 4;
    do {
        *p = a;
        p += 0x18;
    } while (--n);
    m.alpha = (float)*((unsigned char *)this + 0xab) * 0.003921569f;
    VBASE->SetMat(&m);
    ((Notif *)((char *)this + 4))->Notify(0x99ef1145, 0);
}
#pragma code_seg()




