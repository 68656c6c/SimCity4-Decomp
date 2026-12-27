// cSC4WinSnapshotTaker_007B7A80::Init (007B7A80)
#include <vector>
#include "gzcom.h"
#include "models/RZString.h"

class cIGZWin;
class cIGZCursor;
class cIGZFont_007B7A80 : public cIGZUnknown {};
// service 0x00673960: only the slot used here is named
class cIGZFontSystem_007B7A80 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007B7A80(); virtual void vfn_0x10_007B7A80(); virtual void vfn_0x14_007B7A80(); virtual void vfn_0x18_007B7A80();
	virtual void vfn_0x1c_007B7A80(); virtual void vfn_0x20_007B7A80(); virtual void vfn_0x24_007B7A80(); virtual void vfn_0x28_007B7A80();
	virtual cIGZFont_007B7A80 *CreateFont(const cIGZString &face, int unknown1, int size, int unknown2, int unknown3);   // 0x2c
};
// service 0x22C2EB1F: the shared fonts by id
class cIGZFontManager_007B7A80 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007B7A80(); virtual void vfn_0x10_007B7A80();
	virtual cIGZFont_007B7A80 *GetFont(uint32_t id);   // 0x14
};
class cIGZCursorManager : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007B7A80(); virtual void vfn_0x10_007B7A80(); virtual void vfn_0x14_007B7A80(); virtual void vfn_0x18_007B7A80();
	virtual void vfn_0x1c_007B7A80(); virtual void vfn_0x20_007B7A80();
	virtual cIGZCursor *GetCursor(uint32_t id);   // 0x24
};
class cIGZWinMgr : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007B7A80(); virtual void vfn_0x10_007B7A80(); virtual void vfn_0x14_007B7A80(); virtual void vfn_0x18_007B7A80();
	virtual void vfn_0x1c_007B7A80(); virtual void vfn_0x20_007B7A80(); virtual void vfn_0x24_007B7A80(); virtual void vfn_0x28_007B7A80();
	virtual void vfn_0x2c_007B7A80(); virtual void vfn_0x30_007B7A80(); virtual void vfn_0x34_007B7A80(); virtual void vfn_0x38_007B7A80();
	virtual void vfn_0x3c_007B7A80(); virtual void vfn_0x40_007B7A80(); virtual void vfn_0x44_007B7A80(); virtual void vfn_0x48_007B7A80();
	virtual void vfn_0x4c_007B7A80(); virtual void vfn_0x50_007B7A80(); virtual void vfn_0x54_007B7A80(); virtual void vfn_0x58_007B7A80();
	virtual void vfn_0x5c_007B7A80(); virtual void vfn_0x60_007B7A80(); virtual void vfn_0x64_007B7A80(); virtual void vfn_0x68_007B7A80();
	virtual void vfn_0x6c_007B7A80(); virtual void vfn_0x70_007B7A80(); virtual void vfn_0x74_007B7A80(); virtual void vfn_0x78_007B7A80();
	virtual void vfn_0x7c_007B7A80(); virtual void vfn_0x80_007B7A80(); virtual void vfn_0x84_007B7A80();
	virtual void vfn_0x88(cIGZWin *window, int *x, int *y);   // the cursor position in that window
};

// (names after their use; integrated as RZGetService22C2EB1F and RZGetService00673960)
cIGZFontManager_007B7A80 *RZGetFontManager_007B7A80();   // 0x00913C72
cIGZFontSystem_007B7A80 *RZGetFontSystem_007B7A80();     // 0x00913D22
bool LoadLocalizedString_007B7A80(cRZString *text, uint32_t group, uint32_t instance, int flags);   // 0x00603040

