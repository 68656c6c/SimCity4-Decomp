// cSC4WinSnapshotTaker_007BDD60::ShowSnapshotAlbum: opens the snapshot album window in the given parent (unless it is
// open already), shows the given file or the album of the current city, and returns the album or null.
class cIGZString
{
public:
	virtual void vfn_0x00_007BDD60();
};

class cRZString : public cIGZString
{
public:
	cRZString(const cIGZString &src);   // 0x0040AE00
	~cRZString();                       // 0x00414250
	char body[0x10];
};

class cIGZWin
{
public:
	virtual void vfn_0x0_007BDD60();
	virtual void vfn_0x4_007BDD60();
	virtual unsigned long Release();                          // +0x08
	virtual void vfn_0xc_007BDD60();
	virtual void vfn_0x10_007BDD60();
	virtual void vfn_0x14_007BDD60();
	virtual void vfn_0x18_007BDD60();
	virtual void vfn_0x1c_007BDD60();
	virtual void vfn_0x20_007BDD60();
	virtual void vfn_0x24_007BDD60();
	virtual void vfn_0x28_007BDD60();
	virtual void vfn_0x2c_007BDD60();
	virtual void vfn_0x30_007BDD60();
	virtual void vfn_0x34_007BDD60();
	virtual bool ChildAdd(cIGZWin *child);                    // +0x38
	virtual void vfn_0x3c_007BDD60();
	virtual void vfn_0x40_007BDD60();
	virtual void vfn_0x44_007BDD60();
	virtual void vfn_0x48_007BDD60();
	virtual void vfn_0x4c_007BDD60();
	virtual void vfn_0x50_007BDD60();
	virtual void vfn_0x54_007BDD60();
	virtual void vfn_0x58_007BDD60();
	virtual void PullToFront();                              // +0x5c
	virtual void vfn_0x60_007BDD60();
	virtual void vfn_0x64_007BDD60();
	virtual void vfn_0x68_007BDD60();
	virtual void vfn_0x6c_007BDD60();
	virtual void vfn_0x70_007BDD60();
	virtual void vfn_0x74_007BDD60();
	virtual void vfn_0x78_007BDD60();
	virtual void vfn_0x7c_007BDD60();
	virtual void vfn_0x80_007BDD60();
	virtual void vfn_0x84_007BDD60();
	virtual cIGZWin *GetChildWindowFromID(unsigned long id);  // +0x88
	virtual void vfn_0x8c_007BDD60();
	virtual void vfn_0x90_007BDD60();
	virtual void vfn_0x94_007BDD60();
	virtual void vfn_0x98_007BDD60();
	virtual void vfn_0x9c_007BDD60();
	virtual void vfn_0xa0_007BDD60();
	virtual void vfn_0xa4_007BDD60();
	virtual void vfn_0xa8_007BDD60();
	virtual void vfn_0xac_007BDD60();
	virtual void vfn_0xb0_007BDD60();
	virtual void vfn_0xb4_007BDD60();
	virtual void vfn_0xb8_007BDD60();
	virtual void vfn_0xbc_007BDD60();
	virtual void vfn_0xc0_007BDD60();
	virtual void vfn_0xc4_007BDD60();
	virtual void vfn_0xc8_007BDD60();
	virtual void vfn_0xcc_007BDD60();
	virtual void vfn_0xd0_007BDD60();
	virtual void vfn_0xd4_007BDD60();
	virtual void vfn_0xd8_007BDD60();
	virtual void vfn_0xdc_007BDD60();
	virtual void vfn_0xe0_007BDD60();
	virtual void vfn_0xe4_007BDD60();
	virtual void vfn_0xe8_007BDD60();
	virtual void vfn_0xec_007BDD60();
	virtual void vfn_0xf0_007BDD60();
	virtual void vfn_0xf4_007BDD60();
	virtual void vfn_0xf8_007BDD60();
	virtual void vfn_0xfc_007BDD60();
	virtual void vfn_0x100_007BDD60();
	virtual void vfn_0x104_007BDD60();
	virtual void vfn_0x108_007BDD60();
	virtual void vfn_0x10c_007BDD60();
	virtual void vfn_0x110_007BDD60();
	virtual void ShowWindow();                                 // +0x114
	virtual void HideWindow();                                      // +0x118
};

class cSC4WinSnapshotAlbum_007BDD60
{
public:
	virtual void vfn_0x00_007BDD60();
	virtual unsigned long AddRef();                           // +0x04
	cSC4WinSnapshotAlbum_007BDD60();                                   // 0x007B8C70
	bool CreateSnapshotAlbumWindow(cIGZWin **window);         // 0x007BCE40
	bool SetCurrentFile(const cRZString &file, bool update);  // 0x007BA9D0
	bool GoToAlbumForCurrentCity(bool update);                // 0x007BDC90

	char pad_0x04[0x0c - 0x04];
	cIGZWin *mWindow;   // +0x0c
	char pad_0x10[0xcc - 0x10];
};

class cSC4WinSnapshotTaker_007BDD60
{
public:
	static cSC4WinSnapshotAlbum_007BDD60 *ShowSnapshotAlbum(bool show, bool modal, cIGZWin *parent, cIGZString *file);
};

#pragma code_seg(".text$007BDD60")
cSC4WinSnapshotAlbum_007BDD60 *cSC4WinSnapshotTaker_007BDD60::ShowSnapshotAlbum(bool show, bool modal, cIGZWin *parent, cIGZString *file)
{
	cSC4WinSnapshotAlbum_007BDD60 *album = 0;
	if (show && parent)
	{
		cIGZWin *existing = parent->GetChildWindowFromID(0xa8cd3ee);
		if (!existing)
		{
			album = new cSC4WinSnapshotAlbum_007BDD60;
			album->AddRef();
			cIGZWin *window;
			if (album->CreateSnapshotAlbumWindow(&existing))
			{
				window = existing;
				parent->ChildAdd(window);
				window->Release();
			}
			window = existing = album->mWindow;
			if (!window)
			{
				album->CreateSnapshotAlbumWindow(&existing);
				window = existing;
				if (window)
				{
					parent->ChildAdd(window);
					window->Release();
				}
			}
			if (window)
			{
				if (modal)
					window->ShowWindow();
				else
					window->HideWindow();
				window->PullToFront();
			}
			if (file)
			{
				cRZString fileName_007BDD60(*file);
				album->SetCurrentFile(fileName_007BDD60, true);
			}
			else
				album->GoToAlbumForCurrentCity(false);
		}
	}
	return album;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
