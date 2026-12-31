struct T_8eba60_880 { int m(); };
struct T_975428_880 { int m(); };
void RZSTLFree(void *block);
extern char VT_00aaef2c;
struct M_880 { int a; int p; };
struct V_0067D880 { int m(int a0); };
#pragma code_seg(".text$0067D880")
int V_0067D880::m(int a0)
{
    *(int*)this = (int)&VT_00aaef2c;
    M_880 *s = (M_880*)((char*)this + 20);
    ((T_8eba60_880*)s)->m();
    int p = s->p;
    if (p) {
        RZSTLFree((void *)p);
    }
    ((T_975428_880*)this)->m();
    if ((a0 & 1)) {
        operator delete((void *)((int)this));
    }
    return (int)this;
}
#pragma code_seg()





