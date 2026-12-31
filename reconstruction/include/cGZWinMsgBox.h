#ifndef SC4_CGZWINMSGBOX_H
#define SC4_CGZWINMSGBOX_H
// cGZWinMsgBox (Mac name; class 0x00000593, constructor 0x009CDBA5): a modal message box on cGZWinDlg, with cIGZWinMsgBox (0x57C) at +0xDC.
// Vtables 0x00AE2648 (window), 0x00AE2638 (cIGZWinDlg), 0x00AE2604 (cIGZWinMsgBox, 13 slots). create_and_add_button: the Mac build;
// the names of the slots of cIGZWinMsgBox and of the members are ours.
#include "cGZWinDlg.h"
#include "cIGZBuffer.h"
#include "cIGZWinBtn.h"
#include "cIGZWinText.h"
#include "cRZString.h"

class cIGZWinMsgBox : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
	virtual bool CreateDlgText(const cIGZString &text, uint32_t flags) = 0;
	virtual bool CreateDlgTitle(const cIGZString &text, const cIGZString &caption, uint32_t flags) = 0;
	virtual bool DestroyDlg() = 0;
	virtual void SetTitleFillRGB(uint8_t red, uint8_t green, uint8_t blue) = 0;
	virtual void SetTitleFill(uint32_t color) = 0;
	virtual cIGZWinBtn *GetDefaultButton() = 0;   // slot 9; the types of slots 9 to 12: Init, 0x009CE00B, stores what CreateButton and CreateLabel return
	virtual cIGZWinBtn *GetCancelButton() = 0;
	virtual cIGZWinText *GetTitleText() = 0;
	virtual cIGZWinText *GetMessageText() = 0;   // slot 12
};

class cGZWinMsgBox : public cGZWinDlg, public cIGZWinMsgBox
{
public:
	cGZWinMsgBox();   // 0x009CDBA5
	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009CD88C
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();   // 0x009CE00B
	virtual bool Shutdown();   // 0x009CD8B9
	virtual bool GZPaint();   // 0x009CD92E
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x009CD9A8
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);   // 0x009CD9E2
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);   // 0x009CDA10
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);   // 0x009CDA45
	virtual bool GZOnCommand(uint32_t command, uint32_t data);   // 0x009CDA7F
	virtual ~cGZWinMsgBox();   // 0x009CDC6D
	virtual cIGZWin *AsIGZWin();   // 0x009CDAAB
	virtual bool CreateDlgText(const cIGZString &text, uint32_t flags);   // 0x009CDAF1
	virtual bool CreateDlgTitle(const cIGZString &text, const cIGZString &caption, uint32_t flags);   // 0x009CDAB2
	virtual bool DestroyDlg();   // 0x009CDB21
	virtual void SetTitleFillRGB(uint8_t red, uint8_t green, uint8_t blue);   // 0x009CDB36
	virtual void SetTitleFill(uint32_t color);   // 0x009CDB2C
	virtual cIGZWinBtn *GetDefaultButton();   // 0x009D8564
	virtual cIGZWinBtn *GetCancelButton();   // 0x009D858F
	virtual cIGZWinText *GetTitleText();   // 0x009CDC23
	virtual cIGZWinText *GetMessageText();   // 0x009CDC27
	cIGZWinBtn *create_and_add_button(uint32_t id);   // 0x009CDCA2

protected:
	cRZString text;              // +0xE0
	uint32_t style;              // +0xF4, the low half selects the buttons
	uint32_t titleFill;          // +0xF8
	cIGZWinBtn *defaultButton;   // +0xFC
	cIGZWinBtn *cancelButton;    // +0x100
	cIGZWinText *titleText;      // +0x104
	cIGZWinText *messageText;    // +0x108
	cIGZBuffer *image;           // +0x10C
	uint32_t frameA;             // +0x110
	uint32_t frameB;             // +0x114
};

#endif
