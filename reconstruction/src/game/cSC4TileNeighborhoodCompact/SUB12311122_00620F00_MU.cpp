typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
struct cSC4TileNeighborhoodCompact_00620F00
{
    uint32_t bits;
    void Merge(const cSC4TileNeighborhoodCompact_00620F00 &other);
};
#pragma code_seg(".text$00620F00")
void cSC4TileNeighborhoodCompact_00620F00::Merge(const cSC4TileNeighborhoodCompact_00620F00 &other)
{
    uint32_t otherBits = other.bits;
    if (otherBits)
    {
        uint32_t merged = bits;
        for (int shift = 0, edge = 0; edge < 4; ++edge, shift += 8)
        {
            uint8_t ours = (uint8_t)(merged >> shift) & 7;
            uint8_t theirs = (uint8_t)(otherBits >> shift) & 7;
            // The reference makes cl keep the masked byte and widen it for the switch, as the original does; without it the switch
            // value is computed directly in 32 bits. The binary does not show what the original had.
            const uint8_t &kind = ours;
            switch (kind)
            {
            case 0:
                merged |= theirs << shift;
                break;
            case 1:
                if (theirs == 3)
                    merged = (merged ^ (1 << shift)) | (2 << shift);
                else if (theirs == 2)
                    merged = (merged ^ (1 << shift)) | (2 << shift);
                break;
            case 3:
                if (theirs == 1)
                    merged = (merged ^ (3 << shift)) | (2 << shift);
                else if (theirs == 2)
                    merged = (merged ^ (3 << shift)) | (2 << shift);
                break;
            }
        }
        bits = merged;
    }
}
#pragma code_seg()
