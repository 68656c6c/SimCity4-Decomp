struct M473 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void SetType(unsigned);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void SetSender(void *); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void SetA(int);
        virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
        virtual void SetB(int);
    M473 *Ctor();
};
struct L1_473 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void Notify(void *, int, int); };
struct L2_473 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void Recv(M473 *); };
struct N473 { N473 *next, *prev; void *val; };
void *__cdecl MsgNew473(unsigned n);
struct C473 {
    char pad_u1[0x3c]; N473 *l3c; N473 *l40;
    void Send(int a, int b);
};
#pragma code_seg(".text$00473D40")
void C473::Send(int a, int b)
{
    N473 *h1 = l3c;
    N473 *it = h1->next;
    while (it != h1)
    {
        N473 *cur = it;
        it = it->next;
        ((L1_473 *)cur->val)->Notify(this, a, b);
    }
    N473 *j = l40->next;
    while (it != h1)
    {
        N473 *cur = j;
        j = j->next;
        L2_473 *l = (L2_473 *)cur->val;
        void *m = MsgNew473(0x2c);
        M473 *msg = m ? ((M473 *)m)->Ctor() : 0;
        if (msg)
            msg->AddRef();
        msg->SetType(0x2bdfe414);
        msg->SetSender(this);
        msg->SetA(a);
        msg->SetB(b);
        l->Recv(msg);
        msg->Release();
    }
}
#pragma code_seg()







