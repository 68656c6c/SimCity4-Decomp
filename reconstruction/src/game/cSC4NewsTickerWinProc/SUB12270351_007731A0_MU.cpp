// codegen-only: plain form tested (extra vtable stores). The root interface has no vtable stores in this object.
#define GZ_UNKNOWN_NOVTABLE
#include <list>
#include <string.h>
#include <string>
#include "gzcom.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"

namespace _STL
{
// codegen-only: bodiless trait as in the matched 0x0041E4B0, plain form tested (rel 0.289, the title_007731A0's copy is expanded in
// place). The game's string range constructor (0x00408420) copies char by char, not with memmove as this configuration does.
template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret(); };
}

// Markup of the ticker lines (0x00B4DD6C and following; the text is what the static constructors pass).
extern const cRZString kInactiveFont_00b4dd6c_007731A0;     // <FONT COLOR="#8e9499"
extern const cRZString kNeutralFont_00b4dd94_007731A0;      // <FONT COLOR="#3f4967"
extern const cRZString kGoodFont_00b4dda8_007731A0;         // <FONT COLOR="#095a22"
extern const cRZString kBadFont_00b4ddbc_007731A0;          // <FONT COLOR="#b00000"
extern const cRZString kTitleEnd_00b4ddf8_007731A0;         // </B></FONT>
extern const cRZString kBodyEnd_00b4de0c_007731A0;          // </I></FONT>
extern const cRZString kTitleFace_00b4de34_007731A0;        //  FACE="StocletITC TT" SIZE=3><B>
extern const cRZString kBodyFont_00b4de5c_007731A0;         // <FONT COLOR="#3f4967" FACE="Arta" SIZE=3><I>
extern const cRZString kInactiveBodyFont_00b4de70_007731A0; // <FONT COLOR="#8e9499" FACE="Arta" SIZE=3><I>
// Four pictures for each kind of message: images 0x14416250 to 0x1441625F.
extern const cRZString kUrgentIcon_00b4de84, kUrgentClosedIcon_00b4de98, kUrgentOpenIcon_00b4deac, kUrgentLinkIcon_00b4dec0_007731A0;
extern const cRZString kBadIcon_00b4ded4, kBadClosedIcon_00b4dee8, kBadOpenIcon_00b4defc, kBadLinkIcon_00b4df10_007731A0;
extern const cRZString kNeutralIcon_00b4df24, kNeutralClosedIcon_00b4df38, kNeutralOpenIcon_00b4df4c, kNeutralLinkIcon_00b4df60_007731A0;
extern const cRZString kGoodIcon_00b4df74, kGoodClosedIcon_00b4df88, kGoodOpenIcon_00b4df9c, kGoodLinkIcon_00b4dfb0_007731A0;

class cISC4NewsItem_007731A0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007731A0(); virtual void vfn_0x10_007731A0(); virtual void vfn_0x14_007731A0();
	virtual int GetType();                 // +0x18
	virtual void vfn_0x1c_007731A0(); virtual void vfn_0x20_007731A0(); virtual void vfn_0x24_007731A0(); virtual void vfn_0x28_007731A0();
	virtual void vfn_0x2c_007731A0(); virtual void vfn_0x30_007731A0(); virtual void vfn_0x34_007731A0(); virtual void vfn_0x38_007731A0();
	virtual bool IsFlagSet(uint32_t flag); // +0x3c
	virtual void vfn_0x40_007731A0(); virtual void vfn_0x44_007731A0();
	virtual cIGZString *GetTitle();        // +0x48
	virtual void vfn_0x4c_007731A0();
	virtual cIGZString *GetText();         // +0x50
};

class cISC4NewsTextCtrl_007731A0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007731A0();
	virtual void AddItem(const cRZString &openIcon, const cRZString &closedIcon, const cRZString &openText, const cRZString &closedText,
		bool open, cISC4NewsItem_007731A0 *item, const cRZString &linkIcon, bool plain, uint32_t backgroundID);   // +0x10
	virtual void Update(bool redraw);              // +0x14
	virtual void SetBackground(uint32_t imageID);  // +0x18
	virtual void Clear();                          // +0x1c
};

