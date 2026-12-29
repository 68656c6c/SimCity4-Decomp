//@@block 00802CB0
void  FUN_00802cb0(int *arg1, int *arg2, int *arg3);
int FUN_00800ec0(...);

#pragma code_seg(".text$00802CB0")
struct EOS_CB0 { unsigned char *d; void deallocate(unsigned char *p, unsigned n); };
struct M_CB0 { int pad[2]; unsigned char *start; unsigned char *finish; EOS_CB0 eos; int pad2[6]; unsigned short cnt; };
void  FUN_00802cb0(M_CB0 **arg1, M_CB0 **arg2, M_CB0 **arg3)
{
    for (; arg1 != arg2; ++arg1)
    {
        if (arg3 != arg1)
        {
            M_CB0 *n = *arg3;
            M_CB0 *o = *arg1;
            if (n != o)
            {
                if (n != 0)
                {
                    n->cnt++;
                }
                *arg1 = n;
                if (o != 0)
                {
                    if (o->cnt > 1)
                    {
                        o->cnt--;
                    }
                    else
                    {
                        if (o->start != 0)
                        {
                            o->eos.deallocate(o->start, o->eos.d - o->start);
                        }
                        FUN_00800ec0(o,0x30);
                    }
                }
            }
        }
    }
}
#pragma code_seg()




