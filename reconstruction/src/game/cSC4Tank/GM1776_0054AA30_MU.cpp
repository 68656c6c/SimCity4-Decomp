#include <vector>
struct cIS3DModelInstanceAnimated_0054AA30;
struct S54_0054AA30 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void W4(char); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void W7(int); };
struct T54_0054AA30 {
    char pad_u1[0x108]; std::vector<cIS3DModelInstanceAnimated_0054AA30*> vec; char pad_0x114[0x354 - 0x114]; cIS3DModelInstanceAnimated_0054AA30 *f354, *f358;
    char Base(S54_0054AA30 *);
    char Write(S54_0054AA30 *s);
};
#pragma code_seg(".text$0054AA30")
char T54_0054AA30::Write(S54_0054AA30 *s)
{
    s->W7(2);
    char r = Base(s);
    if (r)
    {
        char v = -1;
        char u = -1;
        for (unsigned i = 0; i < vec.size(); i++)
        {
            if (f354 == vec[i])
                u = (char)i;
            if (f358 == vec[i])
                v = (char)i;
        }
        s->W4(u);
        s->W4(v);
    }
    return r;
}
#pragma code_seg()
