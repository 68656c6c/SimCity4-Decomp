//@@block 00518660
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Tm51_00518660 { V4 V1 virtual const char* GetName(); };
struct Au51_00518660 { V1 V1 virtual void f8(); virtual void fc(); virtual void f10(); V1 V1 virtual Tm51_00518660* GetTmpl(); V4 V1 V1 V1 virtual void SetTmpl(void*); };
#include <hash_map>
#include <list>
typedef std::hash_map<unsigned long, std::list<Au51_00518660*> > M51_00518660;
struct Grid51_00518660 { char c; void FUN_00517a90(Au51_00518660*); };
struct Mgr51_00518660 { V16 V1 virtual void* Find(Tm51_00518660*); };
struct RZ51_00518660 { void* vt; char* b; char* e; char* c; int x; };
void* FUN_0090cf54_00518660(unsigned);
void FUN_0090f574_00518660(RZ51_00518660*, const char*, ...);
void FUN_0090cf63_00518660(void*);
extern char DAT_00a80810_00518660;
struct Self51_00518660 { char pad_0xad[0x11]; unsigned char inited; char pad_0xad2[0xa]; Grid51_00518660 grid; char pad_0xad3[0x27]; Mgr51_00518660* mgr; char pad_0xad4[0x10]; M51_00518660 hash; void HandlePostCityInit(); };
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
                    char* q = (char*)FUN_0090cf54_00518660(8);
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
                        FUN_0090cf63_00518660(s.b);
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
