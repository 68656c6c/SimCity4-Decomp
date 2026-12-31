// flags: o1
#include "cGZWinGrid.h"

// (the tree the grid keeps as a set: its header node and the increment helper
// the original calls; each is a function of its own)
struct cH8RbNode
{
	int32_t color;
	cH8RbNode *parent;
	cH8RbNode *left;
	cH8RbNode *right;
	int32_t pad10;
	int32_t key;
	cH8RbNode *sub;
};
cH8RbNode *Unknown40D4C0(cH8RbNode *node);   // 0x0040D4C0
struct cH8Set
{
	cH8RbNode *header;
	int32_t Count(int32_t lo1, int32_t hi1, int32_t lo2, int32_t hi2);   // 0x009A9280
};

#pragma code_seg()
#pragma code_seg(".text$009A9280")
int32_t cH8Set::Count(int32_t lo1, int32_t hi1, int32_t lo2, int32_t hi2)
{
	int32_t count = 0;
	cH8RbNode *hdr = header;
	cH8RbNode *outer = hdr->left;
	while (outer != hdr)
	{
		if (outer->key < lo2)
		{
			outer = Unknown40D4C0(outer);
			continue;
		}
		if (outer->key > hi2)
			break;
		cH8RbNode *sub = outer->sub;
		cH8RbNode *inner = sub->left;
		while (inner != sub)
		{
			if (inner->key < lo1)
			{
				inner = Unknown40D4C0(inner);
				continue;
			}
			if (inner->key > hi1)
				break;
			++count;
			inner = Unknown40D4C0(inner);
		}
		outer = Unknown40D4C0(outer);
	}
	return count;
}
#pragma code_seg()

#pragma code_seg(".text$009AE282")
bool cGZWinGrid::MakeRoomForRow(int32_t row, int32_t count, int32_t mode)
{
	if (mode == 0)
		mode = 3;
	if (mode != 1 && mode != 3 && mode != 5)
		return false;
	cRZRect r;
	if (!GetCellUsedRange(r))
		return true;
	for (int32_t col = r.left; col <= r.right; ++col)
	{
		if (cells.GetRowCountForCol(col))
			MakeRoom(col, row, count, mode);
	}
	return true;
}
#pragma code_seg()

#pragma code_seg(".text$009AE2EF")
bool cGZWinGrid::MakeRoomForColumn(int32_t column, int32_t count, int32_t mode)
{
	if (mode == 0)
		mode = 2;
	if (mode != 1 && mode != 2 && mode != 4)
		return false;
	cRZRect r;
	if (!GetCellUsedRange(r))
		return true;
	for (int32_t row = r.top; row <= r.bottom; ++row)
	{
		if (cells.GetColCountForRow(row))
			MakeRoom(column, row, count, mode);
	}
	return true;
}
#pragma code_seg()
