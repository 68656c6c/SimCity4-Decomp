typedef unsigned int u32_006484D0;
struct G97B_Base_006484D0 { virtual void v0_006484D0(); virtual u32_006484D0 AddRef(); bool QI_006484D0(u32_006484D0 id, void **out); };
struct G97B_006484D0_006484D0 : G97B_Base_006484D0 { bool QueryInterface(u32_006484D0 id, void **out); };
#pragma code_seg(".text$006484D0")
bool G97B_006484D0_006484D0::QueryInterface(u32_006484D0 id, void **out)
{
    if (id == 0x49c05b9f)
    {
        *out = this;
        AddRef();
        return true;
    }
    if (id == 0xa9764c8c)
    {
        *out = this;
        AddRef();
        return true;
    }
    return QI_006484D0(id, out);
}
#pragma code_seg()
