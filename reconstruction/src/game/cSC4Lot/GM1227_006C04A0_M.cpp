typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
extern unsigned char DAT_00b0d2b0;
extern unsigned char DAT_00b0d2d4;
extern unsigned char DAT_00b0d2d8;
extern unsigned char DAT_00b0d3b0;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43d0c;
extern unsigned char DAT_00b43d14;
extern unsigned char DAT_00b43d5c;
extern unsigned char DAT_00b43d68;
extern unsigned char DAT_00b43da8;
extern unsigned char PTR_FUN_00a87fa8;
extern unsigned char PTR_FUN_00a87fc0;
extern unsigned char PTR_FUN_00a8806c;
extern unsigned char PTR_FUN_00a88084;
extern unsigned char PTR_FUN_00ab1648;
extern unsigned char PTR_FUN_00ab1660;
extern unsigned char PTR_FUN_00ab1670;
extern unsigned char PTR_FUN_00ab1818;
extern unsigned char PTR_FUN_00ab1830;
extern unsigned char PTR_FUN_00ab1860;
extern unsigned char PTR_FUN_00ab18c4;
extern unsigned char PTR_FUN_00ab18dc;
extern unsigned char PTR_FUN_00ab1914;
extern unsigned char PTR_FUN_00ab1930;
extern unsigned char PTR_FUN_00ab1994;
extern unsigned char PTR_FUN_00ab19b0;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_PTR_00ab16bc;
extern unsigned char PTR_PTR_00ab16e8;
extern unsigned char PTR_PTR_00ab1800;

#include <map>
#include <vector>
typedef std::map<unsigned int, short> PopMap_6c0;
typedef std::vector<PopMap_6c0> PopVec_6c0;
class cSC4Lot_006C04A0
{
public:
  short GetPopulation(uint type);

  char unknown_0x00[0x54];
  PopVec_6c0 populations;
};

#pragma code_seg(".text$006C04A0")
short cSC4Lot_006C04A0::GetPopulation(uint type)
{
    PopVec_6c0& v = populations;
    short loc_4 = 0;
    for (PopVec_6c0::iterator it = v.begin(); it != v.end(); ++it)
    {
        PopMap_6c0::iterator f = it->find(type);
        if (f != it->end())
        {
            loc_4 = loc_4 + f->second;
        }
    }
    return loc_4;
}
#pragma code_seg()




