void *__cdecl Memmove_009EEB70_0050D510(void *d, const void *s, unsigned n);
struct V_0050D510 { virtual void s0(void *); };
struct S { char unknown_0x00[0xb4]; V_0050D510 **start, **finish; void ClearStateStack(); };
#pragma code_seg(".text$0050D510")
void S::ClearStateStack()
{
    V_0050D510 **p = start;
    if (p != finish)
    {
        do
        {
            V_0050D510 *o = *p;
            if (o)
            {
                o->s0(this);
                operator delete(o);
            }
            p++;
        }
        while (p != finish);
    }
    V_0050D510 **f = start;
    V_0050D510 **l = finish;
    V_0050D510 **e2 = finish;
    V_0050D510 **r;
    if (l == e2)
    {
        r = f;
    }
    else
    {
        r = (V_0050D510**)((char*)Memmove_009EEB70_0050D510(f, l, ((char*)e2 - (char*)l)) + ((char*)e2 - (char*)l));
    }
    finish = r;
}
#pragma code_seg()
