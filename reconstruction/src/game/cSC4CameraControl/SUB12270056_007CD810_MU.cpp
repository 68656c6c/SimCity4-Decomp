#include "cS3DVector3.h"
#include "cIGZMessageServer2.h"
#include "cRZMessage2Standard.h"
#include "SC4MessageIDs.h"

struct cMessageServerPtr_007CD810 { cIGZMessageServer2 *p; ~cMessageServerPtr_007CD810(); };   // dtor 0x004495C0
struct Sw_007CD810 {
    virtual void s0_007CD810(); virtual void s1(); virtual void s2(); virtual void s3_007CD810(); virtual void s4_007CD810();
    virtual void Get(unsigned a, unsigned b, void *out);
};
Sw_007CD810 *__cdecl F_008793EC_007CD810();
struct H { void Fn_007F83F0(void *t); };
extern H *DAT_00b43dd8_007CD810;
inline bool IsNaN_007CD810(float f)
{
    unsigned u = *(unsigned *)&f;
    return (u & 0x7f800000) == 0x7f800000 && (u & 0x7fffff) != 0;
}
struct C {
    char p0[0xc];
    void *p0c;
    char p2[0x44 - 0x10];
    cS3DVector3 viewTargetPosition;
    cS3DVector3 field_0x50;
    char p3[0x100 - 0x5c];
    int f100;
    char p4[0x110 - 0x104];
    int f110;
    char p5[0x14c - 0x114];
    int f14c, f150;
    void M_007CC290_007CD810();
    void M_007CCC60_007CD810();
    bool SetViewTargetPosition(const cS3DVector3 &position);
};
#pragma code_seg(".text$007CD810")
bool C::SetViewTargetPosition(const cS3DVector3 &position)
{
    if (IsNaN_007CD810(position.x))
    {
        return false;
    }
    if (IsNaN_007CD810(position.y))
    {
        return false;
    }
    if (IsNaN_007CD810(position.z))
    {
        return false;
    }
    if (position.x >= -100000.0f)
    {
        if (!(position.x <= 100000.0f))
        {
            return false;
        }
        if (position.y >= -100000.0f)
        {
            if (!(position.y <= 100000.0f))
            {
                return false;
            }
            if (position.z >= -100000.0f)
            {
                if (!(position.z <= 100000.0f))
                {
                    return false;
                }
                viewTargetPosition = position;
                field_0x50 = cS3DVector3(0, 0, 0);
                if (p0c)
                {
                    M_007CC290_007CD810();
                    if (DAT_00b43dd8_007CD810 != 0)
                    {
                        DAT_00b43dd8_007CD810->Fn_007F83F0(this);
                        if (f14c == f150)
                        {
                            M_007CCC60_007CD810();
                        }
                    }
                    cMessageServerPtr_007CD810 sp;
                    sp.p = 0;
                    Sw_007CD810 *sw = F_008793EC_007CD810();
                    if (sw)
                    {
                        sw->Get(0x04fa845b, 0x652294c7, &sp);
                    }
                    cRZMessage2Standard *m = new cRZMessage2Standard;
                    if (m)
                    {
                        m->AddRef();
                    }
                    m->SetType(kSC4MessageCameraUpdated);
                    m->SetVoid1(this);
                    sp.p->MessageSend(m);
                    m->SetType(kSC4MessageViewTChange2);
                    m->SetVoid1(&f100);
                    m->SetVoid2(&f110);
                    sp.p->MessageSend(m);
                    m->SetType(kSC4MessageViewTChange3);
                    sp.p->MessageSend(m);
                    m->Release();
                }
                return true;
            }
            else
            {
                return false;
            }
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}
#pragma code_seg()
