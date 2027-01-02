#include <hash_set>
#include <vector>
struct E6CC_006CCEF0;
struct H6CC_006CCEF0 { unsigned int operator()(E6CC_006CCEF0* p) const { return (unsigned int)p; } };
typedef std::hash_set<E6CC_006CCEF0*, H6CC_006CCEF0> Set6CC_006CCEF0;
struct Y6CC_006CCEF0 { char pad_u1[0x28]; std::vector<E6CC_006CCEF0*> v; };
struct O6CC_006CCEF0 {
    virtual void a00(); virtual void a01(); virtual void a02(); virtual void a03();
    virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual Y6CC_006CCEF0* Get(); };
struct M6CC_006CCEF0 {
    virtual void a00(); virtual void a01(); virtual void a02(); virtual void a03();
    virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13();
    virtual void b0(); virtual void b1(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual bool Test(E6CC_006CCEF0*);
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void Other(Set6CC_006CCEF0*, E6CC_006CCEF0*); };
struct C6CC_006CCEF0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void b0(); virtual void b1();
    virtual void Do(int, O6CC_006CCEF0*, E6CC_006CCEF0*, int);
    char pad_0x4[0x18 - 4]; M6CC_006CCEF0* m18;
    void ConstructDefaultLot(int a, O6CC_006CCEF0* obj, E6CC_006CCEF0* sel, int d);
};
#pragma code_seg(".text$006CCEF0")
void C6CC_006CCEF0::ConstructDefaultLot(int a, O6CC_006CCEF0* obj, E6CC_006CCEF0* sel, int d)
{
    if (obj && !sel) {
        Y6CC_006CCEF0* y = obj->Get();
        if (y && y->v.begin() != y->v.end()) {
            Set6CC_006CCEF0 s(100);
            int n = y->v.size();
            for (int i = 0; i < n; i++) {
                E6CC_006CCEF0* e = y->v[i];
                if (m18->Test(e))
                    s.insert(e);
                else
                    m18->Other(&s, e);
            }
            if (s.size() != 0)
                sel = *s.begin();
        }
    }
    Do(a, obj, sel, d);
}
#pragma code_seg()


