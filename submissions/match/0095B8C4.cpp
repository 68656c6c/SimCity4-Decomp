// flags: o1
// cClassFA450242 (COM class FA450242, inferred role: the GZWin host that registers all window classes), constructor.
// Three interfaces, vtables at +0, +4 and +8.
#include "gzcom.h"

class cIGZNameService : public cIGZUnknown {};
extern cIGZNameService *gNameService;   // 0x00B63588
class cICOMLib
{
public:
	virtual void s0(); virtual void s1(); virtual void s2();
	virtual bool GetClassObject(uint32_t clsid, uint32_t iid, void **out);   // slot 3
};
cICOMLib *GZCOM();   // 0x0090DDF1

void Register_GZWinBase();
void Register_GZWinFlatRect();
void Register_GZWinText();
void Register_GZWinTextEdit();
void Register_GZWinListBox();
void Register_GZWinCombo();
void Register_GZWinBtn();
void Register_GZWinBMP();
void Register_GZWinSlider();
void Register_GZWinScrollbar();
void Register_GZWinLineInput();
void Register_GZWinOptGrp();
void Register_GZWinSpinner();
void Register_GZWinOutline();
void Register_GZWinTextTicker();
void Register_GZWinFileBrowser();
void Register_GZWinTreeView();
void Register_GZWinFolders();
void Register_GZWinGrid();
void Register_GZWinCustom();
void Register_SC3WinGen();


class __declspec(novtable) cInterfaceA_0095B8C4
{
public:
	virtual void MethodA();
};

class cInterfaceB_0095B8C4
{
public:
	virtual void MethodB();
};

class cInterfaceC_0095B8C4
{
public:
	virtual void MethodC();
};

struct tUnknownPtr_0095B8C4
{
	tUnknownPtr_0095B8C4() : object(0) {}
	cIGZUnknown *object;
};

class cClassFA450242 : public cInterfaceA_0095B8C4, public cInterfaceB_0095B8C4, public cInterfaceC_0095B8C4
{
public:
	cClassFA450242();
	virtual void MethodA();
	virtual void MethodB();
	virtual void MethodC();

private:
	uint32_t refCount;            // +0x0c
	tUnknownPtr_0095B8C4 f10;
	tUnknownPtr_0095B8C4 f14;
	tUnknownPtr_0095B8C4 f18;
	bool f1c;
};

#pragma code_seg(".text$0095B8C4")
cClassFA450242::cClassFA450242()
	: refCount(0), f1c(false)
{
	if (gNameService == 0)
	{
		GZCOM()->GetClassObject(0xba2e7954, 0x1a2bdebb, (void **)&gNameService);
		if (gNameService)
		{
			Register_GZWinBase();
			Register_GZWinFlatRect();
			Register_GZWinText();
			Register_GZWinTextEdit();
			Register_GZWinListBox();
			Register_GZWinCombo();
			Register_GZWinBtn();
			Register_GZWinBMP();
			Register_GZWinSlider();
			Register_GZWinScrollbar();
			Register_GZWinLineInput();
			Register_GZWinOptGrp();
			Register_GZWinSpinner();
			Register_GZWinOutline();
			Register_GZWinTextTicker();
			Register_GZWinFileBrowser();
			Register_GZWinTreeView();
			Register_GZWinFolders();
			Register_GZWinGrid();
			Register_GZWinCustom();
			Register_SC3WinGen();
		}
	}
	else
		gNameService->AddRef();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/o1/cGZLegacyControl/ClassFA450242.cpp
// replaces-volatile: constructor with three real base classes
