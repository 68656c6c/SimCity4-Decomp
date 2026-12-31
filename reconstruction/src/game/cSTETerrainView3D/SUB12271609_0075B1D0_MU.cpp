#include <vector>
#include <list>
#include <set>
typedef unsigned int uint32_t;

struct cCellRange_0075B1D0
{
	int mFirst;
	int mLast;
};

struct cCellRow_0075B1D0
{
	uint32_t mRow;
	std::list<cCellRange_0075B1D0> mRanges;
};

struct cTextureRun_0075B1D0
{
	uint32_t mTextureID;
	std::list<cCellRange_0075B1D0> mColumns;
};

extern std::vector<std::list<cTextureRun_0075B1D0> > DAT_00b4c7e0_0075B1D0;   // texture runs of each row, ascending texture id

class cSTETerrainView3D_0075B1D0
{
public:
	bool FUN_0075b010_0075B1D0(uint32_t row, const cTextureRun_0075B1D0 &run, std::vector<cCellRow_0075B1D0> &cellRows);
	void AddRowRun(uint32_t otherRow, uint32_t firstID, std::vector<cCellRow_0075B1D0> &cellRows);
	void FUN_0075b1d0(const std::vector<uint32_t> &rows, int &rowIndex, const std::set<uint32_t> &usedIDs,
		uint32_t &textureID, std::vector<cCellRow_0075B1D0> &cellRows);
};

// Adds the run of one texture in one row. The original loads the texture id from its reference before the row number in every
// pass and keeps both in registers: two arguments by value, evaluated right to left.
inline void cSTETerrainView3D_0075B1D0::AddRowRun(uint32_t otherRow, uint32_t firstID, std::vector<cCellRow_0075B1D0> &cellRows)
{
	std::list<cTextureRun_0075B1D0> &otherRuns = DAT_00b4c7e0_0075B1D0[otherRow];
	for (std::list<cTextureRun_0075B1D0>::iterator other = otherRuns.begin(); other != otherRuns.end(); ++other)
	{
		const cTextureRun_0075B1D0 &otherRun = *other;
		if (otherRun.mTextureID == firstID)
		{
			FUN_0075b010_0075B1D0(otherRow, otherRun, cellRows);
			break;
		}
		if (otherRun.mTextureID > firstID)
			break;
	}
}

#pragma code_seg(".text$0075B1D0")
// Finds the next texture that is visible in the remaining rows and not in usedIDs, and collects its cells from all of these rows.
void cSTETerrainView3D_0075B1D0::FUN_0075b1d0(const std::vector<uint32_t> &rows, int &rowIndex, const std::set<uint32_t> &usedIDs,
	uint32_t &textureID, std::vector<cCellRow_0075B1D0> &cellRows)
{
	cellRows.clear();

	int rowCount = rows.size();
	for (; rowIndex < rowCount; ++rowIndex)
	{
		uint32_t row = rows[rowIndex];
		std::list<cTextureRun_0075B1D0> &runs = DAT_00b4c7e0_0075B1D0[row];
		for (std::list<cTextureRun_0075B1D0>::iterator it = runs.begin(), last = runs.end(); it != last; ++it)
		{
			const cTextureRun_0075B1D0 &run = *it;
			if (usedIDs.count(run.mTextureID) == 0 && FUN_0075b010_0075B1D0(row, run, cellRows))
			{
				textureID = run.mTextureID;
				for (int i = rowIndex + 1; i < rowCount; ++i)
				{
					AddRowRun(rows[i], textureID, cellRows);
				}
				return;
			}
		}
	}
}
#pragma code_seg()
// @place 007599B0 ??$__destroy_aux@PAUcCellRow_0075B1D0@@@_STL@@YAXPAUcCellRow_0075B1D0@@0ABU__false_type@0@@Z
