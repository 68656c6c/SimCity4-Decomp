//@@block 0057BAF0
struct Sub2 { virtual void s0(); virtual void s1(); virtual void Rel2(); virtual void Do3(); };
struct W { virtual void v0(); virtual void Done(); int f4; Sub2 sub; W *Ctor_0057ad90(); };
struct Q { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual Sub2 *Get(); };
struct N { N *next; };
struct O {
	char pad_u1[0xc]; N *head; char q[0x1c-0x10]; Q g;
	void Pre_00577460();
	bool Run();
};
void *Alloc_005e55e0(int n);
#pragma code_seg(".text$0057BAF0")
bool O::Run()
{
	Sub2 *s;
	Pre_00577460();
	if (head->next == head) {
		void *m = Alloc_005e55e0(0x100);
		W *w = m ? ((W *)m)->Ctor_0057ad90() : 0;
		Sub2 *t = &w->sub;
		t->Do3();
		w->Done();
		s = t;
	} else {
		s = g.Get();
	}
	if (s) {
		s->Do3();
		s->Rel2();
	}
	return true;
}
#pragma code_seg()




