//@@block 00802450
void  FUN_00802450_00802450(int *arg1, int *arg2, int *arg3);

struct OA_00802450_00802450 { char pad_0xad[0x2c]; short rc; };
struct OB_00802450_00802450 { char pad_0xad[0xc]; short rc; };
struct OC_00802450_00802450 { short rc; };
struct S_00802450_00802450 { OA_00802450_00802450 *a; OB_00802450_00802450 *b; OC_00802450_00802450 *c; };
#pragma code_seg(".text$00802450")
S_00802450_00802450 * __cdecl FUN_00802450_00802450(S_00802450_00802450 *f, S_00802450_00802450 *l, S_00802450_00802450 *d)
{
    for (; f != l; ++f, ++d) {
        if (d) {
            d->a = f->a; if (d->a) d->a->rc++;
            d->b = f->b; if (d->b) d->b->rc++;
            d->c = f->c; if (d->c) d->c->rc++;
        }
    }
    return d;
}
#pragma code_seg()




