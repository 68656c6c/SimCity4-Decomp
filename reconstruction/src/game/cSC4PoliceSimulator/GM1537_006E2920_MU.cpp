struct PlMsg_006E2920 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned GetType();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual unsigned GetA();
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual unsigned GetB();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void vfn_0x7c();
    virtual struct PlUnk_006E2920 *GetObj(); };
struct PlUnk_006E2920 { virtual bool QueryInterface(unsigned iid, void **out); };
struct PlOcc_006E2920 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void GetCell(int *x, int *z); };
struct PlGrid_006E2920 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual unsigned char Get(int x, int z); };
struct PlD0_006E2920 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual unsigned GetId(); };
struct PlA_006E2920 { virtual void vfn_0x00(); int a4; };
struct PlTarget_006E2920 { virtual bool DoMessage(PlMsg_006E2920 *msg); };
struct PlProt_006E2920 : PlA_006E2920, PlTarget_006E2920
{
    bool DoMessage(PlMsg_006E2920 *msg);
};
struct PlStation_006E2920;
struct cSC4PoliceSimulator_006E2920 : PlProt_006E2920
{
    char pad_0xc[0x80 - 0x0c];
    PlGrid_006E2920 *grid;
    char pad_0x84[0xd0 - 0x84];
    PlD0_006E2920 *d0;
    char pad_0xd4[0xec - 0xd4];
    int highCrime;
    int total;
    int lowCrime;
    char pad_0xf8[0x144 - 0xf8];
    int threshold;
    bool DoMessage(PlMsg_006E2920 *msg);
    void ReadSimulatorTunableValues_006E2920();
    PlStation_006E2920 *GetNearestStation_006E2920(int x, int z);
    void UpdatePoliceStationCrimeStats_006E2920(PlStation_006E2920 *st, int high);
    void F006e1240_006E2920();
};
#pragma code_seg(".text$006E2920")
bool cSC4PoliceSimulator_006E2920::DoMessage(PlMsg_006E2920 *msg)
{
    PlProt_006E2920::DoMessage(msg);
    switch (msg->GetType())
    {
    case 0xc53d10aa:
    {
        unsigned a = msg->GetA();
        unsigned b = msg->GetB();
        if (a == 0xe7e2c2db && b == 0x28dfcf89)
            ReadSimulatorTunableValues_006E2920();
        break;
    }
    case 0x0a159d95:
    {
        PlUnk_006E2920 *u = msg->GetObj();
        PlOcc_006E2920 *occ = 0;
        u->QueryInterface(0xe818fced, (void **)&occ);
        if (occ)
        {
            int x, z;
            occ->GetCell(&x, &z);
            unsigned char crime = grid->Get(x, z);
            PlStation_006E2920 *st = GetNearestStation_006E2920(x, z);
            if (crime > threshold)
            {
                highCrime++;
                if (st)
                    UpdatePoliceStationCrimeStats_006E2920(st, 1);
            }
            else
            {
                lowCrime++;
                if (st)
                    UpdatePoliceStationCrimeStats_006E2920(st, 0);
            }
            total++;
            if (occ)
                occ->Release();
        }
        break;
    }
    case 0x08dac3e7:
    {
        unsigned id = d0->GetId();
        if (msg->GetB() == id)
            F006e1240_006E2920();
        break;
    }
    }
    return true;
}
#pragma code_seg()

