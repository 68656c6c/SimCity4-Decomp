//@@block 007C55C0
#include <vector>
void *operator new(unsigned int);
void operator delete(void *);
struct El_007C55C0 { char pad_0xad[6]; unsigned short flags; };
struct Cell_007C55C0 { char pad_0xad[0xc]; unsigned short flags; short pad2; };
struct Grid_007C55C0 {
    int count; char pad_0xad[0x10];
    std::vector<std::vector<Cell_007C55C0> > rows;
    void GetAllElements(El_007C55C0 **out, int *n);
};
struct Render3D_007C55C0 {
    char pad_0xad[0x120]; Grid_007C55C0 *grid;
    bool ShouldGo_007C55C0(El_007C55C0 *e);
    void Refresh();
};
#pragma code_seg(".text$007C55C0")
void Render3D_007C55C0::Refresh()
{
    if (grid) {
        int n = grid->count;
        El_007C55C0 **arr = (El_007C55C0 **)operator new(n * 4);
        int i;
        grid->GetAllElements(arr, &n);
        for (i = 0; i < n; i++) {
            El_007C55C0 *e = arr[i];
            e->flags |= 8;
            unsigned short f = e->flags;
            if (!ShouldGo_007C55C0(e))
                e->flags = f & ~8;
        }
        operator delete(arr);
        std::vector<std::vector<Cell_007C55C0> > &rows = grid->rows;
        std::vector<std::vector<Cell_007C55C0> >::iterator it = rows.begin();
        std::vector<std::vector<Cell_007C55C0> >::iterator end = rows.end();
        for (; it != end; ++it) {
            Cell_007C55C0 *c = it->begin();
            Cell_007C55C0 *ce = it->end();
            for (; c != ce; ++c)
                c->flags |= 1;
        }
    }
}
#pragma code_seg()





