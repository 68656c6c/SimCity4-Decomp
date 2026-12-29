//@@block 004AA0E0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct G991_Stats_004AA0E0 { char pad_0xad[0x10]; double m10; double m18; };
struct G991_Map_004AA0E0 { G991_Stats_004AA0E0& operator[](const long&); };
struct G991_Msg_004AA0E0 {
    V4 V1 V1 V1 virtual void* GetCity(); virtual unsigned GetType(); V1 virtual int GetAmount();
    V16 V4 V4 V1 V1 V1 V1 virtual bool Has(int);
};
struct G991_RC_004AA0E0 { char pad_0xad[0x180]; G991_Map_004AA0E0 map; void Handle(G991_Msg_004AA0E0*); };
#pragma code_seg(".text$004AA0E0")
void G991_RC_004AA0E0::Handle(G991_Msg_004AA0E0* m)
{
    void* city = m->GetCity();
    if (!city)
        return;
    if (m->Has(0xbc))
        return;
    bool self = (this == city);
    double amt = m->GetAmount();
    switch (m->GetType())
    {
    case 0x4773ffe0:
        { long k = 1; G991_Stats_004AA0E0& s = map[k]; if (self) s.m10 += amt; else s.m18 += amt; }
        break;
    case 0x4773ffe1:
        { long k = 1; G991_Stats_004AA0E0& s = map[k]; if (self) s.m18 += amt; else s.m10 += amt; }
        break;
    case 0x4773ffe2:
        { long k = 2; G991_Stats_004AA0E0& s = map[k]; if (self) s.m10 += amt; else s.m18 += amt; }
        break;
    case 0x4773ffe3:
        { long k = 2; G991_Stats_004AA0E0& s = map[k]; if (self) s.m18 += amt; else s.m10 += amt; }
        break;
    case 0x4773ffe4:
        { long k = 3; G991_Stats_004AA0E0& s = map[k]; if (self) s.m10 += amt; else s.m18 += amt; }
        break;
    case 0x4773ffe5:
        { long k = 3; G991_Stats_004AA0E0& s = map[k]; if (self) s.m18 += amt; else s.m10 += amt; }
        break;
    }
}
#pragma code_seg()




