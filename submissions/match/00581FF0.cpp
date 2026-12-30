class cIPlayer_00581FF0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void Release();             // +0x08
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
	virtual void Stop(int handle);      // +0x3c
};

class cEffect_00581FF0
{
public:
	void Shutdown(int);

private:
	int pad_0x00[2];
	bool active;                  // +0x08
	char pad_0x09[0x67];
	int handle;                   // +0x70
	char pad_0x74[0xac];
	cIPlayer_00581FF0 *player;           // +0x120
};

#pragma code_seg(".text$00581FF0")
void cEffect_00581FF0::Shutdown(int)
{
	if (active)
	{
		active = false;
		if (handle != -1)
		{
			player->Stop(handle);
			int &current = handle;
			current = -1;
			if (player)
			{
				cIPlayer_00581FF0 *old = player;
				player = 0;
				old->Release();
			}
		}
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM1306_00581FF0_M.cpp
// replaces-volatile: plain members
