#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Terrain_004BFB30 {
    V64 V16 V4 V4 V4 V1 V1 V1
    virtual void f95(float x, float z, int* cx, int* cz);
    V1
    virtual void f97(int cx, int cz, float* px, float* pz);
};
struct Occ_004BFB30 {
    V4 V4 V4
    virtual unsigned int f12();
    V4 V1 V1   V1 V1 V1
    virtual char f22(int o);
    V4 V4 V4 V1 V1 V1
    virtual unsigned int f38(int o);
};
struct Occs_004BFB30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual Occ_004BFB30* f8(int x, int z, int kind, int n);
};
extern Terrain_004BFB30* DAT_00b43cec_004BFB30;
extern Occs_004BFB30* DAT_00b43d54_004BFB30;
extern int DAT_00a90650_004BFB30[];
struct PlaceLot_004BFB30 {
    char FUN_004bf6b0_004BFB30(int* rect, int n, int orient);
    char PickTollBoothLotAndOrientation(int* id, int* kind, float* pos, int* rect);
};
#pragma code_seg(".text$004BFB30")
char PlaceLot_004BFB30::PickTollBoothLotAndOrientation(int* id, int* kind, float* pos, int* rect)
{
    int cx, cz, orient;
    char hit[4];
    char flag[4];
    *id = 0xebf9a440;
    *kind = 2;
    DAT_00b43cec_004BFB30->f95(pos[0], pos[2], &cx, &cz);
    DAT_00b43cec_004BFB30->f97(cx, cz, &pos[0], &pos[2]);
    rect[0] = cx;
    rect[1] = cz;
    rect[2] = cx;
    rect[3] = cz + 1;
    pos[2] += 8.0f;
    Occ_004BFB30* o = DAT_00b43d54_004BFB30->f8(cx, cz, 0x1045, 1);
    if (!o)
    {
        goto fail;
    }
    if (o->f22(0))
    {
        orient = 0;
    }
    else
    {
        if (o->f22(2))
        {
            orient = 2;
        }
        else
        {
            if (o->f22(6))
            {
                orient = 6;
            }
            else
            {
                if (o->f22(0xc))
                {
                    orient = 0xc;
                }
                else
                {
                    goto fail;
                }
            }
        }
    }
    {
        unsigned int mask = o->f12() & 0x1f4f;
        if (mask != (mask & (1 << orient)))
        {
            goto fail;
        }
    }
    {
        unsigned int conn = o->f38(orient);
        int n = 0;
        int i = 0;
        do
        {
            unsigned int c = conn & 3;
            if (c == 1)
            {
                goto fail;
            }
            if (c == 3)
            {
                goto fail;
            }
            char h = c == 2;
            hit[i] = h;
            if (h)
            {
                ++n;
            }
            flag[i] = (char)(conn >> 2) & 1;
            conn >>= 8;
            ++i;
        }
        while (i < 4);
        if (n != 2)
        {
            goto fail;
        }
    }
    switch (orient)
    {
        case 0:
        case 3:
        if (hit[0] && hit[2])
        {
            *kind = 1;
            *id = DAT_00a90650_004BFB30[orient];
            rect[0] = cx;
            rect[1] = cz;
            rect[2] = cx + 1;
            rect[3] = cz;
            pos[0] += 8.0f;
            pos[2] -= 8.0f;
            return FUN_004bf6b0_004BFB30(rect, 2, orient);
        }
        if (!hit[1] || !hit[3])
        {
            goto fail;
        }
        *kind = 2;
        *id = DAT_00a90650_004BFB30[orient];
        rect[0] = cx;
        rect[1] = cz;
        rect[2] = cx;
        rect[3] = cz + 1;
        return FUN_004bf6b0_004BFB30(rect, 2, orient);
        case 2:
        case 6:
        case 0xc:
        if (hit[0])
        {
            if (hit[2])
            {
                *kind = 1;
                if (flag[1] != 0)
                {
                    rect[0] = cx;
                    rect[1] = cz - 1;
                    rect[3] = cz;
                    rect[2] = cx + 1;
                    pos[0] += 8.0f;
                    pos[2] -= 16.0f;
                }
                else
                {
                    rect[0] = cx;
                    rect[1] = cz;
                    rect[2] = cx + 1;
                    rect[3] = cz + 1;
                    pos[0] += 8.0f;
                }
                *id = DAT_00a90650_004BFB30[orient];
                return FUN_004bf6b0_004BFB30(rect, 2, orient);
            }
        }
        if (!hit[1] || !hit[3])
        {
            goto fail;
        }
        *kind = 2;
        if (flag[0])
        {
            rect[0] = cx - 1;
            rect[1] = cz;
            rect[2] = cx;
            rect[3] = cz + 1;
            pos[0] -= 8.0f;
        }
        else
        {
            rect[0] = cx;
            rect[1] = cz;
            rect[2] = cx + 1;
            rect[3] = cz + 1;
            pos[0] += 8.0f;
            pos[2] -= 16.0f;
        }
        *id = DAT_00a90650_004BFB30[orient];
        return FUN_004bf6b0_004BFB30(rect, 2, orient);
    }
    fail:
    return 0;
}
#pragma code_seg()


