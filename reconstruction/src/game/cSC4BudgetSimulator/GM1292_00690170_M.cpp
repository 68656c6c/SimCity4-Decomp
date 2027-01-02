struct K6Bud {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual bool Spend(__int64 amt);
    char unknown_0x08[0x20]; __int64 funds; __int64 shown;
    void Reset();
    bool DepositFunds(__int64 amt);
};
#pragma code_seg(".text$00690170")
bool K6Bud::DepositFunds(__int64 amt)
{
    if (amt > 0) {
        if (funds >= 0 && 0x7fffffffffffffffi64 - funds <= amt) funds = 0x7fffffffffffffffi64;
        else funds += amt;
        shown = funds;
        Reset();
    } else if (amt < 0) {
        return Spend(-amt);
    }
    return true;
}
#pragma code_seg()










