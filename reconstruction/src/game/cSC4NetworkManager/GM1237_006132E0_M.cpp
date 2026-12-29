//@@block 006132E0
void  FUN_006132e0(int arg1, int arg2);

struct Less_006132E0 { Less_006132E0() {} };
unsigned Intro_00612E00(int *a, int *b, int *z, int depth, Less_006132E0 t);
void Fin_0048A460(int *a, int *b, Less_006132E0 t);
#pragma code_seg(".text$006132E0")
void  FUN_006132e0(int *a, int *b)
{
    if (a != b)
    {
        int n = (int)(b - a);
        int k = 0;
        if (n != 1)
        {
            do
            {
                n >>= 1;
                k++;
            }
            while (n != 1);
        }
        Intro_00612E00(a, b, 0, k * 2, Less_006132E0());
        Fin_0048A460(a, b, Less_006132E0());
    }
}






























































































