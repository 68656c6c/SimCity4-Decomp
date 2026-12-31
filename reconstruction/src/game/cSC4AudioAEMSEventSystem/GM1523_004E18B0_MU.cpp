#include <vector>
typedef unsigned int uint;
typedef unsigned long long ulonglong_004E18B0;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...); typedef double float10_004E18B0;
unsigned int __fastcall FUN_004e1790(int arg1, int _edx, int arg2);
int FUN_004e1320(...);
extern unsigned char DAT_00b43dc4_004E18B0;
extern unsigned char DAT_00b43ddc_004E18B0;
extern unsigned char PTR_FUN_00a93200_004E18B0;
extern unsigned char PTR_FUN_00a93218_004E18B0;
extern unsigned char PTR_FUN_00a9324c_004E18B0;
extern unsigned char PTR_FUN_00a9325c_004E18B0;
extern unsigned char PTR_FUN_00a93284_004E18B0;
extern unsigned char PTR_FUN_00a932ec_004E18B0;
extern unsigned char PTR_FUN_00b107d8_004E18B0;
extern unsigned char PTR_FUN_00b107dc_004E18B0;
extern unsigned char PTR_FUN_00b107e0_004E18B0;
extern unsigned char PTR_FUN_00b107f4_004E18B0;
extern unsigned char PTR_PTR_00a81174_004E18B0;
extern unsigned char PTR_PTR_00a931c4_004E18B0;
extern unsigned char PTR_PTR_00a931d4_004E18B0;

bool FUN_005fd480_h_004E18B0(void *, unsigned int, unsigned int *);
struct A4e1_004E18B0 { virtual void a0_004E18B0(); };
struct B4e1_004E18B0
{
    virtual int vfn_0x00();
    virtual int vfn_0x04();
    virtual int vfn_0x08();
    virtual bool LoadSoundBank(void *, unsigned int);
    virtual bool UnloadSoundBank(void *, unsigned int);
};

class cSC4AudioAEMSEventSystem_004E18B0 : public A4e1_004E18B0, public B4e1_004E18B0
{
public:
    virtual bool UnloadSoundBank(void *p, unsigned int k);
    void FUN_004e1320();
    bool FUN_004e1790(unsigned int id);

    char unknown_0x08[0x20];
    std::vector<unsigned long> v;
};

#pragma code_seg(".text$004E18B0")
bool cSC4AudioAEMSEventSystem_004E18B0::UnloadSoundBank(void *p, unsigned int k)
{
    unsigned int id = 0xebf44df7;
    FUN_005fd480_h_004E18B0(p, k, &id);
    cSC4AudioAEMSEventSystem_004E18B0 *self = this;
    self->FUN_004e1320();
    for (unsigned int i = 0; i < self->v.size(); i++)
        self->v[i] = 0;
    return self->FUN_004e1790(id);
}
#pragma code_seg()



