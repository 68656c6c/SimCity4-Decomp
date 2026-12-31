#include "RZNodePool.h"
extern cPoolPages DAT_00b0a9f4_005FE9E0;
struct __declspec(novtable) A_5FE9E0_005FE9E0 { virtual void a0_005FE9E0() = 0; };
class cRZVariant { public: virtual ~cRZVariant(); int d[5]; };
class cGZPersistResourceImpl_005FE9E0 { public: virtual ~cGZPersistResourceImpl_005FE9E0(); int d[3]; };
struct B1_5FE9E0_005FE9E0 { virtual void b0_005FE9E0(); };
struct B_5FE9E0_005FE9E0 : B1_5FE9E0_005FE9E0, cRZVariant { virtual void b0_005FE9E0(); virtual ~B_5FE9E0_005FE9E0() {} };
struct X_5FE9E0_005FE9E0 : A_5FE9E0_005FE9E0, B_5FE9E0_005FE9E0, cGZPersistResourceImpl_005FE9E0 {
    virtual void a0_005FE9E0();
    virtual void b0_005FE9E0();
    virtual ~X_5FE9E0_005FE9E0() {}
    void *Del(unsigned f);
};
#pragma code_seg(".text$005FE9E0")
void *X_5FE9E0_005FE9E0::Del(unsigned f)
{
    this->X_5FE9E0_005FE9E0::~X_5FE9E0_005FE9E0();
    if (f & 1) {
        FreePoolBlock<0x1000, 0x40000036>(DAT_00b0a9f4_005FE9E0, this);
    }
    return this;
}
#pragma code_seg()
