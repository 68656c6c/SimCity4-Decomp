//@@block 00638600
typedef unsigned char undefined1;
typedef unsigned int undefined4;
undefined1  FUN_00638600_00638600(undefined4 *arg1);

struct T_00638600_00638600 {
    virtual void v0_00638600(); virtual void v1_00638600(); virtual void Release(); virtual void v3(); virtual void v4(); virtual void v5_00638600(); virtual void v6_00638600(); virtual void v7_00638600(); virtual void v8_00638600(); virtual void v9_00638600(); virtual void v10_00638600(); virtual void v11_00638600(); virtual void v12_00638600(); virtual void v13_00638600(); virtual void v14_00638600(); virtual void v15_00638600(); virtual void v16_00638600(); virtual void v17_00638600(); virtual void v18_00638600(); virtual void v19_00638600(); virtual void v20_00638600();
    virtual bool Check();
};
struct O_00638600_00638600 { virtual bool QI(unsigned iid, T_00638600_00638600 **out); };
#pragma code_seg(".text$00638600")
bool __cdecl FUN_00638600_00638600(O_00638600_00638600 *p)
{
    T_00638600_00638600 *t = 0;
    bool r;
    if (p && p->QI(0xa821ef94, &t) && t->Check())
        r = true;
    else
        r = false;
    if (t) t->Release();
    return r;
}
#pragma code_seg()









