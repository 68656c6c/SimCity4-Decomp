// @place 00713DF0 ??A?$hash_map@GU?$_List_iterator@UtItem_00713DF0@@U?$_Nonconst_traits@UtItem_00713DF0@@@_STL@@@_STL@@U?$hash@G@2@U?$equal_to@G@2@V?$allocator@U?$pair@$$CBGU?$_List_iterator@UtItem_00713DF0@@U?$_Nonconst_traits@UtItem_00713DF0@@@_STL@@@_STL@@@_STL@@@2@@_STL@@QAEAAU?$_List_iterator@UtItem_00713DF0@@U?$_Nonconst_traits@UtItem_00713DF0@@@_STL@@@1@ABG@Z
// STLport's hash_map<>::operator[](), instantiated from the library headers. The iterator's constructor leaves it unset, as in the original.
#include <hash_map>
#include <list>

struct tItem_00713DF0
{
	int data[4];
};

typedef std::hash_map<unsigned short, std::list<tItem_00713DF0>::iterator> tIteratorMap_00713DF0;

#pragma code_seg(".text$00713DF0")
template std::list<tItem_00713DF0>::iterator &tIteratorMap_00713DF0::operator[](const unsigned short &);
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
