// cSC4ToolTipManager_007EFBD0::DoMessage (007EFBD0)
#include <string.h>
#include <string>

#include "cRZAutoRefCount.h"
#include "cRZString.h"
// Virtual slots without a known role are named after their vtable offset.
#define SLOT_007EFBD0(n) virtual void vfn_0x##n();
#define SLOT4_007EFBD0(n) SLOT_007EFBD0(n##0) SLOT_007EFBD0(n##4) SLOT_007EFBD0(n##8) SLOT_007EFBD0(n##c)

struct cToolTipRect_007EFBD0
{
	int left, top, right, bottom;
	cToolTipRect_007EFBD0(int l, int t, int r, int b) : left(l), top(t), right(r), bottom(b) {}
};
struct cToolTipPoint_007EFBD0
{
	int x, y;
	cToolTipPoint_007EFBD0(int px, int py) : x(px), y(py) {}
};
struct tToolTipInfo_007EFBD0   // TODO(layout): only the text is used here
{
	int field_0x00, field_0x04;
	const cIGZString *text;
};
struct cGZMessage
{
	uint32_t type;
	tToolTipInfo_007EFBD0 *info;
	uint32_t data2, data3;
};

class cISC4ToolTip_007EFBD0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void SetBackground(int image, int a, int b);     // +0x10
	virtual void vfn_0x14();
	virtual void SetTitle(const cRZString &title_007EFBD0);           // +0x18
	virtual void vfn_0x1c();
	virtual void SetText(const cRZString &text);             // +0x20
	virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
	virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void MoveTo(const cToolTipPoint_007EFBD0 &position);      // +0x3c
	virtual void vfn_0x40();
	virtual void SetMargins(const cToolTipRect_007EFBD0 &margins);    // +0x44
};
class cIGZWinBase_007EFBD0
{
public:
	virtual void win_0x00(); virtual void win_0x04(); virtual void win_0x08(); virtual void win_0x0c();
	virtual void win_0x10(); virtual void win_0x14(); virtual void win_0x18(); virtual void win_0x1c();
	virtual void win_0x20(); virtual void win_0x24(); virtual void win_0x28(); virtual void win_0x2c();
	virtual void win_0x30(); virtual void win_0x34(); virtual void win_0x38(); virtual void win_0x3c();
	virtual void win_0x40(); virtual void win_0x44(); virtual void win_0x48(); virtual void win_0x4c();
	virtual void win_0x50(); virtual void win_0x54(); virtual void win_0x58();
	virtual void win_0x5c();
	virtual void win_0x60(); virtual void win_0x64(); virtual void win_0x68(); virtual void win_0x6c();
	virtual void win_0x70(); virtual void win_0x74(); virtual void win_0x78(); virtual void win_0x7c();
	virtual void win_0x80(); virtual void win_0x84(); virtual void win_0x88(); virtual void win_0x8c();
	virtual void win_0x90(); virtual void win_0x94(); virtual void win_0x98(); virtual void win_0x9c();
	virtual void win_0xa0(); virtual void win_0xa4(); virtual void win_0xa8(); virtual void win_0xac();
	virtual void win_0xb0(); virtual void win_0xb4(); virtual void win_0xb8(); virtual void win_0xbc();
	virtual void win_0xc0(); virtual void win_0xc4(); virtual void win_0xc8(); virtual void win_0xcc();
	virtual void win_0xd0(); virtual void win_0xd4(); virtual void win_0xd8(); virtual void win_0xdc();
	virtual void win_0xe0(); virtual void win_0xe4(); virtual void win_0xe8(); virtual void win_0xec();
	virtual void win_0xf0(); virtual void win_0xf4(); virtual void win_0xf8(); virtual void win_0xfc();
	virtual void win_0x100(); virtual void win_0x104(); virtual void win_0x108(); virtual void win_0x10c();
	virtual void win_0x110();
	virtual void Show();                                     // +0x114
	virtual void Hide();                                     // +0x118
	virtual bool IsVisible();                                // +0x11c
	virtual void win_0x120(); virtual void win_0x124(); virtual void win_0x128(); virtual void win_0x12c();
	virtual void win_0x130(); virtual void win_0x134(); virtual void win_0x138(); virtual void win_0x13c();
	virtual void win_0x140(); virtual void win_0x144(); virtual void win_0x148(); virtual void win_0x14c();
	virtual void win_0x150(); virtual void win_0x154(); virtual void win_0x158(); virtual void win_0x15c();
	virtual void win_0x160(); virtual void win_0x164(); virtual void win_0x168(); virtual void win_0x16c();
	virtual void win_0x170();
};
class cSC4ToolTip_007EFBD0 : public cISC4ToolTip_007EFBD0, public cIGZWinBase_007EFBD0 {};

