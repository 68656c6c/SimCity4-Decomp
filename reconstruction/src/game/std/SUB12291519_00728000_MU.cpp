// vector<pair of 2D vectors>::_M_fill_insert: resize (0x00728AE0) calls it while the weather simulator reads old save
// games (0x0072921C); 0x005DA4F0 reads each half of an element as two floats.
#include <vector>
#include "cS3DVector2.h"

struct VectorPair_00728000
{
    cS3DVector2 first, second;
};
template class std::vector<VectorPair_00728000>;
// @place 00728000 ?_M_fill_insert@?$vector@UVectorPair_00728000@@V?$allocator@UVectorPair_00728000@@@_STL@@@_STL@@QAEXPAUVectorPair_00728000@@IABU3@@Z
// @place 00725860 ??$__copy_backward@PAUVectorPair_00728000@@PAU1@H@_STL@@YAPAUVectorPair_00728000@@PAU1@00ABUrandom_access_iterator_tag@0@PAH@Z
// @place 007266F0 ??$__uninitialized_copy@PAUVectorPair_00728000@@PAU1@@_STL@@YAPAUVectorPair_00728000@@PAU1@00ABU__false_type@0@@Z
