//@@block 006D7690
struct AP6_006D7690 { unsigned *c; AP6_006D7690(unsigned *x) : c(x) {} };
struct V6D_006D7690 { unsigned* b; unsigned* e; AP6_006D7690 c; V6D_006D7690() : b(0), e(0), c(0) {} void Ins(unsigned*, unsigned*, char*, int, int); };
extern "C" void* New_5e55e0_006D7690(unsigned);
extern "C" void Memset32_910003_006D7690(void*, int, unsigned);
struct C6D_006D7690 { V6D_006D7690* pv; int arr[0xc07]; V6D_006D7690 v; char* p302c; char* p3030; int m3034; C6D_006D7690(); };
#pragma code_seg(".text$006D7690")
C6D_006D7690::C6D_006D7690()
{
    V6D_006D7690* vv = &v;
    char* q = (char*)New_5e55e0_006D7690(0x24000);
    unsigned p = (unsigned)q;
    char tag;
    unsigned* e = vv->e;
    if (e != vv->c.c) {
        if (e) *e = p;
        vv->e++;
    } else {
        vv->Ins(e, &p, &tag, 1, 1);
    }
    p302c = q;
    p3030 = q + 0x24000;
    m3034 = 0;
    Memset32_910003_006D7690(arr, 0, 0xc07);
    pv = vv;
}
#pragma code_seg()








