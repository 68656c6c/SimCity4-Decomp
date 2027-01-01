#include <map>
typedef unsigned int uint32_t;
struct cIWinX_008B2380 { virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0;
	virtual uint32_t Release() = 0;       // 8
	virtual void w0c_008B2380() = 0; virtual void w10_008B2380() = 0; virtual void w14_008B2380() = 0; virtual void w18_008B2380() = 0;
	virtual void w1c_008B2380() = 0; virtual void w20_008B2380() = 0; virtual void w24_008B2380() = 0;
	virtual uint32_t GetID() = 0;         // 0x28
	virtual void w2c_008B2380() = 0; virtual void w30_008B2380() = 0;
	virtual int GetState() = 0;           // 0x34
};
struct cIMgrX_008B2380 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
	virtual void Closed(uint32_t id) = 0;                 // 0x1c
	virtual void Ask(uint32_t id, int a, int b) = 0;      // 0x20
};
struct sInfoX_008B2380
{
	cIWinX_008B2380 *win;
	char unknown_0x04[0x3c];
	int busy;      // 0x40
	int f44;
	bool done;     // 0x48
	~sInfoX_008B2380();     // 0x008B2250
};
struct cDbgWinOuter_008B2380
{
	bool Fn8B1E00(sInfoX_008B2380 *s);                       // 0x008B1E00
	void PostScriptChangeMessage(uint32_t id, uint32_t msg, int a);   // 0x008AEBC0
};
typedef std::map<uint32_t, sInfoX_008B2380 *> tInfoMap_008B2380;
struct cDbgWinX_008B2380
{
	char pad_0x0[0x24];
	int depth;         // 0x24
	char pad_0x28[8];
	cIMgrX_008B2380 *mgr;       // 0x30
	int p34;
	tInfoMap_008B2380 infos;    // 0x34
	sInfoX_008B2380 *cur;       // 0x44
	bool Fn8B2380(bool x);
};
#pragma code_seg(".text$008B2380")
bool cDbgWinX_008B2380::Fn8B2380(bool x)
{
	if (++depth == 1)
	{
		tInfoMap_008B2380::iterator it = infos.begin();
		while (it != infos.end())
		{
			sInfoX_008B2380 *s = it->second;
			if (s->busy <= 0 && s->done)
			{
				cIWinX_008B2380 *w = s->win;
				if (w->GetState() == 1 && !((cDbgWinOuter_008B2380 *)((char *)this - 4))->Fn8B1E00(s))
				{
					cur = s;
					cIMgrX_008B2380 *m = mgr;
					m->Ask(w->GetID(), 0, 0);
					cur = 0;
				}
				int st = w->GetState();
				if (st != 1)
				{
					((cDbgWinOuter_008B2380 *)((char *)this - 4))->PostScriptChangeMessage(s->win->GetID(), 0xcba990d3, 0);
					if (st == 0)
					{
						cIMgrX_008B2380 *m = mgr;
						m->Closed(w->GetID());
					}
					if (s->win)
					{
						cIWinX_008B2380 *t = s->win;
						s->win = 0;
						t->Release();
					}
					delete s;
					infos.erase(it++);
					continue;
				}
			}
			++it;
		}
	}
	--depth;
	return true;
}
// @place 008AFCF0 ??E?$_Rb_tree_iterator@U?$pair@$$CBIPAUsInfoX_008B2380@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBIPAUsInfoX_008B2380@@@_STL@@@2@@_STL@@QAE?AU01@H@Z
