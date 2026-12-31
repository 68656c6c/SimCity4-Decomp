#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct S743_007AF720 { int a[5]; void Ctor(); unsigned char Dtor(); };
struct Var743_007AF720 { int a[5]; Var743_007AF720* Ctor(S743_007AF720*); unsigned char Dtor(); };
struct Inner743_007AF720 { V4 V4 V1 virtual char Bool(); V4 V4 V4 V1 V1 virtual int Int(); V16 V4 V4 V4 V1 V1 virtual void Str(S743_007AF720*); };
struct Args743_007AF720 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual Inner743_007AF720* Get(int); virtual Inner743_007AF720* Get6(int); virtual void Set(int, Var743_007AF720*);
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void SetRes(int); virtual bool Eq(int, const char*, int); };
struct View743_007AF720 { char pad_u1[0xfc]; float fc; float f100; float f104; };
struct RView743_007AF720 { void ClearSelection(); };
struct App743_007AF720 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void SetX(bool); };
struct GZ743_007AF720 { char pad_u2[0xf0a]; unsigned char f; };
extern "C" App743_007AF720* DAT_00b43c94_007AF720;
extern "C" GZ743_007AF720* DAT_00b43cd8_007AF720;
struct Screen743_007AF720 {
  char pad_u3[0xe0]; RView743_007AF720* rv; char pad_0xe4[0x174 - 0xe4]; View743_007AF720* view;
  char ProcessCommand(unsigned, Args743_007AF720*, Args743_007AF720*);
  char LoadRegion_007AF720(S743_007AF720*);
  char LaunchCity_007AF720(S743_007AF720*, int, S743_007AF720*, bool);
  void Prefs1_007AF720();
  void Prefs2_007AF720();
  void MakeWholeRegion_007AF720();
};

#pragma code_seg(".text$007AF720")
char Screen743_007AF720::ProcessCommand(unsigned id, Args743_007AF720* a, Args743_007AF720* res)
{
    switch (id)
    {
        case 0x2a94826b:
        case 0x2a948272:
        {
            View743_007AF720* v = view;
            v->f100 = v->f104 * 0.0f;
            return 0;
        }
        case 0xbb3c277:
        {
            S743_007AF720 s;
            s.Ctor();
            a->Get(0)->Str(&s);
            if (!LoadRegion_007AF720(&s))
            {
                res->SetRes(2);
            }
            s.Dtor();
            return 0;
        }
        case 0xbb2747d:
        {
            S743_007AF720 s;
            int n;
            s.Ctor();
            a->Get(0)->Str(&s);
            if (a->Eq(1, "small", 0))
            {
                n = 0;
            }
            else
            {
                if (a->Eq(1, "medium", 0))
                {
                    n = 1;
                }
                else
                {
                    if (a->Eq(1, "large", 0))
                    {
                        n = 2;
                    }
                    else
                    {
                        if (a->Eq(1, "any", 0))
                        {
                            n = 3;
                        }
                        else
                        {
                            n = a->Get(1)->Int();
                        }
                    }
                }
            }
            bool e = a->Eq(2, "empty", 0);
            if (LaunchCity_007AF720(&s, n, &s, e))
            {
                Var743_007AF720 var;
                res->Set(0, var.Ctor(&s));
                var.Dtor();
            }
            else
            {
                res->SetRes(2);
            }
            s.Dtor();
            return 0;
        }
        case 0x6a935cd8:
        {
            View743_007AF720* v = view;
            v->fc = v->f104 * -1.0f;
            return 0;
        }
        case 0x2a94826e:
        case 0x2a948275:
        {
            View743_007AF720* v = view;
            v->fc = v->f104 * 0.0f;
            return 0;
        }
        case 0x6a935cdd:
        {
            View743_007AF720* v = view;
            v->f100 = v->f104 * -1.0f;
            return 0;
        }
        case 0x6a935cf1:
        rv->ClearSelection();
        return 0;
        case 0x6a935ce2:
        {
            View743_007AF720* v = view;
            v->f100 = v->f104;
            return 0;
        }
        case 0x6a935ce0:
        {
            View743_007AF720* v = view;
            v->fc = v->f104;
            return 0;
        }
        case 0x6a935e3c:
        {
            char b = a->Get(0)->Bool();
            Prefs1_007AF720();
            Prefs2_007AF720();
            DAT_00b43c94_007AF720->SetX(b == 0);
            return 0;
        }
        case 0x6aa9fe51:
        {
            Inner743_007AF720* o = a->Get6(0);
            GZ743_007AF720* g = DAT_00b43cd8_007AF720;
            if (o != 0)
            {
                g->f = o->Bool();
                return 0;
            }
            g->f = g->f == 0;
            return 0;
        }
        case 0x6a9757c2:
        MakeWholeRegion_007AF720();
        return 0;
        default:
        return 0;
    }
    return 0;
}
#pragma code_seg()
