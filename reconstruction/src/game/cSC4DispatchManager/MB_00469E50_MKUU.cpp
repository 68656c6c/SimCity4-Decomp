struct Trip854_00469E50_00469E50 { int a, b, c; };
struct Sub854_00469E50_00469E50 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void Set(Trip854_00469E50_00469E50* p); };
struct X854_00469E50_00469E50 { virtual void vfn_0x00(); virtual void AddRef(); };
struct Obj854_00469E50_00469E50 {
  virtual void vfn_0x00();
  virtual void AddRef();
  virtual void Release();
  virtual Sub854_00469E50_00469E50* GetSub();
  virtual void Init();
  virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
  virtual void SetId(unsigned);
  virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
  virtual unsigned short GetType();
  virtual void vfn_0x3c(); virtual void vfn_0x40();
  virtual void SetX(X854_00469E50_00469E50*);
  virtual X854_00469E50_00469E50* GetX();
};
struct Disp854_00469E50_00469E50 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual X854_00469E50_00469E50* Create(int, int, unsigned*); virtual void Attach(X854_00469E50_00469E50*, unsigned*); };
struct Info854_00469E50_00469E50 { unsigned id; int x4; unsigned w8; int xc; int x10; int x14; int x18; int x1c; X854_00469E50_00469E50* x20; int x24; Obj854_00469E50_00469E50* x28; };
struct DM854_00469E50_00469E50 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
  virtual Disp854_00469E50_00469E50* GetDisp_00469E50_00469E50(unsigned);
  virtual void vfn_0x40(); virtual void vfn_0x44();
  virtual Obj854_00469E50_00469E50* GetFree_00469E50_00469E50();
  char unknown_0x04[0x2c];
  Obj854_00469E50_00469E50** b;
  Obj854_00469E50_00469E50** e;
  int x38;
  unsigned x3c;
  bool InitDispatch(Info854_00469E50_00469E50* p);
};
extern "C" void* __cdecl memmove854_00469E50_00469E50(void*, const void*, unsigned);
extern "C" void* __cdecl new854_00469E50_00469E50(unsigned);
struct Pyl854_00469E50_00469E50 { Obj854_00469E50_00469E50* Ctor(int); };
__forceinline void erase854_00469E50_00469E50(Obj854_00469E50_00469E50** it, DM854_00469E50_00469E50* m)
{
  Obj854_00469E50_00469E50** n = it + 1;
  if (m->e != n) memmove854_00469E50_00469E50(it, n, (char*)m->e - (char*)n);
  --m->e;
}
#pragma code_seg(".text$00469E50")
bool DM854_00469E50_00469E50::InitDispatch(Info854_00469E50_00469E50* p)
{
    Disp854_00469E50_00469E50* d = GetDisp_00469E50_00469E50(p->id);
    if (!d)
    {
        return false;
    }
    Obj854_00469E50_00469E50* o = GetFree_00469E50_00469E50();
    if (o)
    {
        X854_00469E50_00469E50* x = o->GetX();
        if (x)
        {
            x->AddRef();
        }
        p->x20 = x;
        o->AddRef();
        p->x28 = o;
        p->w8 = o->GetType();
        d->Attach(x, &p->w8);
        Obj854_00469E50_00469E50** it = b;
        if (it != e)
        {
            do
            {
                Obj854_00469E50_00469E50* q = *it;
                if (q == o)
                {
                    q->Release();
                    erase854_00469E50_00469E50(it, this);
                    break;
                }
                ++it;
            }
            while (it != e);
        }
    }
    else
    {
        X854_00469E50_00469E50* x = d->Create(p->x14, p->x1c, &p->w8);
        if (!x)
        {
            return false;
        }
        x->AddRef();
        p->x20 = x;
        if (p->id == x3c)
        {
            for (Obj854_00469E50_00469E50** it = b; it != e; ++it)
            {
                Obj854_00469E50_00469E50* q = *it;
                if (q->GetType() == p->w8)
                {
                    o = q;
                    erase854_00469E50_00469E50(it, this);
                    goto done;
                }
            }
        }
        {
            void* m = new854_00469E50_00469E50(0x1cc);
            if (m)
            {
                Obj854_00469E50_00469E50* n = ((Pyl854_00469E50_00469E50*)m)->Ctor(1);
                if (n)
                {
                    n->AddRef();
                    n->Init();
                    n->SetX(p->x20);
                }
            }
        }
        done:
        p->x28 = o;
    }
    if (o)
    {
        Trip854_00469E50_00469E50 t;
        t.a = p->x14;
        t.b = p->x18;
        t.c = p->x1c;
        o->GetSub()->Set(&t);
        o->SetId(p->id);
    }
    return true;
}
#pragma code_seg()




