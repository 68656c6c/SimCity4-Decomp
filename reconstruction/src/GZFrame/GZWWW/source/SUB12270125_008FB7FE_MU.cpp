// flags: o1
// cGZWinHTML::GZOnKeyDown: offers the key to the notification target first, then scrolls the document (Home/End, Page Up/Down and
// the arrows, when scrolling is on) or reloads the page on Ctrl+R.
#include "cGZWinHTML.h"
#include "cHTMLBODY.h"
#include "cHTMLDocument.h"

#pragma code_seg(".text$008FB7FE")
bool cGZWinHTML::GZOnKeyDown(uint32_t key, uint32_t modifiers)
{
	bool shift = modifiers & 1;
	bool alt = (modifiers >> 2) & 1;
	bool control = (modifiers >> 1) & 1;
	cGZMessage msg;
	msg.type = kMessageKeyDown;
	msg.data1 = reinterpret_cast<uint32_t>(static_cast<cIGZWin *>(this));
	msg.data2 = key;
	msg.data3 = modifiers;
	if (SendMsg(notificationTarget, msg))
		return true;
	if (document && document->GetBody())
	{
		cHTMLBODY *body = document->GetBody();
		switch (key)
		{
		case 0x24:   // Home
			if ((htmlFlags & kKeyboardScroll) && (layout.r1.top != 0 || layout.r1.left != 0))
			{
				int height = layout.r1.Height();
				int width = layout.r1.Width();
				layout.r1.top = 0;
				layout.r1.bottom = layout.r1.top + height;
				layout.r1.left = 0;
				layout.r1.right = layout.r1.left + width;
				break;
			}
			return true;
		case 0x23:   // End
			if ((htmlFlags & kKeyboardScroll) && layout.r1.bottom != body->area.bottom)
			{
				int height = layout.r1.Height();
				layout.r1.top = body->area.bottom - height;
				layout.r1.bottom = layout.r1.top + height;
				layout.r1.left = 0;
				layout.r1.right = height;
				if (layout.r1.top < 0)
				{
					layout.r1.top = 0;
					layout.r1.bottom = height;
				}
				break;
			}
			return true;
		case 0x22:   // Page Down
			if ((htmlFlags & kKeyboardScroll) && layout.r1.bottom < body->area.bottom)
			{
				int height = layout.r1.Height();
				layout.r1.top += layout.r0.Height() * 9 / 10;
				layout.r1.bottom = layout.r1.top + height;
				if (layout.r1.bottom > body->area.bottom)
				{
					layout.r1.top = body->area.bottom - height;
					layout.r1.bottom = layout.r1.top + height;
				}
				break;
			}
			return true;
		case 0x21:   // Page Up
			if ((htmlFlags & kKeyboardScroll) && layout.r1.top > 0)
			{
				int step = -layout.r0.Height() * 9 / 10;
				int height = layout.r1.Height();
				layout.r1.top += step;
				layout.r1.bottom = layout.r1.top + height;
				if (layout.r1.top < 0)
				{
					layout.r1.bottom = height;
					layout.r1.top = 0;
				}
				break;
			}
			return true;
		case 0x25:   // Left
			if ((htmlFlags & kKeyboardScroll) && layout.r1.left > 0)
			{
				int width = layout.r1.Width();
				layout.r1.left += width / -25;
				layout.r1.right = layout.r1.left + width;
				if (layout.r1.left < 0)
				{
					layout.r1.left = 0;
					layout.r1.right = width;
				}
				break;
			}
			return true;
		case 0x26:   // Up
			if ((htmlFlags & kKeyboardScroll) && layout.r1.top > 0)
			{
				int step = layout.r0.Height() / -25;
				int height = layout.r1.Height();
				layout.r1.top += step;
				layout.r1.bottom = layout.r1.top + height;
				if (layout.r1.top < 0)
				{
					layout.r1.bottom = height;
					layout.r1.top = 0;
				}
				break;
			}
			return true;
		case 0x27:   // Right
			if ((htmlFlags & kKeyboardScroll) && layout.r1.right < body->area.right)
			{
				int width = layout.r1.Width();
				layout.r1.left += width / 25;
				layout.r1.right = layout.r1.left + width;
				if (layout.r1.right > body->area.right)
				{
					layout.r1.left = body->area.right - width;
					layout.r1.right = layout.r1.left + width;
				}
				break;
			}
			return true;
		case 0x28:   // Down
			if ((htmlFlags & kKeyboardScroll) && layout.r1.bottom < body->area.bottom)
			{
				int height = layout.r1.Height();
				layout.r1.top += layout.r0.Height() / 25;
				layout.r1.bottom = layout.r1.top + height;
				if (layout.r1.bottom > body->area.bottom)
				{
					layout.r1.top = body->area.bottom - height;
					layout.r1.bottom = layout.r1.top + height;
				}
				break;
			}
			return true;
		case 'R':
			if (control && !shift && !alt)
			{
				cRZString url;
				GetURL(url);
				SetURL(url, true);
			}
			return true;
		default:
			return true;
		}
		SetScrollBarValues(true);
		InvalidateSelfAndParents();
	}
	return true;
}
#pragma code_seg()
