// flags: o1
// cGZWinHTML: the constructor and InternalSetDocument.
#include <algorithm>
#include "cGZWinHTML.h"
#include "cHTMLDocument.h"

void OnRefreshTimer(void *window);   // 0x008FA31D

#pragma code_seg(".text$008FBC38")
cGZWinHTML::cGZWinHTML()
	: document(0),
	  rect154(0, 0, 0, 0),
	  linkCursor(0), normalCursor(0),
	  htmlFlags(0xFA), gutterLeft(4), gutterTop(4), gutterRight(22), gutterBottom(4), unknown194(10),
	  unknown198(1), unknown19C(0), unknown1A0(1), verticalBar(0), horizontalBar(0), verticalBarImage(0), horizontalBarImage(0),
	  verticalBarImageArea(0, 0, 0, 0), horizontalBarImageArea(0, 0, 0, 0),
	  borderColor(0), imageFactory(0),
	  webSystem(0), documentState(0)
{
	cGZWinHTML::SetFillColor(0xc0, 0xc0, 0xc0);
	std::fill(textSizes, textSizes + 7, 0);
}

#pragma code_seg(".text$008FBDE4")
bool cGZWinHTML::InternalSetDocument(const std::string &text, const cRZString &baseURLText)
{
	cHTMLDocument *newDocument = new cHTMLDocument;
	newDocument->AddRef();
	newDocument->Init(this, webSystem, baseURLText);
	if (textSizes[0])
		newDocument->SetFontSizeTable(textSizes, 7);
	// the string is a named object and the negated result has its own byte slot (0x8FBE42-0x8FBE5E)
	bool failed;
	{
		cRZString content(text);
		failed = !newDocument->ParseSGMLElements(content);
	}
	if (failed)
	{
		newDocument->Release();
		return false;
	}

	documentLock.Lock();
	if (newDocument->IsBlinkingPresent())
	{
		if (!refreshTimer.IsRunning())
		{
			refreshTimer.SetCallbackFunction(OnRefreshTimer, this);
			refreshTimer.StartPeriodic(500, 0);
		}
	}
	else if (refreshTimer.IsRunning())
		refreshTimer.Stop();

	SetBaseURL(baseURLText);
	layout.r1 = layout.r0;
	layout.r1.Offset(-layout.r0.left, -layout.r0.top);
	if (document)
	{
		document->Shutdown();
		document->Release();
		document = 0;
	}
	document = newDocument;
	layout.document = newDocument;
	currentURL = newURL;
	RemoveScrollBar(true, true);
	documentLock.Unlock();
	return true;
}
#pragma code_seg()
