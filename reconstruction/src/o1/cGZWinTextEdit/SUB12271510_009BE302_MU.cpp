// flags: o1
#include "cGZWinTextEdit.h"
#include "cIGZFont.h"

uint32_t RZCharLength(const char *text, uint32_t length, int encoding);   // 0x009106A9

#pragma code_seg(".text$009BE302")
void cGZWinTextEdit::PutInsertionPositionInView()
{
    char changed = false;
    uint32_t line = insertion.line;

    if (line < (uint32_t)firstVisibleLine)
    {
        firstVisibleLine = line;
        changed = true;
    }
    else
    {
        if (line >= (uint32_t)(firstVisibleLine + visibleLineCount))
        {
            firstVisibleLine = line - visibleLineCount + 1;
            changed = true;
        }
    }
    cIGZWinScrollbar *scrollBar = horizontalScrollBar;
    if (scrollBar || !(editFlags & kFlagWrap) || (editFlags & kFlagSingleLine))
    {
        if (editFlags & kFlagSingleLine)
        {
            if ((uint32_t)firstVisibleColumn > insertion.column)
            {
                firstVisibleColumn = insertion.column;
            }
            else
            {
                int32_t caretWidth = font->GetStringWidth(text.begin(), insertion.column);
                int32_t caretX = caretWidth - (int32_t)GetHorizontalScrollPixels();
                if (caretX > visibleWidth)
                {
                    while ((uint32_t)firstVisibleColumn < text.size())
                    {
                        firstVisibleColumn += RZCharLength(text.c_str() + firstVisibleColumn, text.size() - firstVisibleColumn, characterSet);
                        caretX = caretWidth - (int32_t)GetHorizontalScrollPixels();
                        if (caretX < visibleWidth * 3 / 4)
                        {
                            break;
                        }
                    }
                }
            }
            goto update;
        }
        else
        {
            if (scrollBar || !(editFlags & kFlagWrap))
            {
                uint32_t lineStart = lineStarts[line];
                int32_t caretX = font->GetStringWidth(text.begin() + lineStart, insertion.column) - (int32_t)GetHorizontalScrollPixels();
                if (caretX >= 0)
                {
                    if (caretX < visibleWidth)
                    {
                        goto done;
                    }
                    caretX -= visibleWidth;
                }
                horizontalScroll += caretX;
                changed = true;
            }
        }
    }
    done:
    if (changed)
    {
        update:
        SetScrollBarValues(false);
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
