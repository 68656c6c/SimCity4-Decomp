typedef unsigned int uint;
typedef int code();
typedef int bool; typedef unsigned short wchar_t; typedef unsigned int size_t;
void  FUN_007062d0(unsigned int *param_1, unsigned int *param_2, code *param_3);
uint FUN_00704810();

#pragma code_seg(".text$007062D0")
void  FUN_007062d0(unsigned int *param_1, unsigned int *param_2, code *param_3)
{
    unsigned int uVar1;
    char cVar2;
    unsigned int *puVar3;
    size_t _Size;
    if ((param_1 != param_2))
    {
        if ((puVar3 = param_1 + 1, puVar3 != param_2))
        {
            _Size = (int)puVar3 - (int)param_1;
            do
            {
                uVar1 = *puVar3;
                cVar2 = (*param_3)(uVar1,*param_1);
                if (cVar2 != '\0')
                {
                    if (0 < (int)_Size)
                    {
                        _memmove((void *)((int)puVar3 + (4 - _Size)),param_1,_Size);
                    }
                    *param_1 = uVar1;
                }
                else
                {
                    FUN_00704810(puVar3,uVar1,param_3);
                }
                puVar3 = puVar3 + 1;
                _Size = _Size + 4;
            }
            while (puVar3 != param_2);
        }
    }
    return;
}
#pragma code_seg()
