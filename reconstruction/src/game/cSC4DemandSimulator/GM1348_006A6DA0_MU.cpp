typedef unsigned int uint;
void RZSTLFree(void *block);
struct T_6A6_006A6DA0
{
    int hdr;
    int cnt;
    void erase(unsigned int n);
};
struct S_6A6_006A6DA0
{
    T_6A6_006A6DA0 t;
    unsigned int a;
    S_6A6_006A6DA0(const S_6A6_006A6DA0 &o);
    __forceinline ~S_6A6_006A6DA0()
    {
        if (t.cnt != 0)
        {
            int n = *(int *)(t.hdr + 4);
            while (n != 0)
            {
                t.erase(*(unsigned int *)(n + 0xc));
                int nx = *(int *)(n + 8);
                RZSTLFree((void *)n);
                n = nx;
            }
            *(int *)(t.hdr + 8) = t.hdr;
            *(unsigned int *)(t.hdr + 4) = 0;
            *(int *)(t.hdr + 0xc) = t.hdr;
            t.cnt = 0;
        }
        if (t.hdr != 0)
        {
            RZSTLFree((void *)t.hdr);
        }
    }
};
void FUN_006a3470_006A6DA0(unsigned int *p, unsigned int v, S_6A6_006A6DA0 s);
#pragma code_seg(".text$006A6DA0")
void  FUN_006a6da0_006A6DA0(unsigned int *arg1, unsigned int *arg2, unsigned int *unused, S_6A6_006A6DA0 arg3)
{
  for (; arg1 != arg2; arg1 = arg1 + 1) {
    FUN_006a3470_006A6DA0(arg1,*arg1,arg3);
  }
}
#pragma code_seg()








