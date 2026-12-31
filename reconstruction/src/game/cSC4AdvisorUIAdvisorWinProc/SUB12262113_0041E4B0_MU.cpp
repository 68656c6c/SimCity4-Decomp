// codegen-only: plain form tested (3672 B, extra vtable stores). The root interface has no vtable stores in this object.
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <list>
#include <string>
#include "gzcom.h"
#include "cRZString.h"

namespace _STL
{
// codegen-only: bodiless trait, plain form tested (the string copies are expanded in place). The game's string
// range constructor (0x00408420) copies char by char, not with memmove as this STLport configuration does.
template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret(); };
}

#include "cRZAutoRefCount.h"

class cIGZWin
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual cIGZWin *AsIGZWin();   // 0x0c
	virtual void vfn_0x10_0041E4B0();
	virtual void vfn_0x14_0041E4B0();
	virtual void vfn_0x18_0041E4B0();
	virtual void vfn_0x1c_0041E4B0();
	virtual void vfn_0x20_0041E4B0();
	virtual void vfn_0x24_0041E4B0();
	virtual void vfn_0x28_0041E4B0();
	virtual cIGZWin *GetParentWin();   // 0x2c
	virtual void vfn_0x30_0041E4B0();
	virtual void vfn_0x34_0041E4B0();
	virtual void vfn_0x38_0041E4B0();
	virtual void vfn_0x3c_0041E4B0();
	virtual void vfn_0x40_0041E4B0();
	virtual void vfn_0x44_0041E4B0();
	virtual void vfn_0x48_0041E4B0();
	virtual void vfn_0x4c_0041E4B0();
	virtual void vfn_0x50_0041E4B0();
	virtual void vfn_0x54_0041E4B0();
	virtual void vfn_0x58_0041E4B0();
	virtual void vfn_0x5c_0041E4B0();
	virtual void vfn_0x60_0041E4B0();
	virtual void vfn_0x64_0041E4B0();
	virtual void vfn_0x68_0041E4B0();
	virtual void vfn_0x6c_0041E4B0();
	virtual void vfn_0x70_0041E4B0();
	virtual void vfn_0x74_0041E4B0();
	virtual void vfn_0x78_0041E4B0();
	virtual void vfn_0x7c_0041E4B0();
	virtual void vfn_0x80_0041E4B0();
	virtual void vfn_0x84_0041E4B0();
	virtual void vfn_0x88_0041E4B0();
	virtual cIGZWin *GetChildWindowFromIDRecursive(uint32_t id);   // 0x8c
	virtual void vfn_0x90_0041E4B0();
	virtual bool GetChildAsRecursive(uint32_t id, uint32_t iid, void **ppv);   // 0x94
	virtual void vfn_0x98_0041E4B0();
	virtual void vfn_0x9c_0041E4B0();
	virtual void vfn_0xa0_0041E4B0();
	virtual void vfn_0xa4_0041E4B0();
	virtual void vfn_0xa8_0041E4B0();
	virtual void vfn_0xac_0041E4B0();
	virtual void vfn_0xb0_0041E4B0();
	virtual void vfn_0xb4_0041E4B0();
	virtual void vfn_0xb8_0041E4B0();
	virtual void vfn_0xbc_0041E4B0();
	virtual void vfn_0xc0_0041E4B0();
	virtual void vfn_0xc4_0041E4B0();
	virtual void vfn_0xc8_0041E4B0();
	virtual void vfn_0xcc_0041E4B0();
	virtual void vfn_0xd0_0041E4B0();
	virtual void vfn_0xd4_0041E4B0();
	virtual void vfn_0xd8_0041E4B0();
	virtual void vfn_0xdc_0041E4B0();
	virtual void vfn_0xe0_0041E4B0();
	virtual void vfn_0xe4_0041E4B0();
	virtual void vfn_0xe8_0041E4B0();
	virtual void vfn_0xec_0041E4B0();
	virtual void vfn_0xf0_0041E4B0();
	virtual void vfn_0xf4_0041E4B0();
	virtual void vfn_0xf8_0041E4B0();
	virtual void vfn_0xfc_0041E4B0();
	virtual void vfn_0x100_0041E4B0();
	virtual void vfn_0x104_0041E4B0();
	virtual void vfn_0x108_0041E4B0();
	virtual void vfn_0x10c_0041E4B0();
	virtual void SetFlag(uint32_t flag, bool on);   // 0x110
	virtual void vfn_0x114_0041E4B0();
	virtual void vfn_0x118_0041E4B0();
	virtual void vfn_0x11c_0041E4B0();
	virtual void vfn_0x120_0041E4B0();
	virtual void vfn_0x124_0041E4B0();
	virtual void SetCaption(const cRZString &text);   // 0x128
};
// a message shown in the text pane; the slot names are guesses from their use
class cISC4AdviceMessage_0041E4B0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c_0041E4B0();
	virtual void vfn_0x10_0041E4B0();
	virtual void vfn_0x14_0041E4B0();
	virtual uint32_t GetType();   // 0x18
	virtual void vfn_0x1c_0041E4B0();
	virtual void vfn_0x20_0041E4B0();
	virtual void vfn_0x24_0041E4B0();
	virtual void vfn_0x28_0041E4B0();
	virtual void vfn_0x2c_0041E4B0();
	virtual void vfn_0x30_0041E4B0();
	virtual void vfn_0x34_0041E4B0();
	virtual void vfn_0x38_0041E4B0();
	virtual bool IsFlagSet(uint32_t flag);   // 0x3c
	virtual void vfn_0x40_0041E4B0();
	virtual void vfn_0x44_0041E4B0();
	virtual const cIGZString *GetTitle();   // 0x48
	virtual void vfn_0x4c_0041E4B0();
	virtual const cIGZString *GetText();   // 0x50
};
class cISC4AdviceListCtrl_0041E4B0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppv);   // 0x00
	virtual uint32_t AddRef();   // 0x04
	virtual uint32_t Release();   // 0x08
	virtual void vfn_0x0c_0041E4B0();
	virtual void AddMessage(const cRZString &openedIcon, const cRZString &closedIcon, const cRZString &text, const cRZString &title_0041E4B0, bool expanded, cISC4AdviceMessage_0041E4B0 *message, const cRZString &extraIcon, int reserved, uint32_t id);   // 0x10
	virtual void EndUpdate(bool scroll);   // 0x14
	virtual void BeginUpdate(uint32_t id);   // 0x18
	virtual void Clear();   // 0x1c
};
class cSC4AdvisorUIAdvisorWinProc_0041E4B0
{
public:
	void updateBodyTextCtrl();

