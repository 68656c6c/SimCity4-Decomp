struct Holder705_00711810_00711810 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual int Props(); };
struct PMgr705_00711810_00711810 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char Get(int*, unsigned, Holder705_00711810_00711810**, int, int); };
struct Obj705_00711810_00711810 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual int Props(); };
struct Zoo705_00711810_00711810 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual int Count(); virtual void Ids(unsigned*, unsigned*);
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual Obj705_00711810_00711810* At(unsigned); };
struct CV705_00711810_00711810 { unsigned char* b; unsigned char* e; unsigned char* c; };
struct IV705_00711810_00711810 { int* b; int* e; int* c; };
extern "C" PMgr705_00711810_00711810* DAT_00b43ca8_00711810_00711810;
extern "C" Zoo705_00711810_00711810* DAT_00b43d90_00711810_00711810;
extern "C" char Prop1705_00711810_00711810(int, unsigned, CV705_00711810_00711810*);
extern "C" char Prop2705_00711810_00711810(int, unsigned, IV705_00711810_00711810*);
extern "C" void Free705_00711810_00711810(void*);
extern "C" void* NewArr705_00711810_00711810(unsigned);
extern "C" void DelArr705_00711810_00711810(void*);
__forceinline const int& Max705_00711810_00711810(const int& a, const int& b) { return a < b ? b : a; }
__forceinline const int& Min705_00711810_00711810(const int& a, const int& b) { return a > b ? b : a; }
struct Sim705_00711810_00711810 { void UpdateTravelStrategies(); };
#pragma code_seg(".text$00711810")
void Sim705_00711810_00711810::UpdateTravelStrategies()
{
    Holder705_00711810_00711810* h;
    int key[3];
    key[0] = 0x6534284a;
    key[1] = 0xe7e2c2db;
    key[2] = 0xc9133286;
    if (DAT_00b43ca8_00711810_00711810->Get(key, 0xa52160f5, &h, 0, 0))
    {
        int props = h->Props();
        int i = 0;
        unsigned char* p = (unsigned char*)this + 0xc5d;
        do
        {
            CV705_00711810_00711810 v;
            v.b = 0; v.e = 0; v.c = 0;
            char ok = Prop1705_00711810_00711810(props, i + 0x4953e8a3, &v);
            if (ok)
            {
                p[-1] = v.b[0];
                p[0] = v.b[1];
                p[1] = v.b[2];
            }
            if (v.b) Free705_00711810_00711810(v.b);
            i++;
            p += 3;
        } while (i < 4);
        h->Release();
    }
    Zoo705_00711810_00711810* z = DAT_00b43d90_00711810_00711810;
    if (z && z->Count())
    {
        unsigned* ids = (unsigned*)NewArr705_00711810_00711810(z->Count() << 2);
        unsigned cnt;
        z->Ids(ids, &cnt);
        for (unsigned i = 0; i < cnt; i++)
        {
            Obj705_00711810_00711810* o = z->At(ids[i]);
            IV705_00711810_00711810 v;
            v.b = 0; v.e = 0; v.c = 0;
            if (o)
            {
                if (o->Props() && Prop2705_00711810_00711810(o->Props(), 0x8a612fee, &v))
                {
                    int tmp;
                    int zero = 0;
                    int hundred = 100;
                    unsigned char* p = (unsigned char*)this + 0xc60;
                    int* q = v.b + 2;
                    int n = 3;
                    do
                    {
                        tmp = p[-1] + q[-2];
                        tmp = Max705_00711810_00711810(tmp, zero);
                        p[-1] = (unsigned char)Min705_00711810_00711810(tmp, hundred);
                        tmp = p[0] + q[-1];
                        tmp = Max705_00711810_00711810(tmp, zero);
                        p[0] = (unsigned char)Min705_00711810_00711810(tmp, hundred);
                        tmp = p[1] + q[0];
                        tmp = Max705_00711810_00711810(tmp, zero);
                        tmp = Min705_00711810_00711810(tmp, hundred);
                        p[1] = (unsigned char)tmp;
                        q += 3;
                        p += 3;
                    } while (--n);
                }
                if (v.b) Free705_00711810_00711810(v.b);
            }
        }
        DelArr705_00711810_00711810(ids);
    }
}
#pragma code_seg()






