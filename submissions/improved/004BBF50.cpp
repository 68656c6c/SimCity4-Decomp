// cSC4GameOfLifeSimulator::DoNextIteration: one step of the cell grid, edges wrap round.
typedef void (*CellCallback)(unsigned x, unsigned y, void *context);
struct cSC4GameOfLifeSimulator {
    bool paused; char pad_0x01[7]; unsigned width; unsigned height; unsigned char *nextCells; unsigned char *cells;
    CellCallback onCellAlive; CellCallback onCellDead; void *context;
    void DoNextIteration();
};
#pragma code_seg(".text$004BBF50")
void cSC4GameOfLifeSimulator::DoNextIteration()
{
    if (paused) return;
    unsigned char *old = nextCells; nextCells = cells; cells = old;
    for (unsigned y = 0; y < height; ++y)
    {
        for (unsigned x = 0; x < width; ++x)
        {
            unsigned columns = width; unsigned char *current = cells; 
            unsigned index = width * y + x;
            unsigned char *cell = cells + index;
            unsigned char *next = nextCells + index;
            unsigned neighbours;
            if (x != 0 && y != 0 && x != width - 1 && y != height - 1)
            {
                unsigned char *ab = cell - width;
                neighbours = (cell[width - 1] != 0) + (cell[width + 1] != 0) + (ab[-1] != 0) + (ab[1] != 0)
                    + (cell[-1] != 0) + (cell[1] != 0) + (ab[0] != 0) + (cell[width] != 0);
            }
            else
            {
                neighbours = ((cells + ((y + height - 1) % height) * width)[((columns + x - 1) % columns)] != 0);
                neighbours += ((current + ((y + height - 1) % height) * width)[x] != 0);
                neighbours += ((cells + ((y + height - 1) % height) * width)[((columns + x + 1) % columns)] != 0);
                neighbours += ((cells + y * columns)[((columns + x - 1) % columns)] != 0);
                neighbours += ((cells + y * columns)[((columns + x + 1) % columns)] != 0);
                neighbours += ((cells + ((height + y + 1) % height) * columns)[((columns + x - 1) % columns)] != 0);
                neighbours += ((cells + ((height + y + 1) % height) * columns)[x] != 0);
                neighbours += ((cells + ((height + y + 1) % height) * columns)[((columns + x + 1) % columns)] != 0);
            }
            CellCallback callback;
            if (neighbours > 1 && neighbours < 4)
            {
                if (neighbours == 3 && *cell == 0) { *next = 1; callback = onCellAlive; }
                else if (*cell != 0 && *cell != 0xbf) { *next = ++*cell; callback = onCellAlive; }
                else { *next = *cell; if (*cell != 0) { callback = onCellAlive; } else { callback = onCellDead; } }
            }
            else { *next = 0; callback = onCellDead; }
            if (callback) callback(x, y, context);
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// improves: 004BBF50
