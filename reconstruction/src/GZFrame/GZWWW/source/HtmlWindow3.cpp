// flags: o1
// cGZWinHTML: creation, destructor and the small URL and document methods.
#include <string>
#include "cGZWinHTML.h"
#include "cHTMLDocument.h"

uint32_t GetClassID8FA317();                  // 0x008FA317
void OnRefreshTimer(void *window);            // 0x008FA31D
cIGZUnknown *CreateClass8FBDBD();             // 0x008FBDBD

#pragma code_seg(".text$008FA317")
uint32_t GetClassID8FA317()
{
	return 0xAA12E5F5;
}

#pragma code_seg(".text$008FA31D")
void OnRefreshTimer(void *window)
{
	static_cast<cGZWinHTML *>(window)->InvalidateSelfAndParents();
}

#pragma code_seg(".text$008FBBB9")
bool cGZWinHTML::SetBaseURL(const cRZString &url)
{
	cRZURL parsed(url);
	baseURL = parsed;
	return true;
}

#pragma code_seg(".text$008FBBF7")
bool cGZWinHTML::SetURL(const cRZString &url, bool reload)
{
	cRZURL parsed(url);
	return SetURL(parsed, reload);
}

#pragma code_seg(".text$008FC0C5")
bool cGZWinHTML::GetDocument(std::string &text)
{
	const cRZString &source = document->GetDocument();
	unsigned length = source.Strlen();
	const char *data = source.Data();
	text.assign(data, data + length);
	return true;
}

#pragma code_seg(".text$008FB6B2")
cGZWinHTML::~cGZWinHTML()
{
	cGZWinHTML::Shutdown();
}

#pragma code_seg(".text$008FBDBD")
cIGZUnknown *CreateClass8FBDBD()
{
	return static_cast<cIGZWinHTML *>(new cGZWinHTML);
}

#pragma code_seg()
