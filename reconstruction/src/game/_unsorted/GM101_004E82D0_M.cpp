struct G101Q_004E82D0 {
    virtual void v0(); virtual void AddRef();
    bool QueryInterface(unsigned id, void **out);
};
#pragma code_seg(".text$004E82D0")
bool G101Q_004E82D0::QueryInterface(unsigned id, void **out)
{
    switch (id) {
    case 1:
    case 0x287fb697:
    case 0x6a12f51c:
        *out = this;
        AddRef();
        return true;
    }
    return false;
}
#pragma code_seg()