	char pad_0x00[0x18];
	cIGZWin *mainWindow;                          // 0x18
	char pad_0x1c[0x5c - 0x1c];
	cRZAutoRefCount<cISC4AdviceListCtrl_0041E4B0> textCtrl;                // 0x5c
	std::list<cISC4AdviceMessage_0041E4B0 *> messages;     // 0x60
};
// The strings are function-local statics in the original. Their atexit destructors are already
// integrated on their own, so the objects, their guard word and the destructors are named here
// instead of letting cl emit other _$E copies.
extern uint32_t staticGuard_0041E4B0_0041E4B0;   // 0x00B20B94
extern "C" int __cdecl atexit(void (__cdecl *function)());
extern cRZString greyFont_0041E4B0_0041E4B0;   // 0x00B20B80
void __cdecl Destroy_00A7A260_0041E4B0();
extern cRZString blueFont_0041E4B0_0041E4B0;   // 0x00B20B6C
void __cdecl Destroy_00A7A240_0041E4B0();
extern cRZString greenFont_0041E4B0_0041E4B0;   // 0x00B20B58
void __cdecl Destroy_00A7A220_0041E4B0();
extern cRZString redFont_0041E4B0_0041E4B0;   // 0x00B20B44
void __cdecl Destroy_00A7A200_0041E4B0();
extern cRZString blinkFont_0041E4B0_0041E4B0;   // 0x00B20B30
void __cdecl Destroy_00A7A1E0_0041E4B0();
extern cRZString blackFont_0041E4B0_0041E4B0;   // 0x00B20B1C
void __cdecl Destroy_00A7A1C0_0041E4B0();
extern cRZString titleEnd_0041E4B0_0041E4B0;   // 0x00B20B08
void __cdecl Destroy_00A7A1A0_0041E4B0();
extern cRZString textEnd_0041E4B0_0041E4B0;   // 0x00B20AF4
void __cdecl Destroy_00A7A180_0041E4B0();
extern cRZString blinkEnd_0041E4B0_0041E4B0;   // 0x00B20AE0
void __cdecl Destroy_00A7A160_0041E4B0();
extern cRZString titleFace_0041E4B0_0041E4B0;   // 0x00B20ACC
void __cdecl Destroy_00A7A140_0041E4B0();
extern cRZString blueText_0041E4B0_0041E4B0;   // 0x00B20AB8
void __cdecl Destroy_00A7A120_0041E4B0();
extern cRZString greyText_0041E4B0_0041E4B0;   // 0x00B20AA4
void __cdecl Destroy_00A7A100_0041E4B0();
extern cRZString urgentIcon0_0041E4B0_0041E4B0;   // 0x00B20A90
void __cdecl Destroy_00A7A0E0_0041E4B0();
extern cRZString urgentIcon1_0041E4B0_0041E4B0;   // 0x00B20A7C
void __cdecl Destroy_00A7A0C0_0041E4B0();
extern cRZString urgentIcon2_0041E4B0_0041E4B0;   // 0x00B20A68
void __cdecl Destroy_00A7A0A0_0041E4B0();
extern cRZString urgentIcon3_0041E4B0_0041E4B0;   // 0x00B20A54
void __cdecl Destroy_00A7A080_0041E4B0();
extern cRZString badIcon0_0041E4B0_0041E4B0;   // 0x00B20A40
void __cdecl Destroy_00A7A060_0041E4B0();
extern cRZString badIcon1_0041E4B0_0041E4B0;   // 0x00B20A2C
void __cdecl Destroy_00A7A040_0041E4B0();
extern cRZString badIcon2_0041E4B0_0041E4B0;   // 0x00B20A18
void __cdecl Destroy_00A7A020_0041E4B0();
extern cRZString badIcon3_0041E4B0_0041E4B0;   // 0x00B20A04
void __cdecl Destroy_00A7A000_0041E4B0();
extern cRZString neutralIcon0_0041E4B0_0041E4B0;   // 0x00B209F0
void __cdecl Destroy_00A79FE0_0041E4B0();
extern cRZString neutralIcon1_0041E4B0_0041E4B0;   // 0x00B209DC
void __cdecl Destroy_00A79FC0_0041E4B0();
extern cRZString neutralIcon2_0041E4B0_0041E4B0;   // 0x00B209C8
void __cdecl Destroy_00A79FA0_0041E4B0();
extern cRZString neutralIcon3_0041E4B0_0041E4B0;   // 0x00B209B4
void __cdecl Destroy_00A79F80_0041E4B0();
extern cRZString goodIcon0_0041E4B0_0041E4B0;   // 0x00B209A0
void __cdecl Destroy_00A79F60_0041E4B0();
extern cRZString goodIcon1_0041E4B0_0041E4B0;   // 0x00B2098C
void __cdecl Destroy_00A79F40_0041E4B0();
extern cRZString goodIcon2_0041E4B0_0041E4B0;   // 0x00B20978
void __cdecl Destroy_00A79F20_0041E4B0();
extern cRZString goodIcon3_0041E4B0_0041E4B0;   // 0x00B20964
void __cdecl Destroy_00A79F00_0041E4B0();
#define INIT_STATIC_STRING_0041E4B0(bit, string, text, destroy) \
	if (!(staticGuard_0041E4B0_0041E4B0 & bit)) \
	{ \
		staticGuard_0041E4B0_0041E4B0 |= bit; \
		string.cRZString::cRZString(text); \
		atexit(destroy); \
	}
