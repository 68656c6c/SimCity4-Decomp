#include <deque>
#include <list>
#include <vector>
struct Span_00A6CC10 {
    Span_00A6CC10(int left, int top, int right, int bottom) : x0(left), y0(top), x1(right), y1(bottom) {}
    int Width() const { return x1 - x0; }
    int Height() const { return y1 - y0; }
    int x0;   // 0x0
    int y0;   // 0x4
    int x1;   // 0x8
    int y1;   // 0xc
};
#pragma code_seg(".text$00A6CC10")
void AddSpan_00A6CC10(std::list<Span_00A6CC10> &spans, const Span_00A6CC10 &s, bool atFront)
{
    for (std::list<Span_00A6CC10>::iterator it = spans.begin(); it != spans.end(); ++it) {
        Span_00A6CC10 &v = *it;
        if (s.y0 == v.y0 && s.y1 == v.y1) {
            if (s.x0 == v.x1) { v.x1 = s.x1; return; }
            if (s.x1 == v.x0) { v.x0 = s.x0; return; }
        }
        if (s.x0 == v.x0 && s.x1 == v.x1) {
            if (s.y0 == v.y1) { v.y1 = s.y1; return; }
            if (s.y1 == v.y0) { v.y0 = s.y0; return; }
        }
    }
    if (atFront)
        spans.push_front(s);
    else
        spans.push_back(s);
}
#pragma code_seg()

#define SC4_ASSERT(name, c) typedef char name[(c) ? 1 : -1]

struct cTileSize_00A6CF00
{
	cTileSize_00A6CF00() {}
	cTileSize_00A6CF00(int w, int h) : width(w), height(h) {}
	cTileSize_00A6CF00 &operator=(const cTileSize_00A6CF00 &other) { width = other.width; height = other.height; return *this; }
	int width, height;
};

struct cTilePoint_00A6CF00
{
	cTilePoint_00A6CF00() {}
	cTilePoint_00A6CF00(int px, int py) : x(px), y(py) {}
	int x, y;
};

// a piece of the source surface and where it lives inside its texture tile
struct cTilePiece_00A6CF00
{
	cTilePiece_00A6CF00() {}
	cTilePiece_00A6CF00(const cTilePoint_00A6CF00 &s, const cTilePoint_00A6CF00 &t, const cTileSize_00A6CF00 &z) : surface(s), tile(t), size(z) {}
	cTilePoint_00A6CF00 surface;
	cTilePoint_00A6CF00 tile;
	cTileSize_00A6CF00 size;
};
SC4_ASSERT(CheckPieceSize, sizeof(cTilePiece_00A6CF00) == 0x18);

// one texture tile
struct cTileCell_00A6CF00
{
	std::vector<cTilePiece_00A6CF00> pieces;
	cTileSize_00A6CF00 size;
};
SC4_ASSERT(CheckCellSize, sizeof(cTileCell_00A6CF00) == 0x14);

typedef std::list<Span_00A6CC10> cSpanList_00A6CF00;

// splits a surface into texture tiles
class cTileGrid_00A6CF00
{
public:
	void Setup(const cTileSize_00A6CF00 &size, unsigned minTile, unsigned maxTile, unsigned align);

	std::deque<cTileCell_00A6CF00> cells;
	unsigned minTileSize;       // +0x28
	unsigned maxTileSize;       // +0x2C
	unsigned alignment;         // +0x30
	unsigned maxPieces;         // +0x34: most pieces in any one tile
};
SC4_ASSERT(CheckDequeSize, sizeof(std::deque<cTileCell_00A6CF00>) == 0x28);

