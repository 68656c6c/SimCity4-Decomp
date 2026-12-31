struct K6Bud_00690200_00690200 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual bool DepositFunds_00690200(__int64 amt); virtual bool WithdrawFunds(__int64 amt);
    char unknown_0x08[0x20]; __int64 funds; __int64 shown;
    void Reset();
};
#pragma code_seg(".text$00690200")
bool K6Bud_00690200_00690200::WithdrawFunds(__int64 amt)
{
    if (amt > 0) {
        if (funds >= amt) {
            funds -= amt;
            shown = funds;
            Reset();
            return true;
        }
        return false;
    } else if (amt < 0) {
        return DepositFunds_00690200(-amt);
    }
    return true;
}
#pragma code_seg()
