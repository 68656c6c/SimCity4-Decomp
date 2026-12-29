//@@block 006A1DE0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct R6A_006A1DE0 { int x0, y0, x1, y1;  };
struct Row6A_006A1DE0 { unsigned char* b; unsigned char* e; unsigned char* c; };
struct Grid6A_006A1DE0 { Row6A_006A1DE0* rows; };
struct Ev6A_006A1DE0 { V4 V4 V4 V1 V1 virtual void GetRect(R6A_006A1DE0*); };
struct Mp6A_006A1DE0 { V4 V4 virtual unsigned char Sum(int x, int y, int w, int h); };
struct M58_006A1DE0 { V4 V1 virtual Mp6A_006A1DE0* GetMap(); };
struct M5C_006A1DE0 { V4 V4 V1 V1 V1 virtual int Shift(); V4 V4 V4 virtual Grid6A_006A1DE0* GetGrid(); };
struct Fac6A_006A1DE0 { V4 V4 V4 V1 virtual Ev6A_006A1DE0* Create(); };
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
            M5C_006A1DE0* c_605 = *(M5C_006A1DE0* *)&m5c;
            int sh = c_605->Shift();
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
                                unsigned char c_39 = amt;
                                int v = *(&g->rows[x].b[y]) + c_39;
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
// submitted: dv3-a; model claude-fable-5-2
