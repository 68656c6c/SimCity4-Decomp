#include "cSTETerrain.h"
extern float DAT_00b0d688_00741CB0;
extern const float DAT_00ab3bdc_00741CB0;
__forceinline int FF_741C_00741CB0(float f) { float t = (f - 0.5f) + DAT_00ab3bdc_00741CB0; int i = *(int*)&t - 0x4B400000; int j = i + 1; if (f == (float)j) i = j; return i; }
#pragma code_seg(".text$00741CB0")
bool cSTETerrain::IsPointHidden(float x, float z) const
{
    unsigned int c_814;
    unsigned short c_653;
    int c_838;
    unsigned int c_10;
    float fz;
    unsigned int c_767;
    {
        int c_184;
        unsigned int c_104;
        unsigned c_304;
        {
            unsigned short c_358;
            {
                unsigned int c_310;
                {
                    unsigned int c_232;
                    {
                        int short fl;
                        {
                            unsigned int c_95;
                            {
                                float a_291;
                                {
                                    unsigned int iz;
                                    float fx;
                                    {
                                        a_291 = (DAT_00b0d688_00741CB0 * x);
                                        {
                                            unsigned int ix = FF_741C_00741CB0(a_291);
                                            {
                                                unsigned int c_528;
                                                c_528 = iz;
                                                c_104 = c_528;
                                                {
                                                    {
                                                        unsigned int c_719 = iz;
                                                        {
                                                            c_814 = iz;
                                                            unsigned int c_1161 = iz;
                                                            unsigned int c_1183 = iz;
                                                            iz = FF_741C_00741CB0((((((((((((DAT_00b0d688_00741CB0 * z))))))))))));
                                                        }
                                                    }
                                                    unsigned int c_446 = c_528;
                                                }
                                            }
                                            if (!(!(ix <= maxCellX == 0)))
                                            {
                                                {
                                                    unsigned int c_992;
                                                    c_992 = ix;
                                                    {
                                                        c_767 = c_992;
                                                        {
                                                            c_310 = c_767;
                                                            c_304 = c_767;
                                                        }
                                                    }
                                                    c_838 = c_992;
                                                }
                                                {
                                                    ix = maxCellX;
                                                }
                                            }
                                            if (0 == !(iz <= maxCellZ == 0))
                                            {
                                                {
                                                    unsigned int c_536;
                                                    c_536 = iz;
                                                }
                                                unsigned int c_1199 = iz;
                                                iz = maxCellZ;
                                            }
                                            {
                                                {
                                                    c_184 = ix;
                                                }
                                                c_95 = c_184;
                                                fx = x - (float)c_95 * 16.0f;
                                                {
                                                    c_232 = iz;
                                                    fz = z - (float)c_232 * 16.0f;
                                                    {
                                                        c_10 = c_232;
                                                        {
                                                            c_653 = fl;
                                                            fl = vertices[GetVertIndex(c_95, c_10)].flags;
                                                            unsigned short c_954;
                                                            c_954 = fl;
                                                            if (!(c_954 & 0x3000))
                                                            {
                                                                if (fx <= fz)
                                                                    return (c_954 >> 5) & 1;
                                                                return (c_954 >> 6) & 1;
                                                            }
                                                            if (fz + fx > 16.0f)
                                                                return (c_954 >> 6) & 1;
                                                            return (c_954 >> 5) & 1;
                                                            {
                                                                c_358 = c_954;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
#pragma code_seg()
