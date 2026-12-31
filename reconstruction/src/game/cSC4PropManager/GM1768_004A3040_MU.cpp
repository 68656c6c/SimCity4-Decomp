struct G14i_IProp_004A3040 { virtual void vfn_0x00(); virtual int AddRef(); virtual int Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c();
    virtual void SetType(unsigned); };
struct G14i_Other_004A3040 { virtual void o0_004A3040(); };
struct G14i_Prop_004A3040 : G14i_IProp_004A3040 { static void* operator new(unsigned); static void operator delete(void*); G14i_Prop_004A3040(); char pad_u1[0x62]; };
struct G14i_VE_004A3040 : G14i_Other_004A3040, G14i_IProp_004A3040 { static void* operator new(unsigned); static void operator delete(void*); G14i_VE_004A3040(); char pad_u2[0x8c]; };
struct G14i_TD_004A3040 : G14i_Other_004A3040, G14i_IProp_004A3040 { static void* operator new(unsigned); static void operator delete(void*); G14i_TD_004A3040(); char pad_u3[0x98]; };
struct G14i_COM_004A3040 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool GetClassObject(unsigned, unsigned, G14i_IProp_004A3040**); };
G14i_COM_004A3040* G14i_GZCOM_004A3040();
struct G14i_Mgr_004A3040 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual bool HasProp_004A3040(unsigned);
        virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
        virtual unsigned* GetClass_004A3040(unsigned);
    bool LoadPropProperties_004A3040(G14i_IProp_004A3040*, unsigned);
    bool CreateProp(unsigned id, G14i_IProp_004A3040** out);
};
#pragma code_seg(".text$004A3040")
bool G14i_Mgr_004A3040::CreateProp(unsigned id, G14i_IProp_004A3040** out)
{
    bool result = false;
    if (HasProp_004A3040(id))
    {
        unsigned clsid = 0x2977aa47;
        unsigned *pc = GetClass_004A3040(id);
        if (*pc)
            clsid = *pc;
        if (!G14i_GZCOM_004A3040()->GetClassObject(clsid, 0xe9793a65, out))
        {
            switch (clsid)
            {
            case 0x2977aa48:
                *out = new G14i_TD_004A3040;
                break;
            case 0x2977aa49:
                *out = new G14i_VE_004A3040;
                break;
            default:
                *out = new G14i_Prop_004A3040;
                break;
            }
            (*out)->AddRef();
        }
        (*out)->SetType(id);
        if (LoadPropProperties_004A3040(*out, id))
        {
            (*out)->AddRef();
            result = true;
        }
        (*out)->Release();
    }
    return result;
}
#pragma code_seg()
