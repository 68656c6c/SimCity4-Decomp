struct G18O { virtual void a(); virtual void b(); virtual void Rel(); };
struct G18Base { void Shutdown(); };
struct G18R : G18Base { int pad[0x3e]; G18O *o; void Shutdown(); };
#pragma code_seg(".text$007941F0")
void G18R::Shutdown()
{
  if (o) { o->Rel(); o = 0; }
  G18Base::Shutdown();
}
#pragma code_seg()
