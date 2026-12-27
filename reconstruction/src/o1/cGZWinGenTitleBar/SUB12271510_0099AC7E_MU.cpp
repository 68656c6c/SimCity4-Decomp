// flags: o1
// cGZWinGenTitleBar_0099AC7E::Init (Mac name): loads the 3-state title bar button image and
// slices it into the three button sprites at +0x110 / +0x118 / +0x114.
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

void RZSTLFree_0099AC7E(void *);   // 0x0090CF63

class IQI_0099AC7E
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};

// the image the buttons are cut from
class cIGZImage_0099AC7E : public IQI_0099AC7E
{
public:
	virtual bool Create(int bitsX, int bitsY, int width, int height);   // +0x0c
	virtual void vfn_0x10_0099AC7E();
	virtual void vfn_0x14_0099AC7E();
	virtual bool Lock(int mode);          // +0x18
	virtual void Unlock(int mode);        // +0x1c
	virtual void vfn_0x20_0099AC7E();
	virtual int GetWidth();               // +0x24
	virtual uint32_t GetHeight();         // +0x28
	virtual void vfn_0x2c_0099AC7E();
	virtual void vfn_0x30_0099AC7E();
	virtual void vfn_0x34_0099AC7E();
	virtual void vfn_0x38_0099AC7E();
	virtual void vfn_0x3c_0099AC7E();
	virtual void vfn_0x40_0099AC7E();
	virtual void vfn_0x44_0099AC7E();
	virtual void Fill(int colour, int flags);   // +0x48
};

// the service behind cImageSourcePtr_0099AC7E
class cIGZImageSource_0099AC7E : public IQI_0099AC7E
{
public:
	virtual void vfn_0x0c_0099AC7E();
	virtual void vfn_0x10_0099AC7E();
	virtual void *GetResource(uint32_t id);       // +0x14
	virtual void vfn_0x18_0099AC7E();
	virtual cIGZImage_0099AC7E *GetImage(uint32_t id);     // +0x1c
};

struct cPixelFormat_0099AC7E { int type, depth; };
class cIGZImageFactory_0099AC7E : public IQI_0099AC7E
{
public:
	virtual void CreateImage(cIGZImage_0099AC7E **out);    // +0x0c
	virtual void vfn_0x10_0099AC7E();
	virtual void vfn_0x14_0099AC7E();
	virtual void vfn_0x18_0099AC7E();
	virtual void vfn_0x1c_0099AC7E();
	virtual void vfn_0x20_0099AC7E();
	virtual cPixelFormat_0099AC7E *GetDefaultFormat(cPixelFormat_0099AC7E *format);   // +0x24, returns its argument
};

struct cImageSourcePtr_0099AC7E { cIGZImageSource_0099AC7E *p; cImageSourcePtr_0099AC7E(); ~cImageSourcePtr_0099AC7E(); };   // 0x007B2480 / 0x007B24B0
struct cImageFactoryPtr_0099AC7E { cIGZImageFactory_0099AC7E *p; cImageFactoryPtr_0099AC7E(); ~cImageFactoryPtr_0099AC7E(); };       // 0x00449560 / 0x004495C0

template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : p(0) {}
	~cRZAutoRefCount() { if (p) p->Release(); }
	cRZAutoRefCount &operator=(T *q)   // 0x005447B0
	{
		T *old = p;
		if (q != old)
		{
			if (q)
				q->AddRef();
			p = q;
			if (old)
				old->Release();
		}
		return *this;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }
	// codegen-only: __forceinline (tested plain: cl leaves calls); the binary expands it at all three uses
	__forceinline T **AsPPObj()   // releases the current object first
	{
		if (p)
		{
			p->Release();
			p = 0;
		}
		return &p;
	}

	T *p;
};

