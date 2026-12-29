//@@block 004C7E10
#define V1(n) virtual void n();
#define V4(p) V1(p##0) V1(p##1) V1(p##2) V1(p##3)
#define V16(p) V4(p##a) V4(p##b) V4(p##c) V4(p##d)
struct Mgr {
  V16(a) V4(b) V4(c) V1(d) V1(e) V1(f)
  virtual char f27(int, void *);
};
extern Mgr *DAT_00b43da4;
extern void *PTR_FUN_00a80810;
extern void *FUN_0090cf54(int);
extern void FUN_0090cf63(void *);
extern char FUN_004c3ca0(int, int, int);
struct O {
  void *vt;
  unsigned char *b, *e, *c;
  void *x10;
  int pad[5];
  int f28, f2c, pad2, f34;
  int tail[2];
};
#pragma code_seg(".text$004C7E10")
char FUN_004c7e10(int p1, int p2, char p3, int p4)
{
    if (p3)
    {
        O o;
        o.b = 0;
        o.e = 0;
        o.c = 0;
        unsigned char *nb = (unsigned char *)FUN_0090cf54(8);
        o.b = nb;
        o.e = nb;
        o.c = nb + 8;
        *nb = 0;
        o.vt = &PTR_FUN_00a80810;
        o.x10 = 0;
        o.f28 = 0;
        o.f2c = 0;
        o.f34 = 0;
        unsigned char *q = (unsigned char *)FUN_0090cf54(8);
        *q = 0;
        void * a_10 = &o;
        if (DAT_00b43da4->f27(p4, a_10))
        {
            char r = FUN_004c3ca0(p1, p2, o.f28);
            FUN_0090cf63(q);
            unsigned char *t = o.b;
            o.vt = &PTR_FUN_00a80810;
            if (t)
            {
                FUN_0090cf63(t);
            }
            return r;
        }
        FUN_0090cf63(q);
        unsigned char *t = o.b;
        o.vt = &PTR_FUN_00a80810;
        if (t != 0)
        {
            FUN_0090cf63(t);
        }
        return 0;
    }
    else
    {
        return 1;
    }
}
#pragma code_seg()



