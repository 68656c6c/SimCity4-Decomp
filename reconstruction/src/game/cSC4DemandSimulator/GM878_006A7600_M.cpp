#ifndef VP_
#define VP_(a,b) a##b
#endif
struct Dem878 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual float s12(); };
struct DMap878 { Dem878 **FUN_00497a00(const unsigned *key); };
struct Sim878 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void s12(unsigned id, int v); };
extern Sim878 *DAT_00b43dc0;
struct DS878 {
    char unknown_0x00[0x50];
    DMap878 map;
    void FUN_006a4e70();
    void DoDailySimulation();
};
#define DD878(K, ID) k = K; s->s12(ID, (int)(*m->FUN_00497a00(&k))->s12());
#pragma code_seg(".text$006A7600")
void DS878::DoDailySimulation()
{
    FUN_006a4e70();
    Sim878 *s = DAT_00b43dc0;
    DMap878 *m = &map;
    unsigned k;
    DD878(0x21010, 0x2a67a399)
    DD878(0x21020, 0xaa67a3a0)
    DD878(0x21030, 0x8a67a3a4)
    DD878(0x23110, 0x0a67a3a9)
    DD878(0x23120, 0xaa67a3ad)
    DD878(0x23130, 0xca67a3b2)
    DD878(0x23320, 0xaa67a3b7)
    DD878(0x23330, 0x2a67a3bc)
    DD878(0x24100, 0xea67a3bf)
    DD878(0x24200, 0x0a67a3c4)
    DD878(0x24300, 0xea67a3c8)
    DD878(0x24400, 0x8a67a3cc)
}
#pragma code_seg()



