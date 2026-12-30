// flags: o1
class cIUnknown_00993CE7
{
public:
	virtual bool QueryInterface(unsigned iid, void **out);
	virtual unsigned AddRef();
	virtual unsigned Release();
};

struct tAutoPtr_00993CE7
{
	tAutoPtr_00993CE7() : object(0) {}
	~tAutoPtr_00993CE7() { if (object) object->Release(); }
	cIUnknown_00993CE7 **operator&()
	{
		if (object)
		{
			cIUnknown_00993CE7 *old = object;
			object = 0;
			old->Release();
		}
		return &object;
	}
	cIUnknown_00993CE7 *object;
};

struct tMessage_00993CE7
{
	unsigned type;
	unsigned data1;
	unsigned data2;
	unsigned data3;
};

class cIWinManager_00993CE7
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual void vfn_0x64();
	virtual void vfn_0x68();
	virtual void vfn_0x6c();
	virtual void vfn_0x70();
	virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual void vfn_0x7c();
	virtual void vfn_0x80();
	virtual void vfn_0x84();
	virtual void vfn_0x88();
	virtual void vfn_0x8c();
	virtual cIUnknown_00993CE7 *GetFocus();   // +0x90
};

class cIIMEManager_00993CE7
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual bool IsActive();             // +0x20
	virtual void SetActive(int active);  // +0x24
};

class cIMessageSink_00993CE7
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void DoMessage(tMessage_00993CE7 &message);   // +0x0c
};

class cIMEProxy_00993CE7
{
public:
	bool OnTick(int);

private:
	char pad_0x00[0x28];
	unsigned tickCount;           // +0x28
	cIMessageSink_00993CE7 *sink;
	int caretX;                   // +0x30
	int caretY;
	bool alwaysAccept;            // +0x38
	cIIMEManager_00993CE7 *imeManager;   // +0x3c
	cIWinManager_00993CE7 *winManager;   // +0x40
	cIUnknown_00993CE7 *lastFocus;       // +0x44
};

#pragma code_seg(".text$00993CE7")
bool cIMEProxy_00993CE7::OnTick(int)
{
	if (!(++tickCount & 3))
	{
		cIWinManager_00993CE7 *manager = winManager;
		if (manager && imeManager)
		{
			cIUnknown_00993CE7 *focus = manager->GetFocus();
			if (!(lastFocus == focus && (tickCount & 7)))
			{
				lastFocus = focus;
				bool accepts = alwaysAccept;
				caretX = 0x7FFFFFFF;
				caretY = 0x7FFFFFFF;
				if (!alwaysAccept)
				{
					tAutoPtr_00993CE7 a, b, c;
					if (lastFocus->QueryInterface(0x231A1C57, (void **)&a)
						|| lastFocus->QueryInterface(0x2AC44A90, (void **)&b)
						|| lastFocus->QueryInterface(0x2AC44A93, (void **)&c))
						accepts = true;
				}
				if (!accepts)
				{
					tMessage_00993CE7 message;
					message.type = 0x0BE10A20;
					message.data1 = 0;
					message.data2 = 2;
					message.data3 = 2;
					sink->DoMessage(message);
					if (message.data1)
					{
						caretX = message.data2;
						caretY = message.data3;
					}
					else if (imeManager->IsActive())
						imeManager->SetActive(0);
				}
			}
		}
	}
	return true;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/o1/cGZWinIMEProxy/D38_Tick.cpp
// replaces-volatile: member tested directly, local flag set after the focus is stored
