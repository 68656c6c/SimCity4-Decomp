#include <vector>
#include <list>
#include <algorithm>
struct PropSlot_6F_006F3330 { int a, b; };
typedef std::list<PropSlot_6F_006F3330> L_6F_006F3330;
struct V_6F_006F3330 : public std::vector<L_6F_006F3330> { void FUN_006f3330(size_t n, const L_6F_006F3330& val); };
#pragma code_seg(".text$006F3330")
void V_6F_006F3330::FUN_006f3330(size_t __n, const L_6F_006F3330& __val)
{
    if (__n > capacity()) {
        std::vector<L_6F_006F3330> __tmp(__n, __val, get_allocator());
        __tmp.swap(*this);
    }
    else if (__n > size()) {
        std::fill(begin(), end(), __val);
        this->_M_finish = std::uninitialized_fill_n(this->_M_finish, __n - size(), __val);
    }
    else
        erase(std::fill_n(begin(), __n, __val), end());
}
#pragma code_seg()
// @place 006F1EF0 ??$__copy@PAV?$list@UPropSlot_6F_006F3330@@V?$allocator@UPropSlot_6F_006F3330@@@_STL@@@_STL@@PAV12@H@_STL@@YAPAV?$list@UPropSlot_6F_006F3330@@V?$allocator@UPropSlot_6F_006F3330@@@_STL@@@0@PAV10@00ABUrandom_access_iterator_tag@0@PAH@Z