class cSC4NewsTickerWinProc_007731A0
{
public:
	virtual void vfn_0x00_007731A0(); virtual void vfn_0x04_007731A0(); virtual void vfn_0x08_007731A0(); virtual void vfn_0x0c_007731A0();
	virtual void vfn_0x10_007731A0(); virtual void vfn_0x14_007731A0(); virtual void vfn_0x18_007731A0(); virtual void vfn_0x1c_007731A0(); virtual void vfn_0x20_007731A0();
	virtual void updateBodyTextCtrl();             // +0x24

private:
	int pad_0x04[(0x38 - 4) / 4];
	cRZAutoRefCount<cISC4NewsTextCtrl_007731A0> mBodyText;  // +0x38
	int pad_0x3c;
	std::list<cISC4NewsItem_007731A0 *> mItems;             // +0x40
};

#pragma code_seg(".text$007731A0")
void cSC4NewsTickerWinProc_007731A0::updateBodyTextCtrl()
{
	if (mBodyText)
	{
		mBodyText->Clear();
		mBodyText->SetBackground(0x14416264);
		for (std::list<cISC4NewsItem_007731A0 *>::iterator it = mItems.begin(), end = mItems.end(); it != end; ++it)
		{
			cISC4NewsItem_007731A0 *item = *it;
			int type = item->GetType();
			cRZString titleFont;
			cRZString titleEnd_007731A0(kTitleEnd_00b4ddf8_007731A0);
			cRZString icon;
			cRZString closedIcon;
			cRZString openIcon;
			cRZString linkIcon;
			cRZString bodyFont_007731A0(kBodyFont_00b4de5c_007731A0);
			switch (type)
			{
			case 0:
				titleFont = kBadFont_00b4ddbc_007731A0;
				icon = kUrgentIcon_00b4de84;
				closedIcon = kUrgentClosedIcon_00b4de98;
				openIcon = kUrgentOpenIcon_00b4deac;
				linkIcon = kUrgentLinkIcon_00b4dec0_007731A0;
				break;
			case 1:
				titleFont = kBadFont_00b4ddbc_007731A0;
				icon = kBadIcon_00b4ded4;
				closedIcon = kBadClosedIcon_00b4dee8;
				openIcon = kBadOpenIcon_00b4defc;
				linkIcon = kBadLinkIcon_00b4df10_007731A0;
				break;
			// Same strings as the default. The jump table at 0x00773960 needs a fourth case, and the sibling
			// 0x00773980 has a separate block for type 3 with the default's font.
			case 3:
				titleFont = kNeutralFont_00b4dd94_007731A0;
				icon = kNeutralIcon_00b4df24;
				closedIcon = kNeutralClosedIcon_00b4df38;
				openIcon = kNeutralOpenIcon_00b4df4c;
				linkIcon = kNeutralLinkIcon_00b4df60_007731A0;
				break;
			case 5:
				titleFont = kGoodFont_00b4dda8_007731A0;
				icon = kGoodIcon_00b4df74;
				closedIcon = kGoodClosedIcon_00b4df88;
				openIcon = kGoodOpenIcon_00b4df9c;
				linkIcon = kGoodLinkIcon_00b4dfb0_007731A0;
				break;
			default:
				titleFont = kNeutralFont_00b4dd94_007731A0;
				icon = kNeutralIcon_00b4df24;
				closedIcon = kNeutralClosedIcon_00b4df38;
				openIcon = kNeutralOpenIcon_00b4df4c;
				linkIcon = kNeutralLinkIcon_00b4df60_007731A0;
				break;
			}
			if (!item->IsFlagSet(2))
			{
				titleFont = kInactiveFont_00b4dd6c_007731A0;
				icon = kNeutralIcon_00b4df24;
				closedIcon = kNeutralClosedIcon_00b4df38;
				openIcon = kNeutralOpenIcon_00b4df4c;
				linkIcon = kNeutralLinkIcon_00b4df60_007731A0;
				bodyFont_007731A0 = kInactiveBodyFont_00b4de70_007731A0;
			}

			cRZString title_007731A0(titleFont + kTitleFace_00b4de34_007731A0 + item->GetTitle()->ToChar() + titleEnd_007731A0);
			if (type == 7)
			{
				mBodyText->AddItem(icon, icon, title_007731A0, title_007731A0, false, item, linkIcon, true, 0x14416264);
			}
			else
			{
				cRZString body(bodyFont_007731A0 + item->GetText()->ToChar() + kBodyEnd_00b4de0c_007731A0);
				// Kept in its own slot (0x0077381A), read before mBodyText and the argument pushes.
				bool isOpen = item->IsFlagSet(0x20);
				mBodyText->AddItem(openIcon, closedIcon, body, title_007731A0, isOpen, item, linkIcon, false, 0x14416264);
			}
		}
		mBodyText->Update(true);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
