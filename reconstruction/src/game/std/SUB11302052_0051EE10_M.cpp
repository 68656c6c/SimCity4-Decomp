#include <vector>
struct G228_Pt { float x, y; G228_Pt() {} G228_Pt(float a, float b) : x(a), y(b) {} G228_Pt(const G228_Pt& o) : x(o.x), y(o.y) {} };
template std::vector<G228_Pt, std::allocator<G228_Pt> >::iterator std::vector<G228_Pt, std::allocator<G228_Pt> >::insert(G228_Pt*, const G228_Pt&);
// @place 0051EE10 ?insert@?$vector@UG228_Pt@@V?$allocator@UG228_Pt@@@_STL@@@_STL@@QAEPAUG228_Pt@@PAU3@ABU3@@Z
