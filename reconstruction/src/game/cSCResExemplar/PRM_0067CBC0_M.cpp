void __fastcall F975633(int* p);
void __fastcall F5ff100(int* p);
#pragma code_seg(".text$0067CBC0")
int* __fastcall F0067CBC0(int* p)
{
    int* q = p + 1;
    int* r = p + 7;
    p[0] = 0xaaeec0;
    F975633(q);
    int* c_40 = r;
    F5ff100(c_40);
    p[12] = 0;
    p[0] = 0xaaeff8;
    q[0] = 0xaaefc4;
    c_40[0] = 0xaaef60;
    p[13] = 0;
    p[14] = 0;
    p[15] = 0;
    return p;
}
#pragma code_seg()
