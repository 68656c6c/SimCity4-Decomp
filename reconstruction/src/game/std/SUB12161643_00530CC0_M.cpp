// @place 00530CC0 ??$_M_insert_aux@U?$_Deque_iterator@UG259E3_00531B50@@U?$_Nonconst_traits@UG259E3_00531B50@@@_STL@@@_STL@@@?$deque@UG259E3_00531B50@@V?$allocator@UG259E3_00531B50@@@_STL@@@_STL@@IAEXU?$_Deque_iterator@UG259E3_00531B50@@U?$_Nonconst_traits@UG259E3_00531B50@@@_STL@@@1@00I@Z
#include <deque>
#include <memory>
struct G259E3_00531B50 { char a[3]; };
typedef std::deque<G259E3_00531B50> D;
// 00530CC0 is the iterator (not const_iterator) instantiation: its caller is 00531B50, deque::insert<iterator>.
template void D::_M_insert_aux<D::iterator>(D::iterator, D::iterator, D::iterator, D::size_type);
// @place 00530A20 ?_M_new_elements_at_front@?$deque@UG259E3_00531B50@@V?$allocator@UG259E3_00531B50@@@_STL@@@_STL@@IAEXI@Z
