struct S_0046FDD0 { char unknown_0x00[0x4c]; unsigned v; void F(int n); };
#pragma code_seg(".text$0046FDD0")
void S_0046FDD0::F(int n)
{
    if (n < 0)
    {
        unsigned cur = v;
        unsigned m = -n;
        v = cur > m ? n + cur : 0;
    }
    else
    {
        v += n;
    }
}
#pragma code_seg()
