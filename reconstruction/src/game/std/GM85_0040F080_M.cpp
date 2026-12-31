#include <map>

typedef std::multimap<int, int> tContainer;
template std::_Rb_tree_iterator<std::pair<const int, int>, std::_Nonconst_traits<std::pair<const int, int> > > tContainer::insert(const std::pair<const int, int> &);
// @place 0040F080 ?insert@?$multimap@HHU?$less@H@_STL@@V?$allocator@U?$pair@$$CBHH@_STL@@@2@@_STL@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBHH@_STL@@U?$_Nonconst_traits@U?$pair@$$CBHH@_STL@@@2@@2@ABU?$pair@$$CBHH@2@@Z
