// flags: o1
// std::map internals of cGZDBSegmentDirectoryFiles: the open-record map
// (+0x58, key = resource key, value = file name + list of open records) and
// the type-to-extension multimap (+0x4C).
#include "gzcom.h"
#include <string>
#include <map>
#include <list>
#include "cRZString.h"

class tRecObj;

struct tKey
{
	uint32_t type;
	uint32_t group;
	uint32_t instance;
	tKey() {}
	tKey(const tKey &o) : type(o.type), group(o.group), instance(o.instance) {}
	bool operator<(const tKey &o) const;   // 0x00662810
};

struct tRecData
{
	cRZString name;
	std::list<tRecObj *> records;
};

typedef std::map<tKey, tRecData> tRecMap;
typedef std::multimap<uint32_t, cRZString> tExtMapT;

template class std::map<tKey, tRecData>;
template class std::multimap<uint32_t, cRZString>;

struct tNameTmp
{
	void *vptr;
	std::string s;
	uint32_t ref;
	tNameTmp(const cIGZString &src);   // 0x0040AE00
};

// the type-to-extension map object (vtable 0x00AD92CC): refcount +4, tree +8
struct tExtOwner
{
	void *vptr;
	uint32_t refCount;
	tExtMapT map;
	bool AddRESIDtoExtensionAssociation(uint32_t typeId, const cIGZString &extension);
};

#pragma code_seg(".text$0097B612")
bool tExtOwner::AddRESIDtoExtensionAssociation(uint32_t typeId, const cIGZString &extension)
{
	tNameTmp name(extension);
	std::pair<const uint32_t, cRZString> entry(typeId, *reinterpret_cast<cRZString *>(&name));
	tExtMapT::iterator it = map.insert(entry);
	return it != map.end();
}

#pragma code_seg()

// @place 00979A01 ??0?$_Rb_tree_base@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@V?$allocator@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@@2@@_STL@@QAE@ABV?$allocator@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@@1@@Z
// @place 00979A17 ?_M_lower_bound@?$_Rb_tree@UtKey@@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@U?$_Select1st@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@@3@U?$less@UtKey@@@3@V?$allocator@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@@3@@_STL@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@@2@ABUtKey@@@Z
// @place 0097A68D ??_G?$pair@$$CBUtKey@@UtRecData@@@_STL@@QAEPAXI@Z
// @place 0097AC18 ??0?$pair@$$CBUtKey@@UtRecData@@@_STL@@QAE@ABU01@@Z
// @place 0097AC41 ??0?$pair@$$CBUtKey@@UtRecData@@@_STL@@QAE@ABUtKey@@ABUtRecData@@@Z
// @place 0097AE7D ?_M_create_node@?$_Rb_tree@UtKey@@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@U?$_Select1st@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@@3@U?$less@UtKey@@@3@V?$allocator@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@@3@@_STL@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@@2@ABU?$pair@$$CBUtKey@@UtRecData@@@2@@Z
// @place 0097B33C ?_M_insert@?$_Rb_tree@UtKey@@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@U?$_Select1st@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@@3@U?$less@UtKey@@@3@V?$allocator@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@@3@@_STL@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@U?$_Nonconst_traits@U?$pair@$$CBUtKey@@UtRecData@@@_STL@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBUtKey@@UtRecData@@@2@0@Z
// @place 00979E59 ??0tRecData@@QAE@XZ
