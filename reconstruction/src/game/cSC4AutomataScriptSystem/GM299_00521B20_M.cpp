// d26 draft batch: element loops (placement copy-constructs: callee is thiscall on the destination)
struct d26T521470_00521B20 { void Ctor_521470(void *src); };
#pragma code_seg(".text$00521B20")
int d26X_00521B20(int a, int b, int c)
{
    int n = (b - a) / 0x7c;
    for (; n > 0; n--) {
        ((d26T521470_00521B20 *)c)->Ctor_521470((void *)a);
        a += 0x7c;
        c += 0x7c;
    }
    return c;
}
#pragma code_seg()
