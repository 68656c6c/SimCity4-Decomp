struct G20Obj { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void SetName(const char *s); void F0090eac5(); };
struct G20Par { char unknown_0x00[0x188]; G20Obj o; void SetName(const char *s); };
#pragma code_seg(".text$004E7660")
void G20Par::SetName(const char *s)
{
	o.SetName(s);
	o.F0090eac5();
}
#pragma code_seg()
