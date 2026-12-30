#include <string>
#define GZ_UNKNOWN_NOVTABLE
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"

class cIGZButtonImage_004BB590 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c(int state) = 0;
};

class cIGZImageSource_004BB590 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10_004BB590() = 0;
	virtual bool HasImage(const char *name) = 0;   // +0x14
	virtual void vfn_0x18_004BB590() = 0;
	virtual bool GetImage(const char *name, void **image) = 0;   // +0x1c
};

class cButtonSkin_004BB590
{
public:
	void Load(const char *prefix);

private:
	char pad_0x00[0x70];
	cRZAutoRefCount<cIGZImageSource_004BB590> images;       // +0x70
	cRZString name;                                // +0x74
	uint32_t field_0x88;
	bool loaded;                                   // +0x8c
	bool hasButtonTrigger;                         // +0x8d
	bool hasTrigger;                               // +0x8e
	cRZAutoRefCount<cIGZButtonImage_004BB590> button;       // +0x90
	cRZAutoRefCount<cIGZButtonImage_004BB590> control;      // +0x94
	cRZAutoRefCount<cIGZButtonImage_004BB590> single;       // +0x98
	cRZAutoRefCount<cIGZButtonImage_004BB590> active;       // +0x9c
	cRZAutoRefCount<cIGZButtonImage_004BB590> inactive;     // +0xa0
};

#pragma code_seg(".text$004BB590")
void cButtonSkin_004BB590::Load(const char *prefix)
{
	name = prefix;
	hasButtonTrigger = images->HasImage((name + "_button_trigger").c_str());
	hasTrigger = images->HasImage((name + "_trigger").c_str());

	bool found = hasButtonTrigger || hasTrigger;
	found = images->GetImage((name + "_button").c_str(), button.AsPPVoid()) || found;
	found = images->GetImage((name + "_single").c_str(), single.AsPPVoid()) || found;
	found = images->GetImage((name + "_control").c_str(), control.AsPPVoid()) || found;
	found = images->GetImage((name + "_active").c_str(), active.AsPPVoid()) || found;
	found = images->GetImage((name + "_inactive").c_str(), inactive.AsPPVoid()) || found;
	loaded = found;

	if (button)
		button->vfn_0x0c(0);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
