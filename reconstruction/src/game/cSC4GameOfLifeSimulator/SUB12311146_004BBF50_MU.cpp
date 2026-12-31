// cSC4GameOfLifeSimulator: one generation of the game of life. A living cell counts its age up to 0xbf.
typedef void (*CellCallback)(unsigned x, unsigned y, void *context);

class cSC4GameOfLifeSimulator
{
public:
    void DoNextIteration();

private:
    bool IsAlive(unsigned x, unsigned y) const { return cells[y * width + x] != 0; }

    bool paused;                    // +0x00
    char pad_0x01[7];
    unsigned width;                 // +0x08
    unsigned height;                // +0x0c
    unsigned char *nextCells;       // +0x10
    unsigned char *cells;           // +0x14
    CellCallback onCellAlive;       // +0x18
    CellCallback onCellDead;        // +0x1c
    void *context;                  // +0x20
};

#pragma code_seg(".text$004BBF50")
void cSC4GameOfLifeSimulator::DoNextIteration()
{
    if (paused)
        return;

    unsigned char *previous = nextCells;
    nextCells = cells;
    cells = previous;

    for (unsigned y = 0; y < height; ++y)
    {
        for (unsigned x = 0; x < width; ++x)
        {
            unsigned index = y * width + x;
            unsigned char *cell = cells + index;
            unsigned char *next = nextCells + index;
            unsigned neighbours;

            if (x != 0 && y != 0 && x != width - 1 && y != height - 1)
            {
                neighbours = (*(cell - width - 1) ? 1 : 0)
                    + (*(cell - width) ? 1 : 0)
                    + (*(cell - width + 1) ? 1 : 0)
                    + (*(cell - 1) ? 1 : 0)
                    + (*(cell + 1) ? 1 : 0)
                    + (*(cell + width - 1) ? 1 : 0)
                    + (*(cell + width) ? 1 : 0)
                    + (*(cell + width + 1) ? 1 : 0);
            }
            else
            {
                // At the border the field continues on the opposite side. Found by trial: the bool helper together with ? 1 : 0;
                // the binary shows only the order of the eight tests.
                neighbours = (IsAlive((width + x - 1) % width, (y + height - 1) % height) ? 1 : 0)
                    + (IsAlive(x, (y + height - 1) % height) ? 1 : 0)
                    + (IsAlive((width + x + 1) % width, (y + height - 1) % height) ? 1 : 0)
                    + (IsAlive((width + x - 1) % width, y) ? 1 : 0)
                    + (IsAlive((width + x + 1) % width, y) ? 1 : 0)
                    + (IsAlive((width + x - 1) % width, (y + height + 1) % height) ? 1 : 0)
                    + (IsAlive(x, (y + height + 1) % height) ? 1 : 0)
                    + (IsAlive((width + x + 1) % width, (y + height + 1) % height) ? 1 : 0);
            }

            if (neighbours > 1 && neighbours < 4)
            {
                if (neighbours == 3 && *cell == 0)
                {
                    *next = 1;
                    if (onCellAlive)
                        onCellAlive(x, y, context);
                }
                else if (*cell != 0 && *cell != 0xbf)
                {
                    *next = ++*cell;
                    if (onCellAlive)
                        onCellAlive(x, y, context);
                }
                else
                {
                    *next = *cell;
                    if (*cell != 0)
                    {
                        if (onCellAlive)
                            onCellAlive(x, y, context);
                    }
                    else
                    {
                        if (onCellDead)
                            onCellDead(x, y, context);
                    }
                }
            }
            else
            {
                *next = 0;
                if (onCellDead)
                    onCellDead(x, y, context);
            }
        }
    }
}
#pragma code_seg()
