//@@block 0070E320
typedef unsigned char u8;
typedef unsigned short u16;
struct Pt { short x, y; u8 a, b, p6, c; u16 lane; };
struct Reader { int d[6]; void FUN_006d64b0(void*); char FUN_006d6510(Pt*); };
struct Traffic {
    char pad_u1[0x58];
    char* cells;
    char pad_0x5c[0x130];
    int minX, minY, maxX, maxY;
    char pad_0x19c[0x608];
    int mode;
    char ConfirmRoute(void*);
};
#pragma code_seg(".text$0070E320")
char Traffic::ConfirmRoute(void* data)
{
    Reader r;
    Pt p;
    char flag = mode == 1;
    r.FUN_006d64b0(data);
    if (!r.FUN_006d6510(&p))
        return 0;
    {
        int x = p.x;
        int y = p.y;
        u16 lane = p.lane;
        if (x >= minX && y >= minY && x <= maxX && y <= maxY && (u8)lane != 0xff) {
            u8 a = p.a;
            char* cell = cells + ((x << 8) | y) * 0x2e;
            int i = 0;
            do {
                if (a == p.b) {
                    if (((u16*)cell)[a] & (1 << ((u8)lane + i * 4))) break;
                } else {
                    if ((u8)((u16)(((u16*)(cell + 0x12))[a] >> ((u8)lane << 2)) & 0xf) == p.b) break;
                }
                ++i;
            } while (i < 4);
            if (i == 4) return 0;
        }
    }
    while (r.FUN_006d6510(&p)) {
        int x = p.x;
        int y = p.y;
        u16 lane = p.lane;
        if (x >= minX && y >= minY && x <= maxX && y <= maxY && (u8)lane != 0xff) {
            char* cell = cells + ((x << 8) | y) * 0x2e;
            u8 a = p.a;
            u8 b = p.b;
            if (a == b) {
                if (!(((u16*)cell)[a] & (1 << ((u8)lane + (int)p.c * 4)))) {
                    u8 f = cell[0x2c];
                    if (!(f & 2)) {
                        if (!(f & 4)) return 0;
                        if (flag) return 0;
                    }
                }
            } else {
                if (flag) return 0;
                if ((((u16*)(cell + 0x12))[a] >> (*(u8*)&p.lane << 2) & 0xf) != b) return 0;
            }
        }
    }
    return 1;
}
#pragma code_seg()








