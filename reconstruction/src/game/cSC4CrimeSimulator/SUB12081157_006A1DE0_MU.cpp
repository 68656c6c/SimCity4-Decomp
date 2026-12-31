struct R6A_006A1DE0 { int x0, y0, x1, y1;  };
struct Row6A_006A1DE0 { unsigned char* b; unsigned char* e; unsigned char* c; };
struct Grid6A_006A1DE0 { Row6A_006A1DE0* rows; };
struct Ev6A_006A1DE0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void GetRect(R6A_006A1DE0*); };
struct Mp6A_006A1DE0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual unsigned char Sum(int x, int y, int w, int h); };
struct M58_006A1DE0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual Mp6A_006A1DE0* GetMap(); };
struct M5C_006A1DE0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual int Shift();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual Grid6A_006A1DE0* GetGrid(); };
struct Fac6A_006A1DE0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual Ev6A_006A1DE0* Create(); };
extern Fac6A_006A1DE0* DAT_00b43d08_006A1DE0;
struct Curve6A_006A1DE0 { float Get(float x); };
struct Rnd6A_006A1DE0 { double Uniform(); };
extern Rnd6A_006A1DE0 DAT_00b48630_006A1DE0;
struct Crime6A_006A1DE0 {
    char pad_u1[0x58]; M58_006A1DE0* m58; M5C_006A1DE0* m5c; Mp6A_006A1DE0* m60; char pad_0x64[0x80 - 0x64];
    long maxX; int maxY; int maxV; char pad_0x8c[0x14c - 0x8c]; Curve6A_006A1DE0 curve;
    char AddEvent_006A1DE0(Ev6A_006A1DE0* e);
    int AddCrimes(int n);
};
#pragma code_seg(".text$006A1DE0")
int Crime6A_006A1DE0::AddCrimes(int count)
{
    Grid6A_006A1DE0* g = (*(M5C_006A1DE0* *)&m5c)->GetGrid();
    int added = 0;
    for (int i = 0; i < count; i++)
    {
        Ev6A_006A1DE0* ev = DAT_00b43d08_006A1DE0->Create();
        if (!ev)
        {
            continue;
        }
        {
            int sh = (*(M5C_006A1DE0* *)&m5c)->Shift();
            {
                R6A_006A1DE0 r;
                ev->GetRect(&r);
int d = m58->GetMap()->Sum(r.x0, r.y0, r.x1 - r.x0 + 1, r.y1 - r.y0 + 1); d -= m60->Sum(r.x0, r.y0, r.x1 - r.x0 + 1, r.y1 - r.y0 + 1); float prob = curve.Get((float)d);
                if (!(DAT_00b48630_006A1DE0.Uniform() < prob))
                {
                    unsigned char amt = AddEvent_006A1DE0(ev);
                    if (amt)
                    {
                        r.x0 >>= sh;
                        r.y0 >>= sh;
                        r.x1 >>= sh;
                        r.y1 >>= sh;
                        for (int x = r.x0; x <= r.x1; x++)
                        {
                            for (int y = r.y0; y <= r.y1; y++)
                            {
                                int v = *(&g->rows[x].b[y]) + amt;
                                unsigned char c;
                                if (v > 0xff)
                                {
                                    c = 0xff;
                                }
                                else
                                {
                                    c = v < 0 ? 0 : v;
                                }
                                *(&g->rows[x].b[y]) = c;
                                if ((int)c > maxV)
                                {
                                    maxV = c;
                                    maxX = x;
                                    maxY = y;
                                }
                            }
                        }
                        added++;
                    }
                }
            }
        }
    }
    return added;
}
#pragma code_seg()
