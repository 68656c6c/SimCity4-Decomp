#include "cIGZWin.h"
#include "cSC4MySim.h"
#include "cSLString.h"

// the picture of a resource (SLBuffer.cpp), 0x30 bytes; no shared header yet
class cSLBuffer_00429590
{
public:
	cSLBuffer_00429590(const cGZPersistResourceKey &key, int32_t colorType, int32_t unknown);   // 0x00602B00
	virtual ~cSLBuffer_00429590();     // 0x00602BE0
	cIGZBuffer *buffer;
	char pad_0x08[0x30 - 0x08];
};

// cSC4WinCalloutBox, 0x1B4 bytes
class cSC4WinCalloutBox_00429590
{
public:
	cSC4WinCalloutBox_00429590();           // 0x00799DD0
	char pad_0x00[0x1B4];
};

extern cIGZWin *DAT_00b43dc8;

#pragma code_seg(".text$00429590")
void cSC4MySim::ShowResidence()
{
	cRZString text;
	if (!mState || !mResidence)
		return;
	cRZAutoRefCount<cISC4WinCalloutBox> *box = &mResidenceBox;
	if (!*box)
	{
		*box = (cISC4WinCalloutBox *)new cSC4WinCalloutBox_00429590;
		(*box)->SetTextFontStyle(0xa85f1a83);
		(*box)->SetIcon(0);
		cGZPersistResourceKey key(0x856ddbac, 0x46a006b0, 0x14416190);
		cSLBuffer_00429590 background(key, 1, 0);
		if (background.buffer)
			(*box)->SetBackgroundImage(background.buffer, -1, -1);
		cIGZWin *mainWindow = DAT_00b43dc8;
		mainWindow->ChildAdd((*box)->AsIGZWin());
	}
	UpdateResidence();
	cSLString format(0xea231e96, 0xea4018d3, true);
	const char *name = GetPersonalName()->ToChar();
	text.Sprintf(format.ToChar(), name);
	(*box)->SetText(text);
	(*box)->AsIGZWin()->ShowWindow();
	(*box)->AsIGZWin()->SendToBack();
	mResidenceShown = true;
}
