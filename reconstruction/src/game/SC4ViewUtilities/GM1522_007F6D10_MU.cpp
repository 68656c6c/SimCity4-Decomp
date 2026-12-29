//@@block 007F6D10
typedef unsigned int uint;
typedef unsigned int undefined4;
void  FUN_007f6d10_007F6D10(undefined4 *arg1, uint arg2);

#pragma code_seg(".text$007F6D10")
struct V3_7F6D10_007F6D10 { float x, y, z; };
void FUN_007f6d10_007F6D10(V3_7F6D10_007F6D10 *v, int edge)
{
    v->y = 0.0f;
    switch (edge % 4)
    {
    case 0: v->x = 0.0f; v->z = -1.0f; break;
    case 1: v->x = 1.0f; v->z = 0.0f; break;
    case 2: v->x = 0.0f; v->z = 1.0f; break;
    case 3: v->x = -1.0f; v->z = 0.0f; break;
    }
}
#pragma code_seg()




