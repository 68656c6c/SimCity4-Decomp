typedef unsigned int uint;
typedef int code();
typedef unsigned bool; typedef unsigned short wchar_t;
unsigned int * __fastcall FUN_00622a90(unsigned int *param_1);
uint FUN_0090cf54();
extern unsigned char PTR_FUN_00aa8338;

/* mac: cSC4NetworkPreview::SetVertexPositions (mac 004cae48, fp) */
#pragma code_seg(".text$00622A90")
unsigned int * __fastcall FUN_00622a90(unsigned int *param_1)
{
    {
        float *c_401;
        {
            float *c_643;
            unsigned char *puVar1;
            {
                {
                    unsigned char c_77;
                    {
                        {
                            {
                                {
                                    {
                                        {
                                            {
                                                {
                                                    {
                                                        {
                                                            c_77 = PTR_FUN_00aa8338;
                                                        }
                                                        c_643 = param_1;
                                                        c_401 = c_643;
                                                        *param_1 = &PTR_FUN_00aa8338;
                                                        {
                                                            float * c_1170 = param_1;
                                                            float * c_1139 = c_1170;
                                                            c_1139[1] = 0;
                                                        }
                                                        puVar1 = (unsigned char *)FUN_0090cf54(0x34);
                                                        param_1[2] = 0;
                                                        param_1[1] = puVar1;
                                                        *puVar1 = 0;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    *(unsigned int *)(param_1[1] + 4) = 0;
    *(unsigned int *)(param_1[1] + 8) = param_1[1];
    {
        *(unsigned int *)(param_1[1] + 0xc) = param_1[1];
    }
    return param_1;
}
#pragma code_seg()
