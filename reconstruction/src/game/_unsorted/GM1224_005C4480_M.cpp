//@@block 005C4480
struct G234Pt_005C4480 { int x, y; G234Pt_005C4480() {} G234Pt_005C4480(int ax, int ay) : x(ax), y(ay) {} };
struct G234O_005C4480 { virtual void vfn_0x0(); virtual void AddRef(); virtual void Release(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void Send(int a, void* b, int c, int d); };
struct G234L_005C4480 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void Post(G234O_005C4480* o); };
struct G234W_005C4480 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void* Hwnd(); };
struct G234Q_005C4480 { virtual bool Query(unsigned id, void* out); };
struct G234S_005C4480 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void Get(unsigned a, unsigned b, void* out); };
struct G234T_005C4480 { void* p; void Dtor_005C3EE0(); };
struct G234Pool_005C4480 { G234Pool_005C4480* next; };
struct G234Grow_005C4480 { void Grow_005A61B0(); };
struct G234Msg_005C4480 { G234O_005C4480* Ctor_00989B60(); };
extern G234Pool_005C4480* DAT_00b17ac8; extern char DAT_00b17abc[];
G234S_005C4480* __cdecl G234_Svc_008793EC();
extern int (__stdcall *DAT_00a80518)(void*, void*);
extern int (__stdcall *DAT_00a8051c)(int, int);
struct G234_005C4480 {
	char pad_0xad0[0x24]; G234L_005C4480* f24; char pad_0xad1[0x15]; void* f40;
	void Do(int px, int py);
};
#pragma code_seg(".text$005C4480")
void G234_005C4480::Do(int px, int py)
{
    if (f40)
    {
        if (!DAT_00b17ac8)
        {
            ((G234Grow_005C4480*)DAT_00b17abc)->Grow_005A61B0();
        }
        G234Pool_005C4480* h = DAT_00b17ac8;
        DAT_00b17ac8 = h->next;
        G234O_005C4480* o = ((G234Msg_005C4480*)h)->Ctor_00989B60();
        if (o != 0)
        {
            o->AddRef();
        }
        o->Send(0xd, &G234Pt_005C4480(px, py), 0, 0);
        f24->Post(o);
        o->Release();
    }
    else
    {
        G234T_005C4480 t;
        t.p = 0;
        G234S_005C4480* s = G234_Svc_008793EC();
        if (s)
        {
            s->Get(0xa3460deb, 0x66b217a1, &t);
        }
        G234Q_005C4480* q = (G234Q_005C4480*)(t.p);
        G234W_005C4480* w = 0;
        if (q->Query(0xe46397db, &w))
        {
            G234Pt_005C4480 pt;
            pt.x = px;
            pt.y = py;
            void* a_25 = w->Hwnd();
            DAT_00a80518(a_25, &pt);
            DAT_00a8051c(pt.x, pt.y);
        }
        if (w)
        {
            ((G234O_005C4480*)w)->Release();
        }
        t.Dtor_005C3EE0();
    }
}
#pragma code_seg()




