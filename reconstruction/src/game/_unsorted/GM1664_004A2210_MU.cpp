struct IMsg_A2_004A2210 { virtual bool QI(unsigned, void*);
    virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual unsigned GetType(); };
struct IList_A2_004A2210 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); IMsg_A2_004A2210** b; IMsg_A2_004A2210** e; };
struct ITgt_A2_004A2210 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual unsigned char GetKind(); };
struct IX_A2_004A2210 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual bool Get(unsigned, int, IList_A2_004A2210**); };
struct IH_A2_004A2210 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual IX_A2_004A2210* Find(); };
struct C_A2_004A2210 {
    void* vt; int m4, m8;
    int m0c;
    IH_A2_004A2210* m10;
    bool IsOccupantIncluded(IMsg_A2_004A2210* msg);
};
#pragma code_seg(".text$004A2210")
bool C_A2_004A2210::IsOccupantIncluded(IMsg_A2_004A2210* msg)
{
    bool result = false;
    if (msg->GetType() != 0xa823821e)
        return false;
    ITgt_A2_004A2210* t = 0;
    if (m0c == 0)
        return true;
    if (msg->QI(0xe9793a65, &t)) {
        if (t->GetKind() == m0c) {
            if (m0c == 3 && m10) {
                IX_A2_004A2210* x = m10->Find();
                if (x) {
                    IList_A2_004A2210* l;
                    if (x->Get(0xa8322b7f, 1, &l)) {
                        for (IMsg_A2_004A2210** it = l->b; it != l->e; ++it) {
                            if (*it == msg) {
                                result = true;
                                break;
                            }
                        }
                        l->Release();
                    }
                }
            }
            else
                result = true;
        }
        t->Release();
    }
    return result;
}
#pragma code_seg()




