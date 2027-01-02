#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Alloc990 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void* Alloc(unsigned); };
extern Alloc990* g_alloc990;
struct Svc990 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Get(unsigned, unsigned, void*); };
Svc990* GetSvc990();
struct SvcPtr990 { Alloc990* p; void Release(); };
struct LN990 { LN990* next; LN990* prev; unsigned v; };
struct List990 { LN990* head; void Destroy(); };
__forceinline void InitList990(List990& l) {
  l.head = 0;
  if (!g_alloc990) {
    SvcPtr990 t; t.p = 0;
    Svc990* s = GetSvc990();
    if (s) s->Get(0x3ae4bea3, 0x3ae4beab, &t.p);
    g_alloc990 = t.p;
    t.Release();
  }
  LN990* n = (LN990*)g_alloc990->Alloc(0xc);
  n->next = n; n->prev = n;
  l.head = n;
}
struct Obj990 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual bool f6(List990*); virtual bool f7(unsigned, unsigned*, unsigned*, unsigned*); };
struct Y990 { V16 V16 V16 virtual void f48(List990*); };
struct Mgr990 { V16 V16 V1 V1 virtual Y990* f34(); };
struct This990 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
  virtual Obj990* f15(unsigned);
  char pad_0x4[0x1c - 4]; Mgr990* m1c;
  int GetAvailablePylonCount(unsigned id);
};
#pragma code_seg(".text$0046AF10")
int This990::GetAvailablePylonCount(unsigned id)
{
    int count = 0;
    Obj990* o = f15(id);
    if (o == 0)
    {
        return 0;
    }
    List990 l;
    InitList990(l);
    if (o->f6(&l))
    {
        for (LN990* n = l.head->next; n != l.head; n = n->next)
        {
            unsigned b = 0, c = 0, a = 0;
            unsigned a_54 = n->v;
            if (o->f7(a_54, &b, &c, &a))
            {
                for (unsigned char i = 0; i < a; i++)
                {
                    if (b & (1 << i))
                    {
                        count++;
                    }
                }
            }
        }
        m1c->f34()->f48(&l);
    }
    l.Destroy();
    return count;
}
#pragma code_seg()
