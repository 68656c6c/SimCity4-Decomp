// flags: o1
// cGZWinSpinner: construction, input, and the small methods of the interface.
#include "cGZWinSpinner.h"
#include "cIGZWinCtrlMgr.h"

#pragma code_seg(".text$009C4745")
bool cGZWinSpinner::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0x612CE0C3)
	{
		*outPtr = static_cast<cIGZWinSpinner *>(this);
		AddRef();
		return true;
	}
	return cGZWin::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$009C4772")
bool cGZWinSpinner::GetButtonImageArea(cRZRect &imageArea)
{
	imageArea = buttonImageArea;
	return true;
}

#pragma code_seg(".text$009C47B8")
bool cGZWinSpinner::GZOnCaptureChanged(cIGZWin *oldCapture, cIGZWin *newCapture)
{
	if (newCapture != this)
	{
		pressedButton = 0;
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009C48C0")
bool cGZWinSpinner::GetSpinnerType(int32_t &type) const
{
	type = spinnerType;
	return true;
}

#pragma code_seg(".text$009C48CE")
int32_t cGZWinSpinner::GetValue()
{
	return value;
}

#pragma code_seg(".text$009C48D2")
bool cGZWinSpinner::SetMinMax(int32_t min, int32_t max)
{
	minValue = min;
	maxValue = max;
	return true;
}

#pragma code_seg(".text$009C48E5")
bool cGZWinSpinner::GetMinMax(int32_t &min, int32_t &max)
{
	min = minValue;
	max = maxValue;
	return true;
}

#pragma code_seg(".text$009C48FC")
bool cGZWinSpinner::SetStepSize(int32_t newStep)
{
	stepSize = newStep;
	return true;
}

#pragma code_seg(".text$009C4908")
bool cGZWinSpinner::GetStepSize(int32_t &outStep)
{
	outStep = stepSize;
	return true;
}

#pragma code_seg(".text$009C4950")
bool cGZWinSpinner::GetFontStyle(uint32_t &style)
{
	style = fontStyle;
	return true;
}

#pragma code_seg(".text$009C49C2")
bool cGZWinSpinner::GetFontColor(int32_t index, cRZColor &color)
{
	uint32_t packed = fontColors[index].value;
	if (packed != kColorNotSet)
	{
		color.value = packed;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C4995")
bool cGZWinSpinner::GetFontColor(int32_t index, uint32_t &nativeColor)
{
	uint32_t packed = fontColors[index].value;
	if (packed != kColorNotSet)
	{
		nativeColor = ConvertPackedRGBToNative(packed);
		return true;
	}
	return false;
}

#pragma code_seg(".text$009C49E0")
bool cGZWinSpinner::ClearFontColor(int32_t index)
{
	SetFontColor(index, static_cast<uint32_t>(kColorNotSet));
	return true;
}

#pragma code_seg(".text$009C4A5F")
bool cGZWinSpinner::GetGutters(uint8_t &x, uint8_t &y) const
{
	x = gutterX;
	y = gutterY;
	return true;
}

#pragma code_seg(".text$009C4B03")
bool cGZWinSpinner::GetOutlineColor(int32_t index, cRZColor &color)
{
	color.value = outlineColors[index].value;
	return true;
}

#pragma code_seg(".text$009C4E28")
bool cGZWinSpinner::GetButtonImage(cIGZBuffer *&image)
{
	image = buttonImage;
	return true;
}

#pragma code_seg(".text$009C521A")
bool cGZWinSpinner::SetGutters(uint8_t x, uint8_t y)
{
	gutterX = x;
	gutterY = y;
	requery_area();
	return true;
}

#pragma code_seg(".text$009C594E")
bool cGZWinSpinner::SetFontColor(int32_t index, cRZColor color)
{
	if (fontColors[index].value != color.value)
	{
		fontColors[index].value = color.value;
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009C495E")
bool cGZWinSpinner::SetFontColor(int32_t index, uint32_t nativeColor)
{
	uint32_t packed = ConvertNativeToPackedRGB(nativeColor);
	if (fontColors[index].value != packed)
	{
		fontColors[index].value = packed;
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009C4ADF")
bool cGZWinSpinner::SetOutlineColor(int32_t index, const cRZColor &color)
{
	outlineColors[index].value = color.value;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C4BBC")
void cGZWinSpinner::requery_area()
{
	cRZRect area = *GetArea();
	SetArea(area.left, area.top, area.right, area.bottom);
}

#pragma code_seg(".text$009C4CD5")
bool cGZWinSpinner::Shutdown()
{
	HideWindow();
	buttonImage = 0;
	font = 0;
	return cGZWin::Shutdown();
}

#pragma code_seg(".text$009C4786")
bool cGZWinSpinner::GZOnMouseUpL(int32_t x, int32_t y, uint32_t flags)
{
	repeatDelay = 0x190;
	if (hoverButton == kMouseElsewhere)
		GZReleaseCapture();
	pressedButton = 0;
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C47D2")
bool cGZWinSpinner::GZOnKeyDown(uint32_t key, uint32_t modifiers)
{
	switch (key)
	{
	case 0x23:   // end
		SetValue(maxValue);
		break;
	case 0x24:   // home
		SetValue(minValue);
		break;
	case 0x26:   // up
		SetValue(stepSize + value);
		break;
	case 0x28:   // down
		SetValue(value - stepSize);
		break;
	default:
		return SendMsg(notificationTarget, 5, key, modifiers, 0);
	}
	return true;
}

#pragma code_seg(".text$009C5141")
bool cGZWinSpinner::SetSpinnerType(int32_t type)
{
	if (type != kTypeButtonsOnly)
	{
		if (type <= kTypeButtonsOnly || type > kTypeButtonsLeft)
			return false;
		if (!font)
			SetFontStyle(fontStyle);
	}
	spinnerType = type;
	requery_area();
	return true;
}

#pragma code_seg(".text$009C517B")
bool cGZWinSpinner::SetValue(int32_t newValue)
{
	if (newValue < minValue)
		newValue = minValue;
	if (newValue > maxValue)
		newValue = maxValue;
	bool changed = value != newValue;
	value = newValue;
	if (changed)
	{
		set_caption_from_value();
		SendMsg(notificationTarget, 0x682876C9, GetID(), value, 0);
	}
	return true;
}

#pragma code_seg(".text$009C51DB")
bool cGZWinSpinner::SetFont(cIGZFont *newFont)
{
	if (newFont != font)
	{
		font = newFont;
		if (font)
			lineHeight = (int16_t)font->CharHeight(0, 0);
		requery_area();
	}
	return true;
}

#pragma code_seg(".text$009C4916")
bool cGZWinSpinner::SetFontStyle(uint32_t style)
{
	fontStyle = style;
	if (IsInitialized())
	{
		cIGZFont *newFont = RZGetWinCtrlMgr()->SystemFont(fontStyle);
		if (newFont)
			SetFont(newFont);
	}
	return true;
}

#pragma code_seg(".text$009C49F3")
bool cGZWinSpinner::SetTextAlignment(int32_t newAlignment)
{
	switch (newAlignment)
	{
	case 2:
		textAlignment = 2;
		break;
	case 1:
		textAlignment = 1;
		break;
	case 0:
		textAlignment = 0;
		break;
	default:
		return false;
	}
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C4A76")
bool cGZWinSpinner::GetOutlineColors(uint32_t &left, uint32_t &top, uint32_t &right, uint32_t &bottom)
{
	left = ConvertPackedRGBToNative(outlineColors[0].value);
	top = ConvertPackedRGBToNative(outlineColors[1].value);
	right = ConvertPackedRGBToNative(outlineColors[2].value);
	bottom = ConvertPackedRGBToNative(outlineColors[3].value);
	return true;
}

#pragma code_seg(".text$009C5238")
bool cGZWinSpinner::SetOutlineColors(uint32_t left, uint32_t top, uint32_t right, uint32_t bottom)
{
	outlineColors[0].value = ConvertNativeToPackedRGB(left);
	outlineColors[1].value = ConvertNativeToPackedRGB(top);
	outlineColors[2].value = ConvertNativeToPackedRGB(right);
	outlineColors[3].value = ConvertNativeToPackedRGB(bottom);
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C4DD7")
bool cGZWinSpinner::SetButtonImage(cIGZBuffer *image)
{
	buttonImage = image;
	calc_image_area();
	requery_area();
	return true;
}

#pragma code_seg(".text$009C4E00")
bool cGZWinSpinner::SetButtonImageArea(const cRZRect &imageArea)
{
	buttonImageArea = imageArea;
	calc_image_area();
	requery_area();
	return true;
}

#pragma code_seg(".text$009C4D72")
bool cGZWinSpinner::SetImage(cIGZBuffer *image, cRZRect *imageArea)
{
	buttonImage = image;
	if (imageArea)
	{
		spinnerFlags |= kFlagImageArea;
		cRZRect copy(imageArea->left, imageArea->top, imageArea->right, imageArea->bottom);
		buttonImageArea = copy;
	}
	else
		spinnerFlags &= ~kFlagImageArea;
	calc_image_area();
	requery_area();
	return true;
}

#pragma code_seg(".text$009C5073")
bool cGZWinSpinner::GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags)
{
	calc_mouse_pos(pressedButton, x, y);
	repeatDelay = 0x190;
	timer.Restart();
	int32_t button = pressedButton;
	if (button == kMouseUpButton)
		SetValue(stepSize + value);
	else if (button == kMouseDownButton)
		SetValue(value - stepSize);
	InvalidateSelfAndParents();
	return true;
}

#pragma code_seg(".text$009C50E3")
bool cGZWinSpinner::GZOnMouseMove(int32_t x, int32_t y, uint32_t flags)
{
	int32_t old = hoverButton;
	calc_mouse_pos(hoverButton, x, y);
	if (pressedButton)
	{
		if (old != hoverButton)
		{
			repeatDelay = 0x190;
			InvalidateSelfAndParents();
		}
	}
	else if (old != hoverButton)
	{
		if (hoverButton == kMouseElsewhere)
			GZReleaseCapture();
		else
			GZSetCapture();
		InvalidateSelfAndParents();
	}
	return true;
}

#pragma code_seg(".text$009C5459")
cGZWinSpinner::~cGZWinSpinner()
{
	cGZWinSpinner::Shutdown();
}

#pragma code_seg(".text$009C5327")
cGZWinSpinner::cGZWinSpinner()
	: spinnerType(kTypeButtonsOnly), timer(4), repeatDelay(0x190), pressedButton(0), hoverButton(0), minValue(0),
	  maxValue(0), value(0), stepSize(1), fontStyle(0x68963C4C), lineHeight(0), textAlignment(2),
	  buttonImageArea(0, 0, 0, 0), imageLeft(0), imageTop(0), buttonWidth(0), buttonHeight(0),
	  gutterX(4), gutterY(1)
{
	outlineColors[0].value = 0;
	outlineColors[1].value = 0;
	outlineColors[2].value = 0;
	outlineColors[3].value = 0;
	maxButtonWidth = 0x10;
	minButtonWidth = 8;
	spinnerFlags = kFlagCaptionFromValue;
	for (int i = 0; i < kFontColorCount; i++)
		fontColors[i].value = kColorNotSet;
}

#pragma code_seg()
