struct Key { int a, b, c; };
struct IObj {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual int GetId();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual bool GetKey(Key*); };
struct IL { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual IObj* Owner(); virtual void Notify(int, int); virtual void vfn_0x20(); virtual IObj* Owner9(); virtual void Notify10(int, int); };
struct Node { Node* next; Node* prev; IL* val; };
struct KMap { int hdr; int x[2]; int find(Key*); int erase(Key*); };
struct Outer {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void f13(); };
extern "C" void FUN_006678c0(int);
void RZSTLFree(void *block);
struct Self { char pad_u1[0x10]; Node* m10; KMap m14; Node* m20; bool Remove(IObj* p, bool flag); };
#pragma code_seg(".text$00668E20")
bool Self::Remove(IObj* p, bool flag)
{
    Key k;
    k.a = 0;
    k.b = 0;
    k.c = 0;
    if (p->GetKey(&k))
    {
        if (m14.find(&k) == m14.hdr)
        {
            return false;
        }
        m14.erase(&k);
        int id = p->GetId();
        Node* head = m20;
        Node* found;
        Node* n = head->next;
        while (n != head)
        {
            if ((void*)n->val == (void*)p)
            {
                found = n;
            }
            else
            {
                IL* c_516 = n->val;
                if (c_516->Owner() == p)
                {
                    n->val->Notify(id, 1);
                }
            }
            n = n->next;
        }
        Node* nx = found->next;
        Node* pv = found->prev;
        pv->next = nx;
        nx->prev = pv;
        IL* c_324 = found->val;
        if (c_324)
        {
            c_324->Release();
        }
        RZSTLFree(found);
        Node* h2 = m10;
        for (Node* n2 = h2->next; n2 != h2; n2 = n2->next)
        {
            if (n2->val->Owner9() == p)
            {
                n2->val->Notify10(id, 1);
            }
        }
        if (flag)
        {
            ((Outer*)((char*)this - 0x1c))->f13();
            FUN_006678c0(0x2537f799);
        }
        return true;
    }
    else
    {
        return false;
    }
}
#pragma code_seg()



