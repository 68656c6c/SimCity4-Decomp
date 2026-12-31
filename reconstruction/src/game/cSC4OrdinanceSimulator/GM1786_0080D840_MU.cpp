#include <map>
struct IOrd_0080D840 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual unsigned GetID();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual bool IsAvailable();
    virtual bool IsIncome();
    virtual void vfn_0x4c(); virtual __int64 GetMonthlyAmount();
    virtual bool IsOn();
};
#pragma pack(push, 4)
struct cSC4OrdinanceSimulator_0080D840 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void SetOrdinanceAvailable_0080D840(unsigned, bool);
    int pad[5];
    __int64 expense;
    __int64 income;
    int pad2[2];
    std::map<unsigned, IOrd_0080D840*> ords;
    void SimulationBegin();
};
#pragma pack(pop)
#pragma code_seg(".text$0080D840")
void cSC4OrdinanceSimulator_0080D840::SimulationBegin()
{
    expense = 0;
    income = 0;
    std::map<unsigned, IOrd_0080D840*>::iterator end = ords.end();
    for (std::map<unsigned, IOrd_0080D840*>::iterator it = ords.begin(); it != end; ++it)
    {
        IOrd_0080D840 *o = (*it).second;
        if (o->IsAvailable())
        {
            if (!o->IsOn())
                SetOrdinanceAvailable_0080D840(o->GetID(), false);
        }
        else if (o->IsOn())
        {
            SetOrdinanceAvailable_0080D840(o->GetID(), true);
        }
        if (o->IsIncome())
        {
            __int64 v = o->GetMonthlyAmount();
            if (v > 0)
                income += v;
            else
                expense -= v;
        }
    }
}
#pragma code_seg()
