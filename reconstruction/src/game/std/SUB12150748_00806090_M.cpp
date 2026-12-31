#include <vector>
struct RefObj_00806090 {
    unsigned short refCount;
    void AddRef() { ++refCount; }
    unsigned Release();     // 00616490
};
struct RefPtr_00806090 {
    RefObj_00806090 *p;
    RefPtr_00806090(const RefPtr_00806090 &o) : p(o.p) { if (p) p->AddRef(); }
    ~RefPtr_00806090() { if (p) p->Release(); }
    RefPtr_00806090 &operator=(const RefPtr_00806090 &o)
    {
        if (&o != this) {
            RefObj_00806090 *np = o.p;
            RefObj_00806090 *old = p;
            if (np != old) {
                if (np)
                    np->AddRef();
                p = np;
                if (old)
                    old->Release();
            }
        }
        return *this;
    }
};
typedef std::vector<RefPtr_00806090> RefPtrVec_00806090;
template void RefPtrVec_00806090::_M_fill_insert(RefPtrVec_00806090::iterator, RefPtrVec_00806090::size_type, const RefPtr_00806090 &);
// @place 00806090 ?_M_fill_insert@?$vector@URefPtr_00806090@@V?$allocator@URefPtr_00806090@@@_STL@@@_STL@@QAEXPAURefPtr_00806090@@IABU3@@Z
// @place 00804340 ??$__uninitialized_copy@PAURefPtr_00806090@@PAU1@@_STL@@YAPAURefPtr_00806090@@PAU1@00ABU__false_type@0@@Z
// @place 00804370 ??$uninitialized_fill_n@PAURefPtr_00806090@@IU1@@_STL@@YAPAURefPtr_00806090@@PAU1@IABU1@@Z
// @place 00804A20 ??$fill@PAURefPtr_00806090@@U1@@_STL@@YAXPAURefPtr_00806090@@0ABU1@@Z