#pragma code_seg(".text$0041E4B0")
// fills the text pane with the messages of the selected advisor
void cSC4AdvisorUIAdvisorWinProc_0041E4B0::updateBodyTextCtrl()
{
	INIT_STATIC_STRING_0041E4B0(0x1, greyFont_0041E4B0_0041E4B0, "<FONT COLOR=\"#8e9499\"", Destroy_00A7A260_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x2, blueFont_0041E4B0_0041E4B0, "<FONT COLOR=\"#3f4967\"", Destroy_00A7A240_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x4, greenFont_0041E4B0_0041E4B0, "<FONT COLOR=\"#095a22\"", Destroy_00A7A220_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x8, redFont_0041E4B0_0041E4B0, "<FONT COLOR=\"#b00000\"", Destroy_00A7A200_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x10, blinkFont_0041E4B0_0041E4B0, "<BLINK><FONT COLOR=\"#f70a0b\"", Destroy_00A7A1E0_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x20, blackFont_0041E4B0_0041E4B0, "<FONT COLOR=\"#0f0f0f\"", Destroy_00A7A1C0_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x40, titleEnd_0041E4B0_0041E4B0, "</B></FONT>", Destroy_00A7A1A0_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x80, textEnd_0041E4B0_0041E4B0, "</I></FONT>", Destroy_00A7A180_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x100, blinkEnd_0041E4B0_0041E4B0, "</B></FONT></BLINK>", Destroy_00A7A160_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x200, titleFace_0041E4B0_0041E4B0, " FACE=\"StocletITC TT\" SIZE=3><B>", Destroy_00A7A140_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x400, blueText_0041E4B0_0041E4B0, "<FONT COLOR=\"#3f4967\" FACE=\"Arta\" SIZE=3><I>", Destroy_00A7A120_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x800, greyText_0041E4B0_0041E4B0, "<FONT COLOR=\"#8e9499\" FACE=\"Arta\" SIZE=3><I>", Destroy_00A7A100_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x1000, urgentIcon0_0041E4B0_0041E4B0, "<IMG SRC=\"sc4://HTML/46a006b0/14416250\">", Destroy_00A7A0E0_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x2000, urgentIcon1_0041E4B0_0041E4B0, "<IMG SRC=\"sc4://HTML/46a006b0/14416251\">", Destroy_00A7A0C0_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x4000, urgentIcon2_0041E4B0_0041E4B0, "<IMG SRC=\"sc4://HTML/46a006b0/14416252\">", Destroy_00A7A0A0_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x8000, urgentIcon3_0041E4B0_0041E4B0, "<IMG SRC=\"sc4://HTML/46a006b0/14416253\">", Destroy_00A7A080_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x10000, badIcon0_0041E4B0_0041E4B0, "<IMG SRC=\"sc4://HTML/46a006b0/14416254\">", Destroy_00A7A060_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x20000, badIcon1_0041E4B0_0041E4B0, "<IMG SRC=\"sc4://HTML/46a006b0/14416255\">", Destroy_00A7A040_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x40000, badIcon2_0041E4B0_0041E4B0, "<IMG SRC=\"sc4://HTML/46a006b0/14416256\">", Destroy_00A7A020_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x80000, badIcon3_0041E4B0_0041E4B0, "<IMG SRC=\"sc4://HTML/46a006b0/14416257\">", Destroy_00A7A000_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x100000, neutralIcon0_0041E4B0_0041E4B0, "<IMG SRC=\"sc4://HTML/46a006b0/14416258\">", Destroy_00A79FE0_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x200000, neutralIcon1_0041E4B0_0041E4B0, "<IMG SRC=\"sc4://HTML/46a006b0/14416259\">", Destroy_00A79FC0_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x400000, neutralIcon2_0041E4B0_0041E4B0, "<IMG SRC=\"sc4://HTML/46a006b0/1441625A\">", Destroy_00A79FA0_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x800000, neutralIcon3_0041E4B0_0041E4B0, "<IMG SRC=\"sc4://HTML/46a006b0/1441625B\">", Destroy_00A79F80_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x1000000, goodIcon0_0041E4B0_0041E4B0, "<IMG SRC=\"sc4://HTML/46a006b0/1441625C\">", Destroy_00A79F60_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x2000000, goodIcon1_0041E4B0_0041E4B0, "<IMG SRC=\"sc4://HTML/46a006b0/1441625D\">", Destroy_00A79F40_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x4000000, goodIcon2_0041E4B0_0041E4B0, "<IMG SRC=\"sc4://HTML/46a006b0/1441625E\">", Destroy_00A79F20_0041E4B0)
	INIT_STATIC_STRING_0041E4B0(0x8000000, goodIcon3_0041E4B0_0041E4B0, "<IMG SRC=\"sc4://HTML/46a006b0/1441625F\">", Destroy_00A79F00_0041E4B0)

	if (textCtrl)
	{
		textCtrl->Clear();
		textCtrl->BeginUpdate(0x14416264);
		for (std::list<cISC4AdviceMessage_0041E4B0 *>::iterator it = messages.begin(), last = messages.end(); it != last; ++it)
		{
			cISC4AdviceMessage_0041E4B0 *message = *it;
			uint32_t type = message->GetType();
			cRZString titleFont;
			cRZString titleEndTag_0041E4B0(titleEnd_0041E4B0_0041E4B0);
			cRZString icon0;
			cRZString icon1;
			cRZString icon2;
			cRZString icon3;
			cRZString textFont_0041E4B0(blueText_0041E4B0_0041E4B0);
			switch (type)
			{
			case 0:
				titleEndTag_0041E4B0 = blinkEnd_0041E4B0_0041E4B0;
				titleFont = blinkFont_0041E4B0_0041E4B0;
				icon0 = urgentIcon0_0041E4B0_0041E4B0;
				icon1 = urgentIcon1_0041E4B0_0041E4B0;
				icon2 = urgentIcon2_0041E4B0_0041E4B0;
				icon3 = urgentIcon3_0041E4B0_0041E4B0;
				break;
			case 1:
				titleFont = redFont_0041E4B0_0041E4B0;
				icon0 = badIcon0_0041E4B0_0041E4B0;
				icon1 = badIcon1_0041E4B0_0041E4B0;
				icon2 = badIcon2_0041E4B0_0041E4B0;
				icon3 = badIcon3_0041E4B0_0041E4B0;
				break;
			case 2:
			case 3:
			case 4:
				titleFont = blueFont_0041E4B0_0041E4B0;
				icon0 = neutralIcon0_0041E4B0_0041E4B0;
				icon1 = neutralIcon1_0041E4B0_0041E4B0;
				icon2 = neutralIcon2_0041E4B0_0041E4B0;
				icon3 = neutralIcon3_0041E4B0_0041E4B0;
				break;
			case 5:
				titleFont = greenFont_0041E4B0_0041E4B0;
				icon0 = goodIcon0_0041E4B0_0041E4B0;
				icon1 = goodIcon1_0041E4B0_0041E4B0;
				icon2 = goodIcon2_0041E4B0_0041E4B0;
				icon3 = goodIcon3_0041E4B0_0041E4B0;
				break;
			default:
				titleFont = blueFont_0041E4B0_0041E4B0;
				icon0 = neutralIcon0_0041E4B0_0041E4B0;
				icon1 = neutralIcon1_0041E4B0_0041E4B0;
				icon2 = neutralIcon2_0041E4B0_0041E4B0;
				icon3 = neutralIcon3_0041E4B0_0041E4B0;
				break;
			}
			if (!message->IsFlagSet(2))
			{
				titleFont = greyFont_0041E4B0_0041E4B0;
				icon0 = neutralIcon0_0041E4B0_0041E4B0;
				icon1 = neutralIcon1_0041E4B0_0041E4B0;
				icon2 = neutralIcon2_0041E4B0_0041E4B0;
				icon3 = neutralIcon3_0041E4B0_0041E4B0;
				textFont_0041E4B0 = greyText_0041E4B0_0041E4B0;
			}
			cRZString title_0041E4B0(titleFont + titleFace_0041E4B0_0041E4B0 + message->GetTitle()->ToChar() + titleEndTag_0041E4B0);
			cRZString text(textFont_0041E4B0 + message->GetText()->ToChar() + textEnd_0041E4B0_0041E4B0);
			if (type == 7)
				textCtrl->AddMessage(icon0, icon0, text, title_0041E4B0, false, message, icon3, 0, 0x14416264);
			else
			{
				// (read before the arguments are pushed, kept in its own slot)
				bool expanded = message->IsFlagSet(0x20);
				textCtrl->AddMessage(icon2, icon1, text, title_0041E4B0, expanded, message, icon3, 0, 0x14416264);
			}
		}
		textCtrl->EndUpdate(false);
		cIGZWin *main = mainWindow->AsIGZWin()->GetParentWin();
		main->GetChildWindowFromIDRecursive(0xaa1d969d)->SetFlag(2, false);
		main->GetChildWindowFromIDRecursive(0x6a1d96c3)->SetFlag(2, false);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
