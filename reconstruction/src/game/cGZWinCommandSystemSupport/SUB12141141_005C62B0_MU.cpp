#include "cRZString.h"
struct cIGZMessage_005C62B0 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
        virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
        virtual void vfn_0x1c();
    virtual void Set(int code, int data, int mods, int extra);   // +0x20
};
struct cKeyMessage_005C62B0 : cIGZMessage_005C62B0 { cKeyMessage_005C62B0(); };     // 0x989c10
struct cMouseMessage_005C62B0 : cIGZMessage_005C62B0 { cMouseMessage_005C62B0(); }; // 0x989b60
struct MsgRef_005C62B0 {
    cIGZMessage_005C62B0 *p;
    MsgRef_005C62B0(cIGZMessage_005C62B0 *o);   // 0x4f20c0
};
struct MsgPool_005C62B0 {
    char pad[0xc];
    void *head;
    void Grow_005C62B0();              // 0x5a61b0
    __forceinline void *Alloc() { if (!head) Grow_005C62B0(); void *p = head; head = *(void **)p; return p; }
};
struct cIGZMouse_005C62B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual int GetX(); virtual int GetY(); };
struct cIGZMsgTarget_005C62B0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void Post(cIGZMessage_005C62B0 *m); };
extern "C" char DAT_00a80810_005C62B0;
extern MsgPool_005C62B0 DAT_00b17acc_005C62B0;
extern MsgPool_005C62B0 DAT_00b17abc_005C62B0;
void *FUN_005c3f60_005C62B0(unsigned);
void *FUN_005c3f30_005C62B0(unsigned);
int FUN_009f0543_005C62B0(int);
unsigned FUN_00911358_005C62B0(const void *, unsigned, int, cRZString *);
struct Sup_005C62B0 {
    char pad[0x20];
    cIGZMouse_005C62B0 *mouse;         // +0x20
    cIGZMsgTarget_005C62B0 *target;    // +0x24
    void FUN_005c4480_005C62B0(int, int);
    void GenerateInputEvent(int kind, int sub, int a3, int a4, int a5);
};
#pragma code_seg(".text$005C62B0")
void Sup_005C62B0::GenerateInputEvent(int kind, int sub, int a3, int a4, int a5)
{
    int pt2[2];
    int pt5[2];
    switch (kind)
    {
    case 1:
        if (sub != 1)
        {
            if (sub > 1 && sub <= 3)
            {
                void *mem = FUN_005c3f60_005C62B0(0x1c);
                cIGZMessage_005C62B0 *m; { MsgRef_005C62B0 r(mem ? new (mem) cKeyMessage_005C62B0 : 0); m = r.p; }
                m->Set((sub == 2) + 5, a3, a5, 0);
                target->Post(m);
                m->Release();
                return;
            }
            return;
        }
        else
        {
            int c = a4;
            if (c == 0)
            {
                if (a5 & 1)
                    c = a3;
                else
                    c = FUN_009f0543_005C62B0(a3);
            }
            GenerateInputEvent(1, 3, a3, 0, a5);
            GenerateInputEvent(3, 1, c, 0, a5);
            GenerateInputEvent(1, 2, a3, 0, a5);
            return;
        }
    case 2:
    {
        int x = mouse->GetX();
        int y = mouse->GetY();
        if (sub != 1)
        {
            if (sub > 1 && sub <= 3)
            {
                void *mem = FUN_005c3f30_005C62B0(0x20);
                cIGZMessage_005C62B0 *m; { MsgRef_005C62B0 r(mem ? new (mem) cMouseMessage_005C62B0 : 0); m = r.p; }
                pt2[0] = x;
                pt2[1] = y;
                m->Set(7, (int)pt2, a5, 0);
                target->Post(m);
                m->Release();
                return;
            }
            return;
        }
        else
        {
            GenerateInputEvent(2, 3, a3, 0, a5);
            GenerateInputEvent(2, 2, a3, 0, a5);
            return;
        }
    }
    case 3:
    {
        cRZString str;
        FUN_00911358_005C62B0(&a3, 1, 0x10, &str);
        for (unsigned i = 0; i < str.size(); i++)
        {
            cIGZMessage_005C62B0 *k = new (DAT_00b17acc_005C62B0.Alloc()) cKeyMessage_005C62B0;
            if (k)
                k->AddRef();
            k->Set(4, str[i], a5, 0);
            target->Post(k);
            k->Release();
        }
        return;
    }
    case 4:
        FUN_005c4480_005C62B0(a3, a4);
        return;
    case 5:
    {
        int x = mouse->GetX();
        int y = mouse->GetY();
        cIGZMessage_005C62B0 *m = new (DAT_00b17abc_005C62B0.Alloc()) cMouseMessage_005C62B0;
        if (m)
            m->AddRef();
        pt5[0] = x;
        pt5[1] = y;
        m->Set(0xe, (int)pt5, a5, a3);
        target->Post(m);
        m->Release();
        return;
    }
    }
}
#pragma code_seg()
