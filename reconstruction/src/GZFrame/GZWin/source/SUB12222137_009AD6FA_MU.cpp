// flags: o1
// cGZWinGrid::CalculateCellHeight: the height of one cell: its window's, its text's or its bitmap's, plus the gutters.
#include "cGZWinGrid.h"
#include "cIGZFont.h"
#include "cIGZBuffer.h"

#pragma code_seg(".text$009AD6FA")
int32_t cGZWinGrid::CalculateCellHeight(int32_t column, int32_t row, CellData *data)
{
	int32_t height = defaultRowHeight;
	if (!data)
	{
		CellData **place;
		if (cells.GetCellPtr(column, row, &place))
			data = *place;
	}
	if (data)
	{
		switch (data->type)
		{
		case 1:
			{
				cIGZWin *window = static_cast<cIGZWin *>(data->value);
				if (window)
					height = window->GetH();
			}
			break;
		case 2:
			{
				cRZString *text = static_cast<cRZString *>(data->value);
				if (text && text->size() != 0)
				{
					CellFormat format;
					if (GetCellFormat(column, row, format) && format.font)
					{
						uint32_t lineHeight = format.font->CharHeight(0, 0);
						if (lineHeight > 0)
						{
							int32_t lines;
							if (!(flags & 0x20800))
							{
								int32_t width = GetColumnWidthInternal(column);   // (called before the text is read)
								lines = format.font->CalculateNumberOfLines(text->c_str(), text->size(), width);
							}
							else
								lines = 1;
							height = lines * lineHeight;
						}
					}
				}
			}
			break;
		case 4:
			{
				cIGZBuffer *image = static_cast<cIGZBuffer *>(data->value);
				if (image)
					height = image->Height();
			}
			break;
		}
	}
	return height + cellGutters[1] + cellGutters[3];
}
#pragma code_seg()
