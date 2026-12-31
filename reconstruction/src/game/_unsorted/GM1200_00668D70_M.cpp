struct K12 { int a, b, c; };
struct Obj12 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual bool GetKey(K12* k); };
struct N12 { N12* next; N12* prev; Obj12* data; };
struct It12 { N12* n; It12(N12* x) : n(x) {} It12(const It12& o) : n(o.n) {} };
struct L12 { N12* head; It12 erase(It12 pos); };
struct M12 { void* header; void* find(K12* k); unsigned erase(K12* k); };
struct Out12 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void Changed(); };
struct Self12 { char unknown_0x00[0x10]; L12 list; M12 map; bool Remove(Obj12* p, bool notify); };
void __cdecl FUN_006678c0(unsigned m);
#pragma code_seg(".text$00668D70")
bool Self12::Remove(Obj12* p, bool notify)
{
    K12 k; k.a = 0; k.b = 0; k.c = 0;
    if (p->GetKey(&k)) {
        if (map.find(&k) != map.header) {
            map.erase(&k);
            N12* h = list.head;
            for (N12* n = h->next; n != h; n = n->next) {
                if (n->data == p) {
                    It12 it(n);
                    list.erase(it);
                    if (notify) {
                        ((Out12*)((char*)this - 0x1c))->Changed();
                        FUN_006678c0(0x2537f799);
                    }
                    return true;
                }
            }
        }
    }
    return false;
}
#pragma code_seg()