// TODO(layout): 0x14-byte string-like local (ctor 0x00578390), never used
struct cStringLocal_0099AC7E
{
	void *vt;
	char *buf;
	int pad_0x8[3];
	cStringLocal_0099AC7E();
	~cStringLocal_0099AC7E() { if (buf) RZSTLFree_0099AC7E(buf); }
};


struct cGZWinFlags_0099AC7E
{
	uint32_t b0 : 1;
	uint32_t b1 : 1;
	uint32_t b2 : 1;
	uint32_t pad3 : 5;
	uint32_t b8 : 1;
	uint32_t b9 : 1;
	uint32_t b10 : 1;
};

struct cRect_0099AC7E
{
	int left, top, right, bottom;
	cRect_0099AC7E(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
};


// the window behind a button sprite
struct cSpriteWinState_0099AC7E
{
	virtual void vfn_0x000_0099AC7E(); virtual void vfn_0x004_0099AC7E(); virtual void vfn_0x008_0099AC7E(); virtual void vfn_0x00c_0099AC7E();
	virtual void vfn_0x010_0099AC7E(); virtual void vfn_0x014_0099AC7E(); virtual void vfn_0x018_0099AC7E(); virtual void vfn_0x01c_0099AC7E();
	virtual void vfn_0x020_0099AC7E(); virtual void vfn_0x024_0099AC7E(); virtual void vfn_0x028_0099AC7E(); virtual void vfn_0x02c_0099AC7E();
	virtual void vfn_0x030_0099AC7E(); virtual void vfn_0x034_0099AC7E(); virtual void vfn_0x038_0099AC7E(); virtual void vfn_0x03c_0099AC7E();
	virtual void vfn_0x040_0099AC7E(); virtual void vfn_0x044_0099AC7E(); virtual void vfn_0x048_0099AC7E(); virtual void vfn_0x04c_0099AC7E();
	virtual void vfn_0x050_0099AC7E(); virtual void vfn_0x054_0099AC7E(); virtual void vfn_0x058_0099AC7E(); virtual void vfn_0x05c_0099AC7E();
	virtual void vfn_0x060_0099AC7E(); virtual void vfn_0x064_0099AC7E(); virtual void vfn_0x068_0099AC7E(); virtual void vfn_0x06c_0099AC7E();
	virtual void vfn_0x070_0099AC7E(); virtual void vfn_0x074_0099AC7E(); virtual void vfn_0x078_0099AC7E(); virtual void vfn_0x07c_0099AC7E();
	virtual void vfn_0x080_0099AC7E(); virtual void vfn_0x084_0099AC7E(); virtual void vfn_0x088_0099AC7E(); virtual void vfn_0x08c_0099AC7E();
	virtual void vfn_0x090_0099AC7E(); virtual void vfn_0x094_0099AC7E(); virtual void vfn_0x098_0099AC7E(); virtual void vfn_0x09c_0099AC7E();
	virtual void vfn_0x0a0_0099AC7E(); virtual void vfn_0x0a4_0099AC7E(); virtual void vfn_0x0a8_0099AC7E(); virtual void vfn_0x0ac_0099AC7E();
	virtual void vfn_0x0b0_0099AC7E(); virtual void vfn_0x0b4_0099AC7E(); virtual void vfn_0x0b8_0099AC7E(); virtual void vfn_0x0bc_0099AC7E();
	virtual void vfn_0x0c0_0099AC7E(); virtual void vfn_0x0c4_0099AC7E(); virtual void vfn_0x0c8_0099AC7E(); virtual void vfn_0x0cc_0099AC7E();
	virtual void vfn_0x0d0_0099AC7E(); virtual void vfn_0x0d4_0099AC7E(); virtual void vfn_0x0d8_0099AC7E(); virtual void vfn_0x0dc_0099AC7E();
	virtual void vfn_0x0e0_0099AC7E(); virtual void vfn_0x0e4_0099AC7E(); virtual void vfn_0x0e8_0099AC7E(); virtual void vfn_0x0ec_0099AC7E();
	virtual void vfn_0x0f0_0099AC7E(); virtual void vfn_0x0f4_0099AC7E(); virtual void vfn_0x0f8_0099AC7E(); virtual void vfn_0x0fc_0099AC7E();
	virtual void vfn_0x100_0099AC7E(); virtual void vfn_0x104_0099AC7E(); virtual void vfn_0x108_0099AC7E(); virtual void vfn_0x10c_0099AC7E();
	virtual void SetStateImage(int state, bool on);   // +0x110
};

class cIGZSprite_0099AC7E : public IQI_0099AC7E
{
public:
	virtual cSpriteWinState_0099AC7E *GetWin();   // +0x0c
};

class cGZWinGenTitleBar_0099AC7E
{
public:
	bool Init();
	bool IsInitialized();                           // 0x0099BC31
	bool SetDrawService_0099AC7E(void *svc);                 // 0x00998EDC
	bool MakeSprite_0099AC7E(uint32_t id, cIGZImage_0099AC7E *img, cRect_0099AC7E *rc, cIGZSprite_0099AC7E **out);   // 0x0099A70F
	bool BaseInit_0099AC7E();                                // 0x0099C2C3

