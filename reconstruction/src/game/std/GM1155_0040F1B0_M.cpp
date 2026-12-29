//@@block 0040F1B0
void __fastcall FUN_0040f1b0(int *arg1, int _edx, int *arg2);
int FUN_0090cf54(...);
int FUN_0090cf63(...);
int FUN_009dd1d0(...);

#pragma code_seg(".text$0040F1B0")
void __fastcall FUN_0040f1b0(int *arg1, int _edx, unsigned n)
{
    if (n > 0xfffffffeu)
        FUN_009dd1d0("basic_string");
    unsigned sz = arg1[1] - arg1[0];
    n = *(n < sz ? &sz : &n) + 1;
    char *p;
    if (n != 0)
        p = (char *)FUN_0090cf54(n);
    else
        p = 0;
    char *s = (char *)arg1[0];
    int len = arg1[1] - (int)s;
    char *d = p;
    if (len > 0)
    {
        unsigned k = len;
        do
        {
            *d = *s++;
            ++d;
        }
        while (--k);
    }
    *d = 0;
    if (arg1[0] != 0)
        FUN_0090cf63(arg1[0]);
    arg1[0] = (int)p;
    arg1[1] = (int)d;
    arg1[2] = (int)(p + n);
}
#pragma code_seg()





