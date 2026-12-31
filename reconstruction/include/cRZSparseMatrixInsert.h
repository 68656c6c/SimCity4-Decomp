#ifndef SC4_CRZSPARSEMATRIXINSERT_H
#define SC4_CRZSPARSEMATRIXINSERT_H
// The body of cRZSparseMatrix::InsertCell (0x009AC157 for pointers), for sources whose code shows that the compiler saw it beside that of
// GetCellPtr: both get the address of a local pointer, and it does not escape (0x009ACE2F differs with a declaration only). RZSparseMatrix.cpp has the form with the program's bytes: it builds
// the new row in a function of its own (MakeRow).
#include "cGZWinGrid.h"

template <class T> bool cRZSparseMatrix<T>::InsertCell(int32_t column, int32_t row, T *value, T *old)
{
	if (row < rowMin || column < columnMin || row > rowMax || column > columnMax)
		return false;
	typename RowMap::iterator it = rows.find(row);
	if (it != rows.end())
	{
		std::map<int32_t, Cell> &found = it->second.cells;
		typename std::map<int32_t, Cell>::iterator place = found.find(column);
		if (place != found.end())
		{
			if (old)
				*old = place->second.value;
			place->second.value = *value;
		}
		else
		{
			Cell cell;
			cell.column = column;
			cell.value = *value;
			found.insert(std::pair<const int32_t, Cell>(column, cell));
			++cellCount;
		}
	}
	else
	{
		std::pair<const int32_t, Row> entry = std::pair<const int32_t, Row>(row, Row(row));
		std::pair<typename RowMap::iterator, bool> added = rows.insert(entry);
		Cell cell;
		cell.column = column;
		cell.value = *value;
		added.first->second.cells.insert(std::pair<const int32_t, Cell>(column, cell));
		++cellCount;
	}
	return true;
}

#endif
