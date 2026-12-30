#include "cRZString.h"
// @place 007B75F0 ??$_S_sort@VcRZString@@V?$allocator@VcRZString@@@_STL@@P6A_NABV1@0@Z@_STL@@YAXAAV?$list@VcRZString@@V?$allocator@VcRZString@@@_STL@@@0@P6A_NABVcRZString@@1@Z@Z
//@@block 007B75F0
typedef unsigned int uint32_t;
#include <string>
#include <string.h>

#include <list>
typedef bool (*RZCmp7b)(const cRZString &, const cRZString &);
typedef _STL::list<cRZString, _STL::allocator<cRZString> > RZList7b_007B75F0;
__forceinline void Transfer7b_007B75F0(_STL::_List_node_base *__position, _STL::_List_node_base *__first, _STL::_List_node_base *__last)
{
  if (__position != __last) {
    __last->_M_prev->_M_next = __position;
    __first->_M_prev->_M_next = __last;
    __position->_M_prev->_M_next = __first;
    _STL::_List_node_base *__tmp = __position->_M_prev;
    __position->_M_prev = __last->_M_prev;
    __last->_M_prev = __first->_M_prev;
    __first->_M_prev = __tmp;
  }
}
__forceinline void Splice7b_007B75F0(RZList7b_007B75F0 &__to, RZList7b_007B75F0::iterator __position, RZList7b_007B75F0::iterator __i)
{
  RZList7b_007B75F0::iterator __j = __i;
  ++__j;
  if (__position == __i || __position == __j) return;
  Transfer7b_007B75F0(__position._M_node, __i._M_node, __j._M_node);
}
template <>
void _STL::_S_sort<cRZString, _STL::allocator<cRZString>, RZCmp7b>(RZList7b_007B75F0 &__that, RZCmp7b __comp)
{
  if (__that._M_node._M_data->_M_next != __that._M_node._M_data &&
      (__that._M_node._M_data->_M_next)->_M_next != __that._M_node._M_data) {
    RZList7b_007B75F0 __carry;
    RZList7b_007B75F0 __counter[64];
    int __fill = 0;
    while (!__that.empty()) {
      Splice7b_007B75F0(__carry, __carry.begin(), __that.begin());
      int __i = 0;
      while (__i < __fill && !__counter[__i].empty()) {
        _S_merge(__counter[__i], __carry, __comp);
        __carry.swap(__counter[__i++]);
      }
      __carry.swap(__counter[__i]);
      if (__i == __fill) ++__fill;
    }
    for (int __i = 1; __i < __fill; ++__i)
      _S_merge(__counter[__i], __counter[__i-1], __comp);
    __that.swap(__counter[__fill-1]);
  }
}

