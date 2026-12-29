extern "C" unsigned strlen(const char *);
#pragma intrinsic(strlen)
//@@block 0081E640
#include <string>
extern char PTR_FUN_00a80810[];
struct gm1290_S_81E {
    void *vt; std::string s; int rc;
    gm1290_S_81E(const char *p) : s(p) { vt = PTR_FUN_00a80810; rc = 0; }
};
struct gm1290_T_81E { int G(gm1290_S_81E *s, unsigned a, unsigned b, unsigned c); int F(const char *p, unsigned a, unsigned b, unsigned c); };
#pragma code_seg(".text$0081E640")
int gm1290_T_81E::F(const char *p, unsigned a, unsigned b, unsigned c)
{
    gm1290_S_81E s(p);
    return G(&s, a, b, c);
}
#pragma code_seg()




