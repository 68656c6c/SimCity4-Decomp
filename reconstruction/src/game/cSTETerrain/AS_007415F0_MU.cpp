typedef unsigned int uint; typedef unsigned char byte; typedef unsigned short ushort;
typedef unsigned long long ulonglong_007415F0;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...); typedef double float10_007415F0;
extern unsigned char DAT_00ab3b80_007415F0;
extern unsigned char DAT_00ab3ba4_007415F0;
extern unsigned char DAT_00b0d58c_007415F0;
extern unsigned char DAT_00b0d5e0_007415F0;
extern unsigned char DAT_00b0d610_007415F0;
extern unsigned char DAT_00b0d698_007415F0;
extern unsigned char DAT_00b0d69c_007415F0;
extern unsigned char DAT_00b0d6a0_007415F0;
extern unsigned char DAT_00b0d6a4_007415F0;
extern unsigned char DAT_00b43ccc_007415F0;
extern unsigned char DAT_00b43ddc_007415F0;
extern unsigned char DAT_00b4bc20_007415F0;
extern unsigned char DAT_00b4bc5c_007415F0;
extern unsigned char DAT_00b4bc60_007415F0;
extern unsigned char DAT_00b4bc90_007415F0;
extern unsigned char DAT_00b4bc9c_007415F0;
extern unsigned char DAT_00b4c670_007415F0;

struct TerrainVertex
{
  float altitude;
  float normal[3];
  char unknown_0x10[0x14];
};

class cSTETerrain_007415F0
{
public:
  void GetCellCornerAltitudes(uint x, uint z, float *altitudes);

  char unknown_0x00[0x28];
  uint cellCountX;
  uint cellCountZ;
  char unknown_0x30[0x8];
  int vertexCountX;
  char unknown_0x3c[0x30];
  TerrainVertex *vertices;
};

#pragma code_seg(".text$007415F0")
void cSTETerrain_007415F0::GetCellCornerAltitudes(uint x, uint z, float *altitudes)
{
    int i1;
    uint cellX = x;
    cSTETerrain_007415F0 *terrain = this;
    if ((cellX < terrain->cellCountX) && (z < terrain->cellCountZ))
    {
        i1 = terrain->vertexCountX * z + cellX;
        *altitudes = terrain->vertices[i1].altitude;
        altitudes[1] = terrain->vertices[terrain->vertexCountX + i1].altitude;
        altitudes[2] = terrain->vertices[terrain->vertexCountX + 1 + i1].altitude;
        altitudes[3] = terrain->vertices[i1 + 1].altitude;
    }
}
#pragma code_seg()
