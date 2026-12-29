extern "C" void *memmove(void *, const void *, unsigned);
struct G97B_Rel_006F1080 { virtual void v0(); virtual void v1(); virtual void Release(); };
struct G97B_006F1080 { char pad_0xad[0xa04]; G97B_Rel_006F1080 **b; G97B_Rel_006F1080 **e; void RemovePropRequester(G97B_Rel_006F1080 *p); G97B_Rel_006F1080 **Er(G97B_Rel_006F1080 **it){ G97B_Rel_006F1080 **n = it+1; if (e != n) memmove(it, n, (char*)e-(char*)n); --e; return it;} };
extern "C" void *memmove(void *, const void *, unsigned);
#pragma code_seg(".text$006F1080")
void G97B_006F1080::RemovePropRequester(G97B_Rel_006F1080 *p)
{
    G97B_Rel_006F1080 **it = b;
    G97B_Rel_006F1080 ** c_213 = *(G97B_Rel_006F1080 ** volatile*)&e;
    if (it == c_213)
    {
        return;
    }
    do
    {
        if (*it == p)
        {
            G97B_Rel_006F1080 ** c_31 = it;
            Er(c_31);
            p->Release();
            return;
        }
        ++it;
    }
    while (it != c_213);
}
#pragma code_seg()
