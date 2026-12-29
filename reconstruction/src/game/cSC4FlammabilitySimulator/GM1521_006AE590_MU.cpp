//@@block 006AE590

#include <list>
struct Grid6A_006AE590 {
    virtual void g0_006AE590();
    virtual void g1_006AE590();
    virtual void g2_006AE590();
    virtual void g3_006AE590();
    virtual void g4_006AE590();
    virtual void g5_006AE590();
    virtual void g6_006AE590();
    virtual void g7_006AE590();
    virtual void g8_006AE590();
    virtual void g9_006AE590();
    virtual int CellSize();
    virtual void g11_006AE590();
    virtual void g12_006AE590();
    virtual void g13_006AE590();
    virtual void g14_006AE590();
    virtual void g15_006AE590();
    virtual void g16_006AE590();
    virtual void g17_006AE590();
    virtual void g18_006AE590();
    virtual void g19_006AE590();
    virtual void g20_006AE590();
    virtual void g21_006AE590();
    virtual unsigned char GetValue(int x, int z);
};
struct Hot6A_006AE590 { int x, z, level; };
struct Flam6A_006AE590 {
    char pad_0xad[0x58];
    Grid6A_006AE590 *grid;
    char pad_0x5c[0x7c - 0x5c];
    std::list<Hot6A_006AE590> hotspots;
    bool GetFlammabilityHotspot(unsigned char *outLevel, int *outX, int *outZ);
};
#pragma code_seg(".text$006AE590")
bool Flam6A_006AE590::GetFlammabilityHotspot(unsigned char *outLevel, int *outX, int *outZ)
{
    int best = 0;
    unsigned char v = 0;
    int x, z;
    for (std::list<Hot6A_006AE590>::iterator it = hotspots.begin(); it != hotspots.end(); ++it)
    {
        if ((*it).level > best)
        {
            x = (*it).x;
            z = (*it).z;
            best = (*it).level;
            v = grid->GetValue(x, z);
        }
    }
    if (v > 0)
    {
        if (outLevel)
            *outLevel = v;
        if (outX)
            *outX = grid->CellSize() * x;
        if (outZ)
            *outZ = grid->CellSize() * z;
        return true;
    }
    return false;
}
#pragma code_seg()