	char pad_0x0[0xf4];
	cGZWinFlags_0099AC7E flags;          // +0xF4
	char pad_0xf8[0x110 - 0xf8];
	cRZAutoRefCount<cIGZSprite_0099AC7E> button0;               // +0x110
	cRZAutoRefCount<cIGZSprite_0099AC7E> button2;               // +0x114
	cRZAutoRefCount<cIGZSprite_0099AC7E> button1;               // +0x118
};



#pragma code_seg(".text$0099AC7E")
bool cGZWinGenTitleBar_0099AC7E::Init()
{
	if (!IsInitialized())
	{
		cImageSourcePtr_0099AC7E source;
		if (source.p)
		{
			cIGZImageSource_0099AC7E *images = source.p;
			void *drawService = images->GetResource(0xe2b14587);
			if (!drawService)
				drawService = images->GetResource(0x68963c4c);
			SetDrawService_0099AC7E(drawService);
			cRZAutoRefCount<cIGZImage_0099AC7E> image;
			image = images->GetImage(0xe2b14589);
			if (!image)
			{
				cImageFactoryPtr_0099AC7E factory;
				cIGZImage_0099AC7E *created;
				factory.p->CreateImage(&created);
				image = created;
				created->Release();
				bool ready = false;
				if (image)
				{
					cPixelFormat_0099AC7E format;
					const cPixelFormat_0099AC7E *result = factory.p->GetDefaultFormat(&format);
					if (image->Create(0x40, 0x40, result->type, result->depth) && image->Lock(0x8001))
					{
						image->Fill(-1, 0);
						image->Unlock(0x8001);
						ready = true;
					}
				}
				if (!ready)
					return false;
			}
			cStringLocal_0099AC7E unused;
			int step = image->GetHeight() >> 2;
			cRect_0099AC7E area(0, 0, image->GetWidth(), step);
			if (!MakeSprite_0099AC7E(0x42b7c353, image, &area, button0.AsPPObj()))
				return false;
			button0->GetWin()->SetStateImage(1, flags.b0);
			button0->GetWin()->SetStateImage(2, !flags.b8);
			area.top += step;
			area.bottom += step;
			if (!MakeSprite_0099AC7E(0x42b7c355, image, &area, button1.AsPPObj()))
				return false;
			button1->GetWin()->SetStateImage(1, flags.b2);
			button1->GetWin()->SetStateImage(2, !flags.b10);
			area.top += step;
			area.bottom += step;
			if (!MakeSprite_0099AC7E(0x42b7c354, image, &area, button2.AsPPObj()))
				return false;
			button2->GetWin()->SetStateImage(1, flags.b1);
			button2->GetWin()->SetStateImage(2, !flags.b9);
			BaseInit_0099AC7E();
			return true;
		}
		return false;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
