#include <set>
#include "cRZString.h"

typedef std::_Rb_tree<cRZString, cRZString, std::_Identity<cRZString>, std::less<cRZString>, std::allocator<cRZString> > tTree;
template void tTree::insert_unique<std::_Rb_tree_iterator<cRZString, std::_Const_traits<cRZString> > >(std::_Rb_tree_iterator<cRZString, std::_Const_traits<cRZString> >, std::_Rb_tree_iterator<cRZString, std::_Const_traits<cRZString> >);
// @place 005C7DE0 ??$insert_unique@U?$_Rb_tree_iterator@VcRZString@@U?$_Const_traits@VcRZString@@@_STL@@@_STL@@@?$_Rb_tree@VcRZString@@V1@U?$_Identity@VcRZString@@@_STL@@U?$less@VcRZString@@@3@V?$allocator@VcRZString@@@3@@_STL@@QAEXU?$_Rb_tree_iterator@VcRZString@@U?$_Const_traits@VcRZString@@@_STL@@@1@0@Z
