//@@block 0064A030
struct G306B1_0064A030_0064A030 { bool QI(unsigned id, void** out); };
struct G306B2_0064A030_0064A030 { bool QI(unsigned id, void** out); };
struct G306X_0064A030_0064A030 { virtual bool QI(unsigned id, void **out); };
struct cSC4PowerPoleOccupant_0064A030 {
    virtual void v0_0064A030();
    virtual void AddRef();
    char pad_0x4[0xbc - 4];
    G306X_0064A030_0064A030 *f_bc;
    bool QueryInterface(unsigned id, void** out);
};
#pragma code_seg(".text$0064A030")
bool cSC4PowerPoleOccupant_0064A030::QueryInterface(unsigned id, void** out)
{
    if (id == 0xa8c86142)
    {
        void** c_80 = out;
        *out = this;
        AddRef();
        return true;
    }
    else
    {
        if (id == 0x9c05c6a)
        {
            *out = this;
            AddRef();
            return true;
        }
        if (0x452294aa == id)
        {
            void** c_23 = out;
            *out = this ? (char*)this + 4 : 0;
            AddRef();
            return true;
        }
        if (id == 0x26a68448)
        {
            G306X_0064A030_0064A030 * c_315 = *(G306X_0064A030_0064A030 * *)&f_bc;
            if (c_315)
            {
                return c_315->QI(id, out);
            }
        }
        else
        {
            if (id == 0xa9764c8c)
            {
                *out = this;
                AddRef();
                return true;
            }
        }
        if (((G306B1_0064A030_0064A030*)((char*)this + 8))->QI(id, out))
        {
            return true;
        }
        void** c_214 = out;
        return ((G306B2_0064A030_0064A030*)((char*)this + 0x6c))->QI(id, c_214);
    }
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/game/cSC4PowerPoleOccupant/PRM_0064A030_MU.cpp
