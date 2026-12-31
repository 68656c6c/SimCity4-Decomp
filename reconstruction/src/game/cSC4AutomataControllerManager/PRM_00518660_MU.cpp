struct Tm51_00518660 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual const char* GetName(); };
struct Au51_00518660 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void f8(); virtual void fc(); virtual void f10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual Tm51_00518660* GetTmpl();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void SetTmpl(void*); };
#include <hash_map>
#include <list>
typedef std::hash_map<unsigned long, std::list<Au51_00518660*> > M51_00518660;
struct Grid51_00518660 { char c; void FUN_00517a90(Au51_00518660*); };
struct Mgr51_00518660 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40();
    virtual void* Find(Tm51_00518660*); };
struct RZ51_00518660 { void* vt; char* b; char* e; char* c; int x; };
void *RZSTLAlloc(unsigned size);
void FUN_0090f574_00518660(RZ51_00518660*, const char*, ...);
void RZSTLFree(void *block);
extern char DAT_00a80810_00518660;
struct Self51_00518660 { char unknown_0x00[0x11]; unsigned char inited; char unknown_0x12[0xa]; Grid51_00518660 grid; char unknown_0x1d[0x27]; Mgr51_00518660* mgr; char unknown_0x48[0x10]; M51_00518660 hash; void HandlePostCityInit(); };
#pragma code_seg(".text$00518660")
void Self51_00518660::HandlePostCityInit()
{
    if (inited)
    {
        M51_00518660::iterator it;
        for (it = hash.begin(); it != hash.end(); ++it)
        {
            std::list<Au51_00518660*> &l = (*it).second;
            std::list<Au51_00518660*>::iterator p = l.begin();
            while (p != l.end())
            {
                Au51_00518660* a = *p;
                if (!a)
                {
                    continue;
                    ++p;
                }
                Tm51_00518660* t = a->GetTmpl();
                void* r = mgr->Find(t);
                if (r == 0)
                {
                    RZ51_00518660 s;
                    s.b = 0;
                    s.e = 0;
                    s.c = 0;
                    char* q = (char*)RZSTLAlloc(8);
                    s.c = q + 8;
                    s.b = q;
                    s.e = q;
                    *q = 0;
                    (s.vt) = &DAT_00a80810_00518660;
                    s.x = 0;
                    FUN_0090f574_00518660(&s, "Couldn't find automata controller template '%s' in scripts.  Removing controller.\n", t->GetName());
                    p = l.erase(p);
                    a->f10();
                    a->f8();
                    (s.vt) = &DAT_00a80810_00518660;
                    if (s.b)
                    {
                        RZSTLFree(s.b);
                    }
                }
                else
                {
                    a->SetTmpl(r);
                    a->fc();
                    grid.FUN_00517a90(a);
                    ++p;
                }
            }
        }
    }
}
#pragma code_seg()
