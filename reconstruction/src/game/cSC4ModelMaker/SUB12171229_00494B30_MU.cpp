#include <vector>
struct Occ_00494B30 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual int s7();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual char s32(int); };
struct Cmd_00494B30 {
    Occ_00494B30* p; char a, b, c;
    Cmd_00494B30() : p(0) {}
    Cmd_00494B30(const Cmd_00494B30& o) : p(o.p) { if (p) p->AddRef(); a = o.a; b = o.b; c = o.c; }
    ~Cmd_00494B30() { if (p) p->Release(); }
    Cmd_00494B30& operator=(const Cmd_00494B30& o) { if (o.p) o.p->AddRef(); if (p) p->Release(); p = o.p; a = o.a; b = o.b; c = o.c; return *this; }
    void Clear() { a = 0; if (p) { Occ_00494B30* t = p; p = 0; t->Release(); } }
};
struct cSC4ModelMaker_00494B30 {
    char pad_0x0[0xe4]; std::vector<Cmd_00494B30> defer;
    void DoCreated_00494B30(Occ_00494B30*, char, int);
    void DoDestroyed_00494B30(Occ_00494B30*, char, int);
    void DoShown_00494B30(Occ_00494B30*, char, int);
    void DoChanged_00494B30(Occ_00494B30*, char, int);
    void DoMoved_00494B30(Occ_00494B30*, char, int);
    void DoHilighted_00494B30(Occ_00494B30*, int, int);
    void DoInserted_00494B30(Occ_00494B30*, char, int);
    void DoRemoved_00494B30(Occ_00494B30*, char, int);
    void EnableDeferredOccupantOperations();
};
#pragma code_seg(".text$00494B30")
void cSC4ModelMaker_00494B30::EnableDeferredOccupantOperations()
{
    if (!defer.empty())
    {
        for (int i = defer.size() - 1; i >= 0; --i)
        {
            Cmd_00494B30& ci = defer[i];
            if (ci.a == 2)
            {
                for (int j = i - 1; j >= 0; --j)
                {
                    Cmd_00494B30& cj = defer[j];
                    if (cj.p == ci.p)
                    {
                        int op = cj.a;
                        cj.Clear();
                        if (op == 1)
                        {
                            ci.Clear();
                            break;
                        }
                    }
                }
            }
        }
        for (int k = defer.size() - 1; k >= 0; --k)
        {
            Cmd_00494B30* bb = &defer[0];
            if (bb[k].a == 4)
            {
                int j = k - 1;
                if (j >= 0)
                {
                Occ_00494B30* o = bb[k].p;
                Cmd_00494B30* pj = &bb[k - 1];
                for (; j >= 0; --j, --pj)
                {
                    if (pj->p == o && pj->a == 7)
                    {
                        bb[k].a = 0;
                        if (o) { bb[k].p = 0; o->Release(); }
                        break;
                    }
                }
                }
            }
        }
        for (std::vector<Cmd_00494B30>::iterator it = defer.begin(); it != defer.end(); ++it)
        {
            if (it->a)
            {
                char r = it->p->s32(4);
                unsigned v = it->p->s7();
                switch (it->a)
                {
                    case 1: DoCreated_00494B30(it->p, r, v); break;
                    case 2: DoDestroyed_00494B30(it->p, r, v); break;
                    case 3: DoShown_00494B30(it->p, r, v); break;
                    case 4: DoChanged_00494B30(it->p, r, v); break;
                    case 5: DoMoved_00494B30(it->p, r, v); break;
                    case 6: DoHilighted_00494B30(it->p, it->b, it->c); break;
                    case 7: DoInserted_00494B30(it->p, r, v); break;
                    case 8: DoRemoved_00494B30(it->p, r, v); break;
                }
            }
        }
        defer.clear();
    }
}
#pragma code_seg()