class cToolTipTimer_007EFBD0   // TODO(layout): member object of the manager
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void Start(int a, int b);                        // +0x14
	virtual void vfn_0x18();
	virtual void Stop();                                     // +0x1c
};
class cIGZService000005A4_007EFBD0
{
public:
	SLOT4_007EFBD0(0) SLOT4_007EFBD0(1) SLOT4_007EFBD0(2) SLOT4_007EFBD0(3) SLOT4_007EFBD0(4) SLOT4_007EFBD0(5) SLOT4_007EFBD0(6) SLOT4_007EFBD0(7) SLOT_007EFBD0(80)
	virtual void GetCursorPosition(int &x, int &y);          // +0x84
};
cIGZService000005A4_007EFBD0 *RZGetService000005A4_007EFBD0();                 // 0x00913C46
void FUN_007e6060_007EFBD0(int);                                      // 0x007E6060

struct tGameSettings_007EFBD0 { char pad_0x000[0xf0a]; bool field_0xf0a; };   // TODO(layout)
extern tGameSettings_007EFBD0 *gGameSettings_007EFBD0;                         // 0x00B43CD8

class cSC4ToolTipManager_007EFBD0
{
public:
	virtual void vfn_0x00_007EFBD0();
	virtual void vfn_0x04_007EFBD0();
	virtual void vfn_0x08_007EFBD0();
	virtual bool DoMessage(cGZMessage &message);             // +0x0c

	char pad_0x04[5];
	bool active;                                             // +0x09
	cRZAutoRefCount<cSC4ToolTip_007EFBD0> toolTip;                    // +0x0c
	int titledBackground;                                    // +0x10
	int plainBackground;                                     // +0x14
	cToolTipTimer_007EFBD0 timer;                                     // +0x18
};
#pragma code_seg(".text$007EFBD0")
bool cSC4ToolTipManager_007EFBD0::DoMessage(cGZMessage &message)
{
	switch (message.type)
	{
	case 0x22c010d2:
	case 0x22c010d8:
		timer.Stop();
		toolTip->Hide();
		toolTip->win_0x170();
		active = false;
		return true;
	case 0x22c010d0:
	case 0x22c010d1:
	{
		const tToolTipInfo_007EFBD0 *info = message.info;
		if (info->text)
		{
			cRZString text(*info->text);
			cRZString title_007EFBD0(text.SplitToken("|"));
			if (gGameSettings_007EFBD0->field_0xf0a && !text.empty() && !title_007EFBD0.empty())
			{
				toolTip->SetTitle(title_007EFBD0);
				toolTip->SetText(text);
				toolTip->SetBackground(titledBackground, 8, 8);
				toolTip->SetMargins(cToolTipRect_007EFBD0(-28, -28, 28, 28));
			}
			else
			{
				toolTip->SetTitle(cRZString());
				toolTip->SetText(title_007EFBD0.empty() ? text : title_007EFBD0);
				toolTip->SetBackground(plainBackground, 5, 3);
				toolTip->SetMargins(cToolTipRect_007EFBD0(-4, -4, 20, 20));
			}
			if (title_007EFBD0.Find("ESRB", 0, true) != -1)
			{
				active = true;
				FUN_007e6060_007EFBD0(0);
				return true;
			}
			timer.Stop();
			timer.Start(0, 0);
			active = true;
		}
		return true;
	}
	case 0xca56dd76:
		if (active)
		{
			int x, y;
			RZGetService000005A4_007EFBD0()->GetCursorPosition(x, y);
			toolTip->MoveTo(cToolTipPoint_007EFBD0(x, y));
			toolTip->win_0x5c();
			if (!toolTip->IsVisible())
				toolTip->Show();
		}
		return true;
	default:
		return false;
	}
}
#pragma code_seg()
