//@@block 00619F70
struct G137E_00619F70 {
	virtual void s0();
	virtual void AddRef();
	virtual void Release();
	virtual void s3();
	virtual void s4();
	virtual void SetId(unsigned id);
	virtual void s6();
	virtual void s7();
	virtual void s8();
	virtual void s9();
	virtual void s10();
	virtual void Go(int z);
	virtual void s12();
	virtual void s13();
	virtual void s14();
	virtual void s15();
	virtual void s16();
	virtual void s17();
	virtual void s18();
	virtual void s19();
	virtual void s20();
	virtual void s21();
	virtual void s22();
	virtual void s23();
	virtual void s24();
	virtual void s25();
	virtual void s26();
	virtual void s27();
	virtual void s28();
	virtual void s29();
	virtual void s30();
	virtual void s31();
	virtual void s32();
	virtual void SetOwner(void* o);
};
struct G137Q_00619F70 {
	virtual void s0();
	virtual void s1();
	virtual void s2();
	virtual void s3();
	virtual void Post(G137E_00619F70* e, int z);
};

extern G137Q_00619F70* DAT_00b43ccc;
void* G137Alloc_009133DA(unsigned n);
struct G137X_00619F70 { G137E_00619F70* Ctor_009134D6(); };
struct G137N_00619F70 {
	virtual void s0();
	virtual void s1();
	virtual void s2();
	virtual void s3();
	virtual void s4();
	virtual void s5();
	virtual void s6();
	virtual void s7();
	virtual void s8();
	virtual void s9();
	virtual void s10();
	virtual void s11();
	virtual void s12();
	virtual void s13();
	virtual void s14();
	virtual void s15();
	virtual void s16();
	virtual void s17();
	virtual void s18();
	virtual void s19();
	virtual void s20();
	virtual void s21();
	virtual void s22();
	virtual void s23();
	virtual void s24();
	virtual void s25();
	virtual void s26();
	virtual void s27();
	virtual void s28();
	virtual void s29();
	virtual void s30();
	virtual void s31();
	virtual void s32();
	virtual void s33();
	virtual void s34();
	virtual void s35();
	virtual void s36();
	virtual void s37();
	virtual void s38();
	virtual void s39();
	virtual void s40();
	virtual void s41();
	virtual void s42();
	virtual void s43();
	virtual void s44();
	virtual void s45();
	virtual void s46();
	virtual void s47();
	virtual void s48();
	virtual void s49();
	virtual void s50();
	virtual void s51();
	virtual void s52();
	virtual void s53();
	virtual void s54();
	virtual void s55();
	virtual void s56();
	virtual void s57();
	virtual void Fn(int a, int b);
	char pad_0x4[0x13c - 4];
	unsigned flags;
	void Clear(unsigned f);
};
#pragma code_seg(".text$00619F70")
void G137N_00619F70::Clear(unsigned f)
{
	if ((f & 0x10000000) && (flags & 0x10000000)) {
		G137Q_00619F70* q = DAT_00b43ccc;
		G137X_00619F70* o = (G137X_00619F70*)G137Alloc_009133DA(0x2c);
		G137E_00619F70* e = o ? o->Ctor_009134D6() : 0;
		e->AddRef();
		e->SetId(0x89d3e9f3);
		e->SetOwner(this);
		e->Go(0);
		q->Post(e, 0);
		e->Release();
	}
	if (f & 0x4000) Fn(0, 0xff);
	flags &= ~f;
}
#pragma code_seg()







