typedef unsigned int uint;
typedef long long longlong;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
unsigned int * __fastcall FUN_00621700(unsigned int *self, int _edx, int *param_2);
uint FUN_0090cf54();

/* mac: cSC4NetworkPreview::SetVertexPositions (mac 004cae48, fp) */
#pragma code_seg(".text$00621700")
unsigned int * __fastcall FUN_00621700(unsigned int *self, int _edx, int *param_2)
{
    unsigned char *puVar1;
    unsigned iVar2;
    unsigned char *puVar3;
    unsigned char *puVar4;
    iVar2 = (param_2[1] - *param_2) / 0xc;
    *self = 0;
    self[1] = 0;
    self[2] = 0;
    if (iVar2 != 0)
    {
        puVar3 = (unsigned char *)FUN_0090cf54(iVar2 * 0xc);
    }
    else
    {
        puVar3 = (unsigned char *)0x0;
    }
    *self = puVar3;
    self[1] = puVar3;
    self[2] = puVar3 + iVar2 * 0xc;
    puVar1 = (unsigned char *)param_2[1];
    for (puVar4 = (unsigned char *)*param_2; puVar4 != puVar1; puVar4 = puVar4 + 0xc)
    {
        if (puVar3 != (unsigned char *)0x0)
        {
            *puVar3 = *puVar4;
            *(unsigned int *)(puVar3 + 4) = *(unsigned int *)(puVar4 + 4);
            *(unsigned int *)(puVar3 + 8) = *(unsigned int *)(puVar4 + 8);
        }
        puVar3 = puVar3 + 0xc;
    }
    self[1] = puVar3;
    return self;
}
#pragma code_seg()
