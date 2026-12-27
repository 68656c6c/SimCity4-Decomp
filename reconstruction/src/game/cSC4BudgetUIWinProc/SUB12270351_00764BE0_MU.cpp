template <class T> class cRZAutoRefCount {
public:
    T* object;
    operator T*() const { return object; }
    T* operator->() const { return object; }
    bool operator!() const { return object == 0; }
    cRZAutoRefCount& operator=(T* other)
    {
        if (other != object) {
            T* old = object;
            if (other)
                other->AddRef();
            object = other;
            if (old)
                old->Release();
        }
        return *this;
    }
};
#define V4_00764BE0(n) virtual void v##n##0(); virtual void v##n##4(); virtual void v##n##8(); virtual void v##n##c();
class cISC4BudgetSimulator_00764BE0 {
public:
    virtual void vfn_0x00_00764BE0(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c_00764BE0();
    V4_00764BE0(1) V4_00764BE0(2) V4_00764BE0(3) V4_00764BE0(4) V4_00764BE0(5) V4_00764BE0(6) V4_00764BE0(7) V4_00764BE0(8) V4_00764BE0(9)
    virtual void IssueBond(unsigned long amount);                         // +0xa0
};
class cISC4City_00764BE0 {
public:
    V4_00764BE0(0) V4_00764BE0(1) V4_00764BE0(2) V4_00764BE0(3) V4_00764BE0(4) V4_00764BE0(5) V4_00764BE0(6) V4_00764BE0(7) V4_00764BE0(8) V4_00764BE0(9) V4_00764BE0(a) V4_00764BE0(b) V4_00764BE0(c)
    virtual cISC4BudgetSimulator_00764BE0* GetBudgetSimulator();                   // +0xd0
};
extern cISC4City_00764BE0* DAT_00b43cec_00764BE0;
struct tBondEntry_00764BE0 {
    int field_0x00, field_0x04;
    unsigned long amount;                                                 // +0x08
    char pad_0x0c[0x14];
};
class cBondList_00764BE0_00764BE0 {
public:
    char pad_0x00[0x14];
    cRZAutoRefCount<cISC4BudgetSimulator_00764BE0> budgetSimulator;                // +0x14
    int field_0x18;
    tBondEntry_00764BE0* bonds;                                                    // +0x1c
    char pad_0x20[0x164];
    unsigned int bondCount;                                               // +0x184
    unsigned int firstNewBond;                                               // +0x188
    void IssueNewBonds();
};
#pragma code_seg(".text$00764BE0")
void cBondList_00764BE0_00764BE0::IssueNewBonds()
{
    if (bondCount > firstNewBond) {
        if (!budgetSimulator)
            budgetSimulator = DAT_00b43cec_00764BE0->GetBudgetSimulator();
        for (unsigned int i = firstNewBond; i < bondCount; i++)
            budgetSimulator->IssueBond(bonds[i].amount);
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
