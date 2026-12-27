extern float DAT_00b0d5dc_00745DE0;      // maximum altitude (200.0)
extern float DAT_00b0d5e0_00745DE0;      // minimum altitude (5.0)
extern float DAT_00b4bcf4_00745DE0;      // talus threshold, cross directions
extern float DAT_00b4bcf0_00745DE0;      // talus threshold, diagonal directions

struct tBrushContext_00745DE0 {
    char pad_0x0[0x14];
    unsigned char value;        // 0x14
    char pad_0x15[3];
    float strength;             // 0x18
};

struct cSTEVertex_00745DE0 {
    float altitude;             // 0x00
    char pad_0x4[0x22 - 4];
    unsigned short flags;       // 0x22 (8: touches a cliff, 0x800: flipped triangulation, 0x4000: altitude locked)
};

struct cSTEWaterVertex_00745DE0 {
    float depth;
    char pad_0x4[0x24 - 4];
};

struct cSTEWater_00745DE0 {
    char pad_0x0[0x18];
    cSTEWaterVertex_00745DE0 *vertices;  // 0x18
};

class cSTETerrain_00745DE0 {
public:
    bool BrushFnSmoothen(int index, const tBrushContext_00745DE0 &context);

    // the same two helpers as in matched 0x00746440
    void LowerVertex_00745DE0(int index, float amount)
    {
        if (!(vertices_[index].flags & 0x4000)) {
            cSTEVertex_00745DE0 &v = vertices_[index];
            cSTEWaterVertex_00745DE0 &water = water_->vertices[index];
            v.altitude -= amount;
            if (v.altitude < DAT_00b0d5e0_00745DE0)
                v.altitude = DAT_00b0d5e0_00745DE0;
            water.depth = seaLevel_ - v.altitude;
        }
    }
    void RaiseVertex_00745DE0(int index, float amount)
    {
        if (!(vertices_[index].flags & 0x4000)) {
            cSTEVertex_00745DE0 &v = vertices_[index];
            cSTEWaterVertex_00745DE0 &water = water_->vertices[index];
            v.altitude += amount;
            if (v.altitude > DAT_00b0d5dc_00745DE0)
                v.altitude = DAT_00b0d5dc_00745DE0;
            water.depth = seaLevel_ - v.altitude;
        }
    }
    // codegen-only: __forceinline, the original expands it eight times (plain form tested: worse)
    __forceinline bool Relax_00745DE0(int index, int other, float threshold, float scale)
    {
        float difference = vertices_[index].altitude - vertices_[other].altitude - threshold;
        if (difference > 0.0f) {
            float amount = difference * scale;
            LowerVertex_00745DE0(index, amount);
            RaiseVertex_00745DE0(other, amount);
            return true;
        }
        return false;
    }

    unsigned char GetNeighbors_00745DE0(int x, int z)
    {
        unsigned char neighbors = 0xff;
        if (x < 1)
            neighbors = 0x7c;
        if (x >= cellsX_)
            neighbors &= 0xc7;
        if (z < 1)
            neighbors &= 0xf1;
        if (z >= cellsZ_)
            neighbors &= 0x1f;
        return neighbors;
    }

    char pad_0x0[0x24];
    cSTEWater_00745DE0 *water_;              // 0x24
    unsigned int cellsX_;           // 0x28
    unsigned int cellsZ_;           // 0x2c
    char pad_0x30[8];
    unsigned int vertsX_;           // 0x38
    char pad_0x3c[0x6c - 0x3c];
    cSTEVertex_00745DE0 *vertices_;          // 0x6c
    char pad_0x70[0x7c - 0x70];
    float seaLevel_;                // 0x7c
    char pad_0x80[4];
    int neighbourOffsets_[8];       // 0x84
};

#pragma code_seg(".text$00745DE0")
bool cSTETerrain_00745DE0::BrushFnSmoothen(int index, const tBrushContext_00745DE0 &context)
{
    if (!context.value)
        return false;
    bool changed = false;
    // codegen-only: the brackets; without them rel is 0.019, and no matched sibling shows this spelling
    float scale = (context.value * context.strength) / 256.0f;
    int x = index % vertsX_;
    int z = index / vertsX_;
    unsigned char mask = GetNeighbors_00745DE0(x, z);
    if ((mask & 0x01) && Relax_00745DE0(index, neighbourOffsets_[0] + index, DAT_00b4bcf4_00745DE0, scale))
        changed = true;
    if ((mask & 0x02) && Relax_00745DE0(index, neighbourOffsets_[1] + index, DAT_00b4bcf0_00745DE0, scale))
        changed = true;
    if ((mask & 0x04) && Relax_00745DE0(index, neighbourOffsets_[2] + index, DAT_00b4bcf4_00745DE0, scale))
        changed = true;
    if ((mask & 0x08) && Relax_00745DE0(index, neighbourOffsets_[3] + index, DAT_00b4bcf0_00745DE0, scale))
        changed = true;
    if ((mask & 0x10) && Relax_00745DE0(index, neighbourOffsets_[4] + index, DAT_00b4bcf4_00745DE0, scale))
        changed = true;
    if ((mask & 0x20) && Relax_00745DE0(index, neighbourOffsets_[5] + index, DAT_00b4bcf0_00745DE0, scale))
        changed = true;
    if ((mask & 0x40) && Relax_00745DE0(index, neighbourOffsets_[6] + index, DAT_00b4bcf4_00745DE0, scale))
        changed = true;
    if ((mask & 0x80) && Relax_00745DE0(index, neighbourOffsets_[7] + index, DAT_00b4bcf0_00745DE0, scale))
        changed = true;
    return changed;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
