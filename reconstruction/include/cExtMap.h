#ifndef SC4_CEXTMAP_H
#define SC4_CEXTMAP_H

#include "tExtTree.h"

struct cGZPersistResourceKey;
class cIGZString;

// the type-to-extension map (vtable 0x00AD92CC)
// Its name in the 64-bit Mac edition (names/mac64_pairs.tsv): cGZRESIDtoExtensionMap.
class cExtMap
{
public:
	cExtMap();      // 0x0097B3CE
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Add(uint32_t typeId, cIGZString const &extension);
	virtual bool ExtensionToRESID(cIGZString const &extension, uint32_t *outType);
	virtual bool RESIDToExtension(cGZPersistResourceKey const *key, cIGZString *outExt);
	virtual void EraseAll();
	virtual void Copy(cExtMap const *src);
	virtual ~cExtMap() {}
	virtual void V9();
private:
	uint32_t refCount;
	tExtTree tree;
};

#endif
