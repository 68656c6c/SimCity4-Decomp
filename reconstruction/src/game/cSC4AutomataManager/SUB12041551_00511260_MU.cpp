#include "cS3DVector3.h"
extern float DAT_00b21ba4_00511260;
struct Aut_00511260 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void Pos(cS3DVector3*); };
struct Tab_00511260;
struct NodeA_00511260 { NodeA_00511260* next; Aut_00511260* val; };
struct ItA_00511260 {
    NodeA_00511260* n; Tab_00511260* t;
    NodeA_00511260* FUN_0053dcf0();
    __forceinline void inc() { NodeA_00511260* x = n->next; n = x ? x : FUN_0053dcf0(); }
};
void RZSTLFree(void *block);
struct Tab_00511260 {
    int h; void* b; void* e; void* c; int n;
    void FUN_00829bc0_00511260(int);
    void FUN_004b0390(ItA_00511260*);
    void FUN_008eba60_00511260();
    __forceinline Tab_00511260() { b = 0; e = 0; c = 0; n = 0; FUN_00829bc0_00511260(100); }
    __forceinline ~Tab_00511260() { FUN_008eba60_00511260(); if (b) RZSTLFree(b); }
};
float FUN_005d6f90_00511260(cS3DVector3*, cS3DVector3*);
struct AM_00511260 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual char Chase_00511260(Aut_00511260*, Aut_00511260*);
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void vfn_0x7c();
    virtual char GetAll_00511260(unsigned, Tab_00511260*);
    virtual void FreeAll_00511260(Tab_00511260*);
    char F(unsigned type, float rad, Aut_00511260* tg, char multi);
};
#pragma code_seg(".text$00511260")
char AM_00511260::F(unsigned type, float rad, Aut_00511260* tg, char multi)
{
    char res = 0;
    if (tg)
    {
        cS3DVector3 a(DAT_00b21ba4_00511260);
        cS3DVector3 b(DAT_00b21ba4_00511260);
        tg->Pos(&b);
        Tab_00511260 tab;
        if (GetAll_00511260(type, &tab))
        {
            ItA_00511260 it;
            if (multi)
            {
                float r2 = rad * rad;
                {
                    ItA_00511260 t;
                    tab.FUN_004b0390(&t);
                    it = t;
                }
                NodeA_00511260* n = it.n;
                while (n)
                {
                    Aut_00511260* x = it.n->val;
                    x->Pos(&a);
                    if (FUN_005d6f90_00511260(&a, &b) < r2)
                    {
                        Chase_00511260(x, tg);
                        res = 1;
                    }
                    n = n->next;
                    if (!n)
                        n = it.FUN_0053dcf0();
                    it.n = n;
                }
            }
            else
            {
                float best = rad * rad;
                Aut_00511260* bestA = 0;
                {
                    ItA_00511260 t;
                    tab.FUN_004b0390(&t);
                    it = t;
                }
                NodeA_00511260* n = it.n;
                if (n)
                {
                    do
                    {
                        Aut_00511260* x = n->val;
                        x->Pos(&a);
                        float d = FUN_005d6f90_00511260(&a, &b);
                        if (d < best)
                        {
                            best = d;
                            bestA = x;
                        }
                        n = n->next;
                        if (!n)
                            n = it.FUN_0053dcf0();
                        it.n = n;
                    } while (n);
                    if (bestA)
                        res = Chase_00511260(bestA, tg);
                }
            }
            FreeAll_00511260(&tab);
        }
    }
    return res;
}
#pragma code_seg()
