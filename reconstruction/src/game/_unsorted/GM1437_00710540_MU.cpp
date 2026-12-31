struct Vec71_00710540 { int* b; int* e; int* c; };
struct PH71_00710540;
struct O71_00710540 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual PH71_00710540* GetProps(); };
char FUN_005ff510_00710540(PH71_00710540*, unsigned, Vec71_00710540*);
void RZSTLFree(void *block);
#pragma code_seg(".text$00710540")
char __stdcall AreLotsConnected_00710540(O71_00710540* a, O71_00710540* b)
{
    Vec71_00710540 A, B;
    A.b = 0;
    A.e = 0;
    A.c = 0;
    B.b = 0;
    B.e = 0;
    B.c = 0;
    if (!FUN_005ff510_00710540((*(O71_00710540* *)&a)->GetProps(), 0x2a4f9c74, &A))
    {
        if (B.b)
        {
            RZSTLFree(B.b);
        }
        if (A.b)
        {
            RZSTLFree(A.b);
        }
        return 0;
    }
    if (!FUN_005ff510_00710540(b->GetProps(), 0x2a4f9c74, &B))
    {
        if (B.b)
        {
            RZSTLFree(B.b);
        }
        if (A.b)
        {
            RZSTLFree(A.b);
        }
        return 0;
    }
    int na = A.e - A.b;
    int nb = B.e - B.b;
    if (na != 0 && nb != 0)
    {
        for (int i = 0; i < na; i++)
        {
            int j = 0;
            while (j < nb)
            {
                if (A.b[i] == B.b[j])
                {
                    if (B.b)
                    {
                        RZSTLFree(B.b);
                    }
                    if (A.b)
                    {
                        RZSTLFree(A.b);
                    }
                    return 1;
                }
                j++;
            }
        }
        if (B.b)
        {
            RZSTLFree(B.b);
        }
        if (A.b)
        {
            RZSTLFree(A.b);
        }
        return 0;
    }
    if (B.b)
    {
        RZSTLFree(B.b);
    }
    if (A.b)
    {
        RZSTLFree(A.b);
    }
    return 0;
}
#pragma code_seg()
