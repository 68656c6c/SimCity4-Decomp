#include <string>

typedef std::basic_string<unsigned short, std::char_traits<unsigned short>, std::allocator<unsigned short> > tContainer;
template void tContainer::_M_range_initialize<const unsigned short *>(const unsigned short *, const unsigned short *, const std::forward_iterator_tag &);
// @place 0079C9D0 ??$_M_range_initialize@PBG@?$basic_string@GV?$char_traits@G@_STL@@V?$allocator@G@2@@_STL@@AAEXPBG0ABUforward_iterator_tag@1@@Z
// submitted: d1-a; model claude-fable-5-2
