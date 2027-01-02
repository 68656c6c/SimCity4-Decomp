struct Item4B { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); char pad_0x4[0x1e4 - 4]; int f1e4; };
struct LN4B { LN4B* next; LN4B* prev; Item4B* item; };
struct Cell4B { char unknown_0x00[0x1c]; LN4B* list; };
extern "C" void __cdecl Free4B(void* p);
struct Mgr4B {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual Cell4B* GetCell(unsigned b);
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void vfn_0x54();
    virtual unsigned short* Count2(unsigned b, unsigned k);
    virtual unsigned short* Count3(unsigned b, int k, unsigned c);
    bool ExitNetwork(Item4B* a, unsigned b, unsigned c);
};
#pragma code_seg(".text$004B02A0")
bool Mgr4B::ExitNetwork(Item4B* a, unsigned b, unsigned c)
{
    bool r = false;
    Cell4B *x;
    if (a && b)
    {
        x = GetCell(b);
        if (x)
        {
            LN4B* n = x->list->next;
            while (n != x->list)
            {
                if (n->item == a)
                {
                    LN4B* next = n->next;
                    LN4B* prev = n->prev;
                    prev->next = next;
                    next->prev = prev;
                    Free4B(n);
                    n = next;
                    int a_2 = a->f1e4;
                    unsigned short* s = Count3(b, a_2, c);
                    if (*s > 0)
                    {
                        --*s;
                    }
                    s = Count2(b, (c >> 24) & 0xf);
                    if (*s > 0)
                    {
                        --*s;
                    }
                    a->Release();
                    r = true;
                }
                else
                {
                    n = n->next;
                }
            }
        }
    }
    return r;
}
#pragma code_seg()
