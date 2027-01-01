// flags: o1
#include <stddef.h>
#include <string.h>
#include "sc4_asm.h"
#pragma intrinsic(memcpy)
struct MpegDecoder {
    char pad_0x00[0x2498];
    int frameBytes;
    char pad_0x249c[8];
    const unsigned char* data;
    int position, nextFrame;
    char pad_0x24b0[0x4a3c - 0x24b0];
    unsigned long savedHeader;
    int ParseHeader(unsigned long header);
    int ReadHeader();
};
typedef char CheckHeader[offsetof(MpegDecoder, savedHeader) == 0x4a3c ? 1 : -1];
#pragma code_seg(".text$00A669CD")
int MpegDecoder::ReadHeader()
{
    position = nextFrame;
    unsigned long header;
    if (!data) {
        header = savedHeader;
    } else {
        memcpy(&header, data + (position >> 3), sizeof(header));
        header = RZSwap32Result(header);
    }
    if (ParseHeader(header) == -1)
        return -1;
    position += 32;
    nextFrame = position + frameBytes * 8;
    return 0;
}
