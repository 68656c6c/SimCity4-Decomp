#include <vector>
struct G_0045F050_0045F050 { char unknown_0x00[0x38]; std::vector<std::vector<float> > rows; float GetAverageValueInTractRect(int x, int y, int w, int h); };
#pragma code_seg(".text$0045F050")
float G_0045F050_0045F050::GetAverageValueInTractRect(int x, int y, int w, int h)
{
    __int64 sum = 0;
    int x1 = x + w, y1 = y + h;
    for (int i = x; i < x1; i++)
        for (int j = y; j < y1; j++)
            sum += (__int64)rows[i][j];
    return (float)((double)sum / (double)(w * h));
}
#pragma code_seg()
