// flags: o1
// cGZWinOptGrp: chooses a button, and passes the font colors on to the buttons.
#include "cGZWinOptGrp.h"
#include "cIGZWinBtn.h"

#pragma code_seg(".text$009C7288")
bool cGZWinOptGrp::SetValue(uint32_t id)
{
	cIGZWinBtn *button = 0;
	if (GetChildAs(value, 0x8810, reinterpret_cast<void **>(&button)))
	{
		button->SetBtnFlag(1, false);
		button->Release();
	}
	button = 0;
	bool ok = GetChildAs(id, 0x8810, reinterpret_cast<void **>(&button));
	if (ok)
	{
		value = id;
		button->SetBtnFlag(1, true);
		button->Release();
		PostMsg(notificationTarget, 3, 0x88710F1C, GetID(), value);
		ok = true;
	}
	return ok;
}

#pragma code_seg(".text$009C7543")
bool cGZWinOptGrp::enumfunc_btncolors(cIGZWin *parent, uint32_t id, void *object, void *context)
{
	cIGZWinOptGrp *group = 0;
	if (!parent->QueryInterface(0xA1336CC0, reinterpret_cast<void **>(&group)))
		return false;
	cIGZWinBtn *button = static_cast<cIGZWinBtn *>(object);
	int32_t *colors = static_cast<int32_t *>(context);
	if (group->GetOptGrpFlag(kFlagButtonColor))
	{
		button->SetFontColor(0, colors[kFontColorButton]);
		button->SetFontColor(1, colors[kFontColorButton]);
	}
	else
	{
		button->ClearFontColor(0);
		button->ClearFontColor(1);
	}
	if (group->GetOptGrpFlag(kFlagButtonHoverColor))
	{
		button->SetFontColor(2, colors[kFontColorButtonHover]);
		button->SetFontColor(3, colors[kFontColorButtonHover]);
	}
	else
	{
		button->ClearFontColor(2);
		button->ClearFontColor(3);
	}
	if (group->GetOptGrpFlag(kFlagButtonDisabledColor))
	{
		button->SetFontColor(4, colors[kFontColorButtonDisabled]);
		button->SetFontColor(5, colors[kFontColorButtonDisabled]);
	}
	else
	{
		button->ClearFontColor(4);
		button->ClearFontColor(5);
	}
	group->Release();
	return true;
}
#pragma code_seg()
