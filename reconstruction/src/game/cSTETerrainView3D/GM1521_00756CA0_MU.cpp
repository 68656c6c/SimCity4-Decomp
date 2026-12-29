//@@block 00756CA0
struct G125N_00756CA0_00756CA0 { G125N_00756CA0_00756CA0 *next; int pad; int idx; };
struct G125Tex_00756CA0_00756CA0 { char Release(); };
extern char DAT_00b4c668_00756CA0[];
extern G125Tex_00756CA0_00756CA0 **DAT_00b4c670_00756CA0[5];
extern G125N_00756CA0_00756CA0 *DAT_00b4bcd8_00756CA0[];
extern int DAT_00b0d6fc_00756CA0;
#pragma code_seg(".text$00756CA0")
void G125F_00756CA0_00756CA0()
{
    for (int i = 0; i < 5; i++)
    {
        if (DAT_00b4c668_00756CA0[i])
        {
            G125N_00756CA0_00756CA0 *h = DAT_00b4bcd8_00756CA0[DAT_00b0d6fc_00756CA0];
            for (G125N_00756CA0_00756CA0 *n = h->next; n != h; n = n->next)
            {
                int k = n->idx;
                if (DAT_00b4c670_00756CA0[i][k])
                {
                    DAT_00b4c670_00756CA0[i][k]->Release();
                    DAT_00b4c670_00756CA0[i][k] = 0;
                }
            }
            DAT_00b4c668_00756CA0[i] = 0;
        }
    }
}
#pragma code_seg()



