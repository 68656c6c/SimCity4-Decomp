//@@block 004AFB10
#include <list>
void  FUN_004afb10(int *arg1);

#pragma code_seg(".text$004AFB10")
struct R4AF { virtual void a0(); virtual void a1(); virtual void Release(); };
struct S4AF { R4AF *obj; int pad[6]; std::list<R4AF *> l; };
void __stdcall FUN_004afb10(S4AF *p)
{
    if (p != 0)
    {
        if (p->obj != 0)
        {
            p->obj->Release();
        }
        for (std::list<R4AF *>::iterator it = p->l.begin(); it != p->l.end(); ++it)
        {
            if (*it != 0)
            {
                (*it)->Release();
            }
        }
        p->l.clear();
    }
}
#pragma code_seg()








