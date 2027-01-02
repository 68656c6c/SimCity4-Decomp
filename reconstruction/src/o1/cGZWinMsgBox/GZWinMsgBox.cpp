// flags: o1
// The message box; class and members in cGZWinMsgBox.h.
#include "gzcom.h"
#include "cGZWinMsgBox.h"
#include "cIGZWinMgr.h"

#pragma code_seg(".text$009CD88C")
bool cGZWinMsgBox::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x57C)
		return cGZWinDlg::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinMsgBox *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009CD8B9")
bool cGZWinMsgBox::Shutdown()
{
	if (defaultButton)
	{
		defaultButton->Release();
		defaultButton = 0;
	}
	if (cancelButton)
	{
		cancelButton->Release();
		cancelButton = 0;
	}
	if (titleText)
	{
		titleText->Release();
		titleText = 0;
	}
	if (messageText)
	{
		messageText->Release();
		messageText = 0;
	}
	SetFlag(1, false);
	PrivateBuffer(false);
	return cGZWin::Shutdown();
}

#pragma code_seg(".text$009CD9A8")
bool cGZWinMsgBox::GZOnKeyDown(uint32_t key, uint32_t modifiers)
{
	switch (key)
	{
	case 0xD:
		GZOnCommand(0x287259F6, 0x5301814A);
		break;
	case 0x73:
		if (!(modifiers & 4))
			break;
	case 0x1B:
		GZOnCommand(0x287259F6, 0x53018147);
		break;
	}
	return true;
}

#pragma code_seg(".text$009CD9E2")
bool cGZWinMsgBox::GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags)
{
	SetMemberA0(x, z);
	SetFlag(0x400, true);
	GZSetCapture();
	return true;
}

#pragma code_seg(".text$009CDA10")
bool cGZWinMsgBox::GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags)
{
	if (GetFlag(0x400))
	{
		GZReleaseCapture();
		SetFlag(0x400, false);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009CDA45")
bool cGZWinMsgBox::GZOnMouseMove(int32_t x, int32_t z, uint32_t flags)
{
	if (GetFlag(0x400))
		GZWinOffset(x - unknownA0, z - unknownA4);
	return true;
}

#pragma code_seg(".text$009CDA7F")
bool cGZWinMsgBox::GZOnCommand(uint32_t command, uint32_t data)
{
	if (command != 0x287259F6)
		return false;
	GetWindowManager()->GZWinMsgPost(0xF, (uint32_t)(cGZWin *)this, data);
	return true;
}

#pragma code_seg(".text$009CDAAB")
cIGZWin *cGZWinMsgBox::AsIGZWin()
{
	return this;
}

#pragma code_seg(".text$009CDAB2")
bool cGZWinMsgBox::CreateDlgTitle(const cIGZString &text, const cIGZString &caption, uint32_t flags)
{
	static_cast<cIGZString &>(this->text) = text;
	SetCaption(caption);
	style = flags;
	defaultButton = 0;
	cancelButton = 0;
	titleText = 0;
	messageText = 0;
	image = 0;
	return true;
}

#pragma code_seg(".text$009CDAF1")
bool cGZWinMsgBox::CreateDlgText(const cIGZString &text, uint32_t flags)
{
	static_cast<cIGZString &>(this->text) = text;
	style = flags;
	defaultButton = 0;
	cancelButton = 0;
	titleText = 0;
	messageText = 0;
	titleFill = 0;
	image = 0;
	return true;
}

// (inline: the destructor below expands it)
#pragma code_seg(".text$009CDB21")
inline bool cGZWinMsgBox::DestroyDlg()
{
	return Shutdown();
}

#pragma code_seg(".text$009CDB2C")
void cGZWinMsgBox::SetTitleFill(uint32_t color)
{
	titleFill = color;
}

#pragma code_seg(".text$009CDB36")
void cGZWinMsgBox::SetTitleFillRGB(uint8_t red, uint8_t green, uint8_t blue)
{
	titleFill = MakeFillColor(red, green, blue);
}

#pragma code_seg(".text$009CDBA5")
cGZWinMsgBox::cGZWinMsgBox()
{
	style = 0;
	titleFill = 0;
	defaultButton = 0;
	cancelButton = 0;
	titleText = 0;
	messageText = 0;
	image = 0;
	titleFill = cGZWin::MakeFillColor(0x7C, 0x90, 0xFF);
}

#pragma code_seg(".text$009CDC23")
cIGZWinText *cGZWinMsgBox::GetTitleText()
{
	return titleText;
}

#pragma code_seg(".text$009CDC27")
cIGZWinText *cGZWinMsgBox::GetMessageText()
{
	return messageText;
}

// closes the dialog; the text and the window base clean up after themselves
#pragma code_seg(".text$009CDC6D")
cGZWinMsgBox::~cGZWinMsgBox()
{
	DestroyDlg();
}

#pragma code_seg()
