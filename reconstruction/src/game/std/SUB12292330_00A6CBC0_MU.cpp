// std::deque of 20-byte elements: size()
// @place 00A6CBC0 ?size@?$deque@UcElement_00A6CBC0@@V?$allocator@UcElement_00A6CBC0@@@_STL@@@_STL@@QBEIXZ
#include <deque>
struct cElement_00A6CBC0 { int values[5]; };
template unsigned int std::deque<cElement_00A6CBC0>::size() const;
