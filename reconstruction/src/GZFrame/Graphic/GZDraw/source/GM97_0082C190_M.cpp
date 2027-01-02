struct G97C_0082C190_Sub_0082C190 { void F79dd60(G97C_0082C190_Sub_0082C190 *s, int a); };
struct G97C_0082C190_Tgt_0082C190 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void V6(G97C_0082C190_Sub_0082C190 *s); };
struct G97C_0082C190 { char pad_u1[0x28]; G97C_0082C190_Tgt_0082C190 *t; char q[0x34-0x2c]; G97C_0082C190_Sub_0082C190 sub; void ClipAbsolute(int a); };
#pragma code_seg(".text$0082C190")
void G97C_0082C190::ClipAbsolute(int a)
{
    G97C_0082C190_Sub_0082C190 *s = &sub;
    s->F79dd60(s, a);
    t->V6(s);
}
#pragma code_seg()