// cIGZWin and cGZWin: slots as in models/GZWinCore.h; only the ones used here are named
class cIGZWin : public cIGZUnknown
{
public:
	virtual bool DoMessage(void *message);   // 0x0c
	virtual bool Init();   // 0x10
	virtual void vfn_0x14_007B7A80(); virtual void vfn_0x18_007B7A80(); virtual void vfn_0x1c_007B7A80(); virtual void vfn_0x20_007B7A80();
	virtual void vfn_0x24_007B7A80(); virtual void vfn_0x28_007B7A80();
	virtual cIGZWin *GetParentWin();   // 0x2c
	virtual void vfn_0x30_007B7A80(); virtual void vfn_0x34_007B7A80(); virtual void vfn_0x38_007B7A80(); virtual void vfn_0x3c_007B7A80();
	virtual void vfn_0x40_007B7A80(); virtual void vfn_0x44_007B7A80(); virtual void vfn_0x48_007B7A80(); virtual void vfn_0x4c_007B7A80();
	virtual void vfn_0x50_007B7A80(); virtual void vfn_0x54_007B7A80(); virtual void vfn_0x58_007B7A80(); virtual void vfn_0x5c_007B7A80();
	virtual void vfn_0x60_007B7A80(); virtual void vfn_0x64_007B7A80(); virtual void vfn_0x68_007B7A80(); virtual void vfn_0x6c_007B7A80();
	virtual void vfn_0x70_007B7A80(); virtual void vfn_0x74_007B7A80(); virtual void vfn_0x78_007B7A80(); virtual void vfn_0x7c_007B7A80();
	virtual void vfn_0x80_007B7A80(); virtual void vfn_0x84_007B7A80(); virtual void vfn_0x88(); virtual void vfn_0x8c_007B7A80();
	virtual void vfn_0x90_007B7A80(); virtual void vfn_0x94_007B7A80(); virtual void vfn_0x98_007B7A80(); virtual void vfn_0x9c_007B7A80();
	virtual void vfn_0xa0_007B7A80();
	virtual int GetW();   // 0xa4
	virtual int GetH();   // 0xa8
	virtual void vfn_0xac_007B7A80(); virtual void vfn_0xb0_007B7A80(); virtual void vfn_0xb4_007B7A80(); virtual void vfn_0xb8_007B7A80();
	virtual void vfn_0xbc_007B7A80(); virtual void vfn_0xc0_007B7A80(); virtual void vfn_0xc4_007B7A80(); virtual void vfn_0xc8_007B7A80();
	virtual void vfn_0xcc_007B7A80(); virtual void vfn_0xd0_007B7A80();
	virtual void SetSize(int width, int height);   // 0xd4
	virtual void vfn_0xd8_007B7A80(); virtual void vfn_0xdc_007B7A80();
	virtual void GZWinMoveTo(int x, int y);   // 0xe0
	virtual void vfn_0xe4_007B7A80(); virtual void vfn_0xe8_007B7A80(); virtual void vfn_0xec_007B7A80(); virtual void vfn_0xf0_007B7A80();
	virtual void vfn_0xf4_007B7A80(); virtual void vfn_0xf8_007B7A80(); virtual void vfn_0xfc_007B7A80();
	virtual void SetID(uint32_t id);   // 0x100
	virtual void vfn_0x104_007B7A80(); virtual void vfn_0x108_007B7A80(); virtual void vfn_0x10c_007B7A80();
	virtual uint32_t SetFlag(uint32_t flag, bool value);   // 0x110
	virtual void vfn_0x114_007B7A80(); virtual void vfn_0x118_007B7A80(); virtual void vfn_0x11c_007B7A80(); virtual void vfn_0x120_007B7A80();
	virtual void vfn_0x124_007B7A80(); virtual void vfn_0x128_007B7A80(); virtual void vfn_0x12c_007B7A80(); virtual void vfn_0x130_007B7A80();
	virtual void vfn_0x134_007B7A80(); virtual void vfn_0x138_007B7A80(); virtual void vfn_0x13c_007B7A80(); virtual void vfn_0x140_007B7A80();
	virtual void vfn_0x144_007B7A80(); virtual void vfn_0x148_007B7A80(); virtual void vfn_0x14c_007B7A80(); virtual void vfn_0x150_007B7A80();
	virtual void SetCursor(cIGZCursor *cursor, bool update);   // 0x154
};
class cGZWin : public cIGZWin
{
public:
	virtual bool Init();                     // 0x0099C2C3
	cIGZCursorManager *GetCursorManager();   // 0x0099BF14
	bool WinMgrCall29();                     // 0x0099BDFE
	bool WinMgrCall37();                     // 0x0099BDE4

protected:
	cIGZWinMgr *mWinMgr;                     // +0x04
	uint8_t pad_0x08[0xd8 - 8];
};

