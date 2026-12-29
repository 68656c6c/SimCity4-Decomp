struct G19P { unsigned p0, f4, f8; };
struct cSC4ScriptServiceResourceFactory_005F4840 {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual bool v5();
  void Cb(); bool Init();
  int GZUIScriptLoadString(G19P* p, unsigned a);
};
int G19Cb(unsigned, unsigned, unsigned, unsigned);
#pragma code_seg(".text$005F4840")
int cSC4ScriptServiceResourceFactory_005F4840::GZUIScriptLoadString(G19P* p, unsigned a) { unsigned y = p->f8; unsigned x = p->f4; return G19Cb(a, x, y, 0); }
#pragma code_seg()
