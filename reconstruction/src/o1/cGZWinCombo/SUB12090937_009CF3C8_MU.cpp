// flags: o1
// cGZWinCombo: shows the strings in a list box below, waits for a choice and selects it.
#include "cGZWinCombo.h"
#include "cGZWinListBox.h"
#include "cIGZFont.h"
#include "cIGZWinMgr.h"

#pragma code_seg(".text$009CF3C8")
bool cGZWinCombo::do_drop_down()
{
	cGZWinListBox *listBox = 0;
	if (!droppedDown)
		listBox = new cGZWinListBox(true);
	if (!listBox)
		return false;
	static_cast<cGZWin *>(listBox)->AddRef();
	arrowFrameX = arrowImageLeft + arrowWidth * 2;
	droppedDown = true;
	InvalidateSelfAndParents();
	int32_t width = areaAbsolute.right - areaAbsolute.left;
	if (comboFlags & kFlagFitWidth)
	{
		if (stringWidthDirty)
		{
			maxStringWidth = 0;
			for (std::list<cRZString>::iterator it = strings.begin(); it != strings.end(); ++it)
			{
				const cRZString *text = &*it;
				int32_t textWidth = font->GetStringWidth(text->data(), text->size());
				if (maxStringWidth < textWidth)
					maxStringWidth = textWidth;
			}
			stringWidthDirty = false;
		}
		if (width < maxStringWidth + 8)
			width = maxStringWidth + 8;
		int32_t limit;
		if (GetMainWindow())
			limit = GetMainWindow()->GetW() - 0x10;
		else
			limit = 0x400;
		if (width > limit)
			width = limit;
	}
	cIGZWinListBox *list = listBox;
	list->AsIGZWin()->SetID(kListBoxID);
	cIGZWin *listWindow = list->AsIGZWin();
	int32_t top = areaAbsolute.bottom;
	int32_t left = areaAbsolute.left;
	listWindow->SetArea(left, top, width + left, GetH() + top);
	list->AsIGZWin()->SetFillColor(GetFillColor());
	list->SetObj10(font);
	if (fontColors[kFontColorNormal] != kColorNotSet)
		list->SetColorIdx(0, fontColors[kFontColorNormal]);
	if (fontColors[kFontColorDisabled] != kColorNotSet)
		list->SetColorIdx(1, fontColors[kFontColorDisabled]);
	if (fontColors[kFontColorHighlighted] != kColorNotSet)
		list->SetColorIdx(2, fontColors[kFontColorHighlighted]);
	list->SetFlag35(true);
	list->SetColors2(dropDownOutlineColor, dropDownOutlineColor);
	list->SetColorC(highlightColor);
	list->SetAlpha(highlightFillAlpha);
	list->SetBytes54(0, 0);
	list->SetBytes56(textGutterX, textGutterY);
	list->AsIGZWin()->SetFlag(0x10000, false);
	for (std::list<cRZString>::iterator it = strings.begin(); it != strings.end(); ++it)
		list->Slot07(&*it, -2, 0);   // adds the string at the end
	list->AsIGZWin()->SetFlag(0x10000, true);
	list->SelectItem(selection, false);
	cIGZWinMgr *mgr = GetWindowManager();
	int32_t chosen = mgr->DoModalWin(list->AsIGZWin());
	SetSelection(chosen, true);
	listBox->Shutdown();
	static_cast<cGZWin *>(listBox)->Release();
	arrowFrameX = arrowWidth + arrowImageLeft;
	droppedDown = false;
	InvalidateSelfAndParents();
	return true;
}
#pragma code_seg()
