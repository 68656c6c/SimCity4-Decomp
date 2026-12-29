// flags: vc6pp
// Miles Sound System: copies samples out of a ring buffer into a 32-bit mix
// buffer, wrapping the read position at the end of the ring.

typedef void (__cdecl *MssCopyFn)(int count, char *src, int *dst);
extern MssCopyFn gMssB52A80_00873440;                                  // 0xB52A80: 16-bit sample copier
void __cdecl MssLookup8to32_00873440(int count, char *src, int *dst); // 0x872320

// TODO(layout): only the fields this function reads are known
struct MssRing_00873440
{
    char pad_0x00[0x1c];
    char *buf;          // 0x1c
    unsigned pos;       // 0x20 read position
    unsigned start;     // 0x24 wrap target
    unsigned last;      // 0x28 last valid position
    int is16;           // 0x2c 16-bit samples
};

#pragma code_seg(".text$00873440")
int __cdecl MssRingRead_00873440(MssRing_00873440 *ring, int count, int unused, int *dst)
{
    int *out = dst;
    while (count > 0)
    {
        unsigned pos = ring->pos;
        int n = ring->last - pos + 1;
        if (count < n)
            n = count;
        if (ring->is16)
            gMssB52A80_00873440(n, ring->buf + pos * 2, out);
        else
            MssLookup8to32_00873440(n, ring->buf + pos, out);
        ring->pos += n;
        count -= n;
        out += n;
        if (ring->pos > ring->last)
            ring->pos = ring->start;
    }
    return 1;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.5
