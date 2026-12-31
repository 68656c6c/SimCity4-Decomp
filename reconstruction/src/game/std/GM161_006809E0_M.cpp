#include <map>
#include <string>

typedef std::_Rb_tree_iterator<std::string, std::_Nonconst_traits<std::string> > tContainer;
template tContainer & tContainer::operator--();
// @place 006809E0 ??F?$_Rb_tree_iterator@V?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@U?$_Nonconst_traits@V?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@@2@@_STL@@QAEAAU01@XZ