#pragma code_seg(".text$00A6CF00")
void cTileGrid_00A6CF00::Setup(const cTileSize_00A6CF00 &size, unsigned minTile, unsigned maxTile, unsigned align)
{
	minTileSize = minTile;
	maxTileSize = maxTile;
	alignment = align;
	cells.clear();

	Span_00A6CC10 total(0, 0, size.width + alignment - 1, size.height + alignment - 1);
	total.x1 -= (unsigned)total.x1 % alignment;
	total.y1 -= (unsigned)total.y1 % alignment;
	unsigned areaLeft = total.Width() * total.Height();
	unsigned columns = total.Width() / maxTileSize;
	unsigned rows = total.Height() / maxTileSize;
	cSpanList_00A6CF00 freeSpans;    // unused parts of the current tile
	cSpanList_00A6CF00 todo;         // parts of the surface without a tile
	cSpanList_00A6CF00 nextTodo;
	std::deque<cTileCell_00A6CF00>::iterator current;

	// whole tiles of the largest size
	for (unsigned row = 0; row < rows; ++row)
	{
		for (unsigned column = 0; column < columns; ++column)
		{
			cTileCell_00A6CF00 cell;
			cTilePiece_00A6CF00 piece(cTilePoint_00A6CF00(column * maxTileSize, row * maxTileSize), cTilePoint_00A6CF00(0, 0), cTileSize_00A6CF00(maxTileSize, maxTileSize));
			{
				const cTilePoint_00A6CF00 &at = piece.surface;
				int excess = maxTileSize - size.width + at.x;
				if (excess > 0)
					piece.size.width -= excess;
				excess = maxTileSize - size.height + at.y;
				if (excess > 0)
					piece.size.height -= excess;
			}
			cell.size.width = cell.size.height = maxTileSize;
			cells.push_back(cell);
			cells.back().pieces.push_back(piece);
		}
	}

	// the strips on the right and at the bottom share further tiles
	areaLeft -= maxTileSize * maxTileSize * rows * columns;
	unsigned coveredWidth = maxTileSize * columns;
	unsigned coveredHeight = maxTileSize * rows;
	if (coveredWidth < size.width && coveredHeight > 0)
		nextTodo.push_back(Span_00A6CC10(coveredWidth, 0, total.x1, coveredHeight));
	if (coveredHeight < size.height)
		nextTodo.push_back(Span_00A6CC10(0, coveredHeight, total.x1, total.y1));
	maxPieces = 1;

	while (!nextTodo.empty())
	{
		todo.swap(nextTodo);
		while (!todo.empty())
		{
			if (freeSpans.empty())
			{
				unsigned tileWidth = minTileSize;
				unsigned tileHeight = minTileSize;
				unsigned tileArea = tileHeight * tileWidth;
				unsigned maxArea = maxTileSize * maxTileSize;
				while (tileArea < areaLeft && tileArea < maxArea)
				{
					tileArea *= 2;
					tileWidth *= 2;
					if (tileArea >= areaLeft)
						break;
					tileArea *= 2;
					tileHeight *= 2;
				}
				cTileCell_00A6CF00 cell;
				cell.size = cTileSize_00A6CF00(tileWidth, tileHeight);
				cells.push_back(cell);
				current = cells.end();
				--current;
				freeSpans.push_front(Span_00A6CC10(0, 0, tileWidth, tileHeight));
			}

			// the free span that takes the largest part of the first rectangle
			const Span_00A6CC10 target = todo.front();
			const cTileSize_00A6CF00 targetSize(target.Width(), target.Height());
			unsigned bestArea = 0;
			cTileSize_00A6CF00 bestSize;
			cSpanList_00A6CF00::iterator best;
			for (cSpanList_00A6CF00::iterator it = freeSpans.begin(); it != freeSpans.end(); ++it)
			{
				const cTileSize_00A6CF00 spanSize(it->Width(), it->Height());
				const cTileSize_00A6CF00 fit(std::min((unsigned)spanSize.width, (unsigned)targetSize.width), std::min((unsigned)spanSize.height, (unsigned)targetSize.height));
				unsigned area = fit.width * fit.height;
				if (area > bestArea)
				{
					bestArea = area;
					bestSize = fit;
					best = it;
				}
			}

			const Span_00A6CC10 source = *best;
			cTilePiece_00A6CF00 piece(cTilePoint_00A6CF00(target.x0, target.y0), cTilePoint_00A6CF00(source.x0, source.y0), cTileSize_00A6CF00(bestSize.width, bestSize.height));
			{
				const cTilePoint_00A6CF00 &at = piece.surface;
				int excess = bestSize.width - size.width + at.x;
				if (excess > 0)
					piece.size.width -= excess;
				excess = bestSize.height - size.height + at.y;
				if (excess > 0)
					piece.size.height -= excess;
			}
			current->pieces.push_back(piece);
			maxPieces = std::max(maxPieces, current->pieces.size());
			areaLeft -= bestArea;

			// give back what is left of the free span
			unsigned restWidth = source.Width() - bestSize.width;
			unsigned restHeight = source.Height() - bestSize.height;
			freeSpans.erase(best);
			if (restHeight != 0)
				AddSpan_00A6CC10(freeSpans, Span_00A6CC10(source.x0, source.y0 + bestSize.height, source.x1, source.y1), true);
			if (restWidth != 0)
				AddSpan_00A6CC10(freeSpans, Span_00A6CC10(source.x0 + bestSize.width, source.y0, source.x1, source.y0 + bestSize.height), true);

			// and what is left of the rectangle
			restWidth = targetSize.width - bestSize.width;
			restHeight = targetSize.height - bestSize.height;
			todo.pop_front();
			if (restHeight != 0)
				AddSpan_00A6CC10(todo, Span_00A6CC10(target.x0, target.y0 + bestSize.height, target.x1, target.y1), true);
			if (restWidth != 0)
				AddSpan_00A6CC10(nextTodo, Span_00A6CC10(target.x0 + bestSize.width, target.y0, target.x1, target.y0 + bestSize.height), true);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora
// submitted: noratheexplora; model Claude Opus 5.6
