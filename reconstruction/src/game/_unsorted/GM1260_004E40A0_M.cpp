#include <map>
#include <vector>

typedef std::vector<std::map<unsigned long, unsigned short> > tContainer;
template tContainer & tContainer::operator=(const tContainer &);
// @place 004E40A0 ??4?$vector@V?$map@KGU?$less@K@_STL@@V?$allocator@U?$pair@$$CBKG@_STL@@@2@@_STL@@V?$allocator@V?$map@KGU?$less@K@_STL@@V?$allocator@U?$pair@$$CBKG@_STL@@@2@@_STL@@@2@@_STL@@QAEAAV01@ABV01@@Z
