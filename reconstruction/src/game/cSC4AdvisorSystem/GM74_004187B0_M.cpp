struct G74Q_Obj_004187B0 {
	virtual void vfn_0x0();
	virtual void AddRef();
	virtual void Release();
	G74Q_Obj_004187B0* Ctor_0041DB50();
	void Run_0041E320();
};
struct G74Q_Adv_004187B0 {
	char unknown_0x00[0x5c];
	G74Q_Obj_004187B0* p;
	void Fn();
};
#pragma code_seg(".text$004187B0")
void G74Q_Adv_004187B0::Fn()
{
	if (!p) {
		G74Q_Obj_004187B0* t = (G74Q_Obj_004187B0*)operator new(0x70);
		G74Q_Obj_004187B0* n = t ? t->Ctor_0041DB50() : 0;
		G74Q_Obj_004187B0* old = p;
		if (n != old) {
			if (n) n->AddRef();
			p = n;
			if (old) old->Release();
		}
		p->Run_0041E320();
	}
}
#pragma code_seg()
