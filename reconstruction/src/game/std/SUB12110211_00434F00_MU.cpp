#include <map>
#include "cGZPersistResourceKey.h"

typedef std::pair<cGZPersistResourceKey, long> tModelOffset;
typedef std::map<long, tModelOffset> tContainer;
template tModelOffset &tContainer::operator[](const long &);
// @place 00434F00 ??A?$map@JU?$pair@UcGZPersistResourceKey@@J@_STL@@U?$less@J@2@V?$allocator@U?$pair@$$CBJU?$pair@UcGZPersistResourceKey@@J@_STL@@@_STL@@@2@@_STL@@QAEAAU?$pair@UcGZPersistResourceKey@@J@1@ABJ@Z
// submitted: c3-a; model opus
