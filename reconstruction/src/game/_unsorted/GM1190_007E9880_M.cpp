#include <list>
#include "cIGZMessage2.h"
#include "cRZAutoRefCount.h"

typedef std::list<cRZAutoRefCount<cIGZMessage2> > tContainer;
template std::_List_iterator<cRZAutoRefCount<cIGZMessage2>, std::_Nonconst_traits<cRZAutoRefCount<cIGZMessage2> > > tContainer::insert(std::_List_iterator<cRZAutoRefCount<cIGZMessage2>, std::_Nonconst_traits<cRZAutoRefCount<cIGZMessage2> > >, const cRZAutoRefCount<cIGZMessage2> &);
// @place 007E9880 ?insert@?$list@V?$cRZAutoRefCount@VcIGZMessage2@@@@V?$allocator@V?$cRZAutoRefCount@VcIGZMessage2@@@@@_STL@@@_STL@@QAE?AU?$_List_iterator@V?$cRZAutoRefCount@VcIGZMessage2@@@@U?$_Nonconst_traits@V?$cRZAutoRefCount@VcIGZMessage2@@@@@_STL@@@2@U32@ABV?$cRZAutoRefCount@VcIGZMessage2@@@@@Z
