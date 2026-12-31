// @place 0060D170 ?find@?$hashtable@U?$pair@$$CBGH@_STL@@GU?$hash@G@2@U?$_Select1st@U?$pair@$$CBGH@_STL@@@2@U?$equal_to@G@2@V?$allocator@U?$pair@$$CBGH@_STL@@@2@@_STL@@QAE?AU?$_Ht_iterator@U?$pair@$$CBGH@_STL@@U?$_Nonconst_traits@U?$pair@$$CBGH@_STL@@@2@GU?$hash@G@2@U?$_Select1st@U?$pair@$$CBGH@_STL@@@2@U?$equal_to@G@2@V?$allocator@U?$pair@$$CBGH@_STL@@@2@@2@ABG@Z
// STLport's hashtable<>::find(), instantiated from the library headers. The type of the value is not known.
#include <hash_map>

typedef std::pair<const unsigned short, int> tPair_0060D170;
typedef std::hashtable<tPair_0060D170, unsigned short, std::hash<unsigned short>, std::_Select1st<tPair_0060D170>, std::equal_to<unsigned short>, std::allocator<tPair_0060D170> > tHashTable_0060D170;

template tHashTable_0060D170::iterator tHashTable_0060D170::find(const unsigned short &);
// submitted: 68656c6c; model claude-opus-5-6
