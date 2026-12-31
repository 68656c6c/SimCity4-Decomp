#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct I426Pos {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void SetPos(void *p); };
struct I426Snd { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual I426Pos *Pos(); };
struct I426Snd2 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual int Id(int); };
struct I426Mgr {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual char Create(unsigned *key, I426Snd **out); };
struct I426Pl {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void Play(int id); };
struct I426Aud { V16 V16 V1 V1 virtual I426Pl *Player(); };
struct I426Ctl { V16 V16 V16 V4 V4 virtual char Enabled(); };
extern I426Mgr *DAT_00b43d10;
extern I426Aud *DAT_00b43cec;
struct C426 {
    void RemoveHomeSound();
    void PlayHomeSound(unsigned id);
};
#pragma code_seg(".text$00426DF0")
void C426::PlayHomeSound(unsigned id)
{
    if (((I426Ctl *)((char *)this + 0xb8))->Enabled())
    {
        RemoveHomeSound();
        I426Mgr *m = DAT_00b43d10;
        I426Snd **ps = (I426Snd **)((char *)this + 0x1ec);
        unsigned key[3];
        key[2] = id;
        I426Snd *s = *ps;
        key[0] = 0x6534284a;
        key[1] = 0xc977c536;
        if (s)
        {
            *ps = 0;
            s->Release();
        }
        if (m->Create(key, ps))
        {
            (*ps)->Pos()->SetPos((char *)this + 0xd0);
            I426Snd2 *s2 = (I426Snd2 *)*ps;
            I426Pl *pl = DAT_00b43cec->Player();
            pl->Play(s2->Id(0));
        }
    }
}
#pragma code_seg()




