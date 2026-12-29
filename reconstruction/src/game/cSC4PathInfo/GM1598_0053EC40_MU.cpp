struct N;
struct Pt_0053EC40 { float x, y, z; };
struct N { N *next; unsigned key; Pt_0053EC40 *pb; Pt_0053EC40 *pe; };
#define ADV(n, key) { N *nx = (n)->next; if (nx) (n) = nx; else { unsigned i = (key) % (unsigned)(t->e - t->b); unsigned cnt = t->e - t->b; (n) = 0; do { i++; if (i >= cnt) break; (n) = t->b[i]; } while (!(n)); } }
//@@block 0053EC40
#include <vector>
#include <hash_map>
struct P_EC40_0053EC40 { float x, y, z; };
typedef std::hash_map<unsigned long, std::vector<P_EC40_0053EC40> > M_EC40_0053EC40;
struct C_EC40_0053EC40 { char pad_0xad[0x1c]; M_EC40_0053EC40 m; void OffsetBy(P_EC40_0053EC40 d); };
#pragma code_seg(".text$0053EC40")
void C_EC40_0053EC40::OffsetBy(P_EC40_0053EC40 d)
{
    M_EC40_0053EC40::iterator it; for (it = m.begin(); it != m.end(); ++it)
    {
        for (std::vector<P_EC40_0053EC40>::iterator p = (*it).second.begin(); p != (*it).second.end(); ++p)
        {
            p->x = d.x + p->x;
            p->y = d.y + p->y;
            p->z = d.z + p->z;
        }
    }
}
#pragma code_seg()






