// 007388C0: free a decal id (pool free-list push, inline Pool_007388C0<T>::Free)
struct E24_007388C0 { int link; int ids[8]; };
struct E30_007388C0 { char p[0x2c]; unsigned id; };
struct Eb4_007388C0 { int link; char p[8]; char sub[0xb4 - 0xc]; };
struct SubArr_007388C0 { E30_007388C0 *arr; void Drop(unsigned k); };   // 0x736210
template <class T> struct Pool_007388C0 {
    T *arr; int x, y; unsigned head, tail;
    __forceinline void Free(unsigned id)
    {
        if (arr[id].link == -1)
        {
            arr[id].link = 0;
            if (tail != 0xffffffff)
                arr[tail].link = id;
            else
                head = id;
            tail = id;
        }
    }
};
struct TS_007388C0_007388C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void Hide_007388C0(int id);   // 0x3c
    char pad_0x4[0x15 - 4]; bool b15; char pad_0x16[0x98 - 0x16];
    Pool_007388C0<Eb4_007388C0> a98;
    SubArr_007388C0 sub; char pad_0xb0[0xc0 - 0xb0];
    Pool_007388C0<E24_007388C0> c0;
    void SDSRemove_007388C0(unsigned id, void *p);   // 0x7382e0
    void Redisplay_007388C0(unsigned id);   // 0x737d40
    void RemoveOverlay(unsigned id);
};
#pragma code_seg(".text$007388C0")
void TS_007388C0_007388C0::RemoveOverlay(unsigned id)
{
    if (id == 0xffffffff)
        return;
    if (id & 0x80000000)
    {
        unsigned k = id & 0x7fffffff;
        id = sub.arr[k].id;
        sub.Drop(k);
        if (id & 0x80000000)
        {
            id &= 0x7fffffff;
            E24_007388C0 *e = &c0.arr[id];
            for (int i = 0; i < 8; i++)
                Hide_007388C0(e->ids[i]);
            c0.Free(id);
            return;
        }
    }
    if (!b15)
    {
        SDSRemove_007388C0(id, a98.arr[id].sub);
        Redisplay_007388C0(id);
    }
    a98.Free(id);
}
#pragma code_seg()
