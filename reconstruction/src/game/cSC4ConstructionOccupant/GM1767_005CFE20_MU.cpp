#include "cS3DVector3.h"
#include "LinearRandomIterator.h"
struct G998_Rng_005CFE20 { double Range(double, double); };
extern G998_Rng_005CFE20 g998_b22fb0_005CFE20;
struct G998_KidC_005CFE20 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void SetPos(cS3DVector3*); };
struct G998_Kid_005CFE20 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void Notify(int); char unknown_0x04[8]; G998_KidC_005CFE20 m_c; };
struct G998_CO_005CFE20 {
    char pad_u1[0xc0]; float mc0, mc4, mc8, mcc, md0, md4; char pad_0xd8[0x130 - 0xd8]; G998_Kid_005CFE20** m130; G998_Kid_005CFE20** m134;
    void Scatter();
};
#pragma code_seg(".text$005CFE20")
void G998_CO_005CFE20::Scatter()
{
    int n;
    {
        int side;
        {
            n = m134 - m130;
            if (0 != n)
            {
                int i = 0;
                LinearRandomIterator it;
                it.SetUseStep(false);
                it.SetCount(4);
                it.Reset(true);
                for (; i < n; i++)
                {
                    {
                        if (!it.GetNext(side))
                        {
                            it.Reset(true);
                            it.GetNext(side);
                        }
                    }
                    {
                        cS3DVector3 p;
                        switch (side)
                        {
                            case 0:
                            {
                                p.x = (float)g998_b22fb0_005CFE20.Range(mc0, mcc);
                                p.z = mc8;
                            }
                            break;
                            case 1:
                            {
                                p.z = (float)g998_b22fb0_005CFE20.Range(mc8, md4);
                                p.x = mcc;
                            }
                            break;
                            case 2:
                            {
                                p.x = (float)g998_b22fb0_005CFE20.Range(mc0, mcc);
                                p.z = md4;
                            }
                            break;
                            case 3:
                            {
                                p.z = (float)g998_b22fb0_005CFE20.Range(mc8, md4);
                                p.x = mc0;
                            }
                            break;
                        }
                        p.y = (float)g998_b22fb0_005CFE20.Range(mc4, md0);
                        m130[i]->m_c.SetPos(&p);
                    }
                    m130[i]->Notify(1);
                }
            }
        }
    }
}
#pragma code_seg()


