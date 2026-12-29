// Colour of a pixel from linear functions of x and y, one per channel in 8.24 fixed point.
struct cColorGradient_00A64340
{
    char pad_0x00[0x54];
    unsigned blue, green, red, alpha;       // at the origin
    int blueX, greenX, redX, alphaX;        // change per pixel in x
    int blueY, greenY, redY, alphaY;        // change per pixel in y
    unsigned ColorAt(int x, int y) const;
};
#pragma code_seg(".text$00A64340")
unsigned cColorGradient_00A64340::ColorAt(int x, int y) const
{
    return ((redX * x + redY * y + red) >> 8 & 0xff0000)
         + ((greenX * x + greenY * y + green) >> 16 & 0xff00)
         + ((blueX * x + blueY * y + blue) >> 24)
         + ((alphaX * x + alphaY * y + alpha) & 0xff000000);
}
#pragma code_seg()
