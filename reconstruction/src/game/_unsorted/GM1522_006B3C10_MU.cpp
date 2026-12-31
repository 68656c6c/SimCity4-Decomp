typedef int code(...);
void  FUN_006b3c10_006B3C10(unsigned int *arg1, unsigned int arg2, unsigned int arg3, unsigned int arg4, code *arg5);

struct V6b5_006B55D0_006B3C10 { int a, b, c; };
#pragma code_seg(".text$006B3C10")
void __cdecl FUN_006b3c10_006B3C10(V6b5_006B55D0_006B3C10 *last, V6b5_006B55D0_006B3C10 val, char (__cdecl *comp)(V6b5_006B55D0_006B3C10 *, V6b5_006B55D0_006B3C10 *))
{
    V6b5_006B55D0_006B3C10 *next = last;
    --next;
    while (comp(&val, next)) {
        *last = *next;
        last = next;
        --next;
    }
    *last = val;
}
#pragma code_seg()




