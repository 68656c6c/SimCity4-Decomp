// @place 004A3470 ??A?$hash_map@KUtValue_004A3470@@U?$hash@K@_STL@@U?$equal_to@K@3@V?$allocator@U?$pair@$$CBKUtValue_004A3470@@@_STL@@@3@@_STL@@QAEAAUtValue_004A3470@@ABK@Z
// STLport's hash_map<>::operator[](), instantiated from the library headers.
#include <hash_map>

struct tValue_004A3470
{
	tValue_004A3470() : field_0x00(0), field_0x04(0), field_0x08(0) {}
	tValue_004A3470(const tValue_004A3470 &other) : field_0x00(other.field_0x00), field_0x04(other.field_0x04), field_0x08(other.field_0x08) {}

	int field_0x00, field_0x04, field_0x08;
};

typedef std::hash_map<unsigned long, tValue_004A3470> tValueMap_004A3470;

template tValue_004A3470 &tValueMap_004A3470::operator[](const unsigned long &);
// submitted: 68656c6c; model claude-opus-5-6
