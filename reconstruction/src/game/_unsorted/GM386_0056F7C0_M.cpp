struct N_0056F7C0 { void *Ctor(); };
struct S_0056F7C0 { void Set(void *p); void F(void *p); };
#pragma code_seg(".text$0056F7C0")
void S_0056F7C0::F(void *p)
{
    if (!p) {
        N_0056F7C0 *m = (N_0056F7C0 *)operator new(0xdc8);
        if (m) p = m->Ctor();
        else p = 0;
    }
    Set(p);
}
#pragma code_seg()