struct cSnapshotSize_007B7A80
{
	cSnapshotSize_007B7A80(uint32_t w, uint32_t h) : width(w), height(h) {}
	uint32_t width, height;
};

class cSC4WinSnapshotTaker_007B7A80 : public cGZWin
{
public:
	virtual bool Init();
	void UpdateDisplay_007B7A80();                    // 0x007B6680
	bool SelectSize_007B7A80(uint32_t index);         // 0x007B6D90

private:
	bool mbInitialized;                      // +0xd8
	cIGZFont_007B7A80 *mFont;                         // +0xdc
	uint32_t mSizeIndex;                     // +0xe0
	uint32_t field_0xe4, field_0xe8;
	std::vector<cSnapshotSize_007B7A80> mSizes;       // +0xec
	cRZString mHelpText;                     // +0xf8
};

#pragma code_seg(".text$007B7A80")
bool cSC4WinSnapshotTaker_007B7A80::Init()
{
	if (!mbInitialized)
	{
		cIGZFontManager_007B7A80 *fontManager = RZGetFontManager_007B7A80();
		cIGZFontSystem_007B7A80 *fontSystem = RZGetFontSystem_007B7A80();
		SetID(0x85202c0e);
		SetFlag(0x10000, false);
		if (!mFont)
		{
			mFont = fontManager->GetFont(0xcad46524);
			if (mFont)
				mFont->AddRef();
			else
				mFont = fontSystem->CreateFont(cRZString("Arial MT"), 0, 14, 0, 1);
		}
		if (mFont)
		{
			if (mSizes.empty())
			{
				cIGZWin *parentWin = GetParentWin();
				uint32_t width = parentWin ? parentWin->GetW() : 640;
				uint32_t height = parentWin ? parentWin->GetH() : 480;
				mSizes.push_back(cSnapshotSize_007B7A80(160, 120));
				mSizes.push_back(cSnapshotSize_007B7A80(320, 240));
				mSizes.push_back(cSnapshotSize_007B7A80(480, 360));
				if (width > 640)
					mSizes.push_back(cSnapshotSize_007B7A80(640, 480));
				if (width > 800)
					mSizes.push_back(cSnapshotSize_007B7A80(800, 600));
				if (width > 1024)
					mSizes.push_back(cSnapshotSize_007B7A80(1024, 768));
				if (width > 1280)
					mSizes.push_back(cSnapshotSize_007B7A80(1280, 1024));
				if (width > 1600)
					mSizes.push_back(cSnapshotSize_007B7A80(1600, 1200));
				if (width > 1800)
					mSizes.push_back(cSnapshotSize_007B7A80(1800, 1350));
				if (width > 2048)
					mSizes.push_back(cSnapshotSize_007B7A80(2048, 1536));
				mSizes.push_back(cSnapshotSize_007B7A80(width, height));
			}
			if (mHelpText.empty())
			{
				cRZString line;
				LoadLocalizedString_007B7A80(&line, 0x6a231eaa, 0x2a56de25, 0);
				mHelpText += line;
				mHelpText += '\n';
				LoadLocalizedString_007B7A80(&line, 0x6a231eaa, 0xca56de46, 0);
				mHelpText += line;
				mHelpText += '\n';
				LoadLocalizedString_007B7A80(&line, 0x6a231eaa, 0x0a56de50, 0);
				mHelpText += line;
				mHelpText += '\n';
			}
		}
		cSnapshotSize_007B7A80 size = mSizes.back();
		int x = 0, y = 0;
		mWinMgr->vfn_0x88(GetParentWin(), &x, &y);
		GZWinMoveTo(x - size.width / 2, y - size.height / 2);
		SetSize(size.width, size.height);
		UpdateDisplay_007B7A80();
		SetCursor(GetCursorManager()->GetCursor(0x11), false);
		mbInitialized = true;
		bool result = cGZWin::Init();
		WinMgrCall29();
		WinMgrCall37();
		SelectSize_007B7A80(mSizes.size() - 1);
		return result;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
