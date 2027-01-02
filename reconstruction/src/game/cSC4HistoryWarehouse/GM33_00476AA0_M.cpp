struct G33A { int a[7]; unsigned cnt; void F476900(); int Release(); };
#pragma code_seg(".text$00476AA0")
int G33A::Release()
{
    if (cnt > 1) { return --cnt; }
    F476900();
    operator delete(this);
    return 0;
}
#pragma code_seg()
