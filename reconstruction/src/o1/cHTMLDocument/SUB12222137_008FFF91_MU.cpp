// flags: o1
#include <string>
#include "gzcom.h"
#include "cRZString.h"

bool IsSpaceAt_008FFF91(const cRZString &str, uint32_t position);                   // 0x0090A929

// (a node of the hash tables below; the list goes on over the buckets)
struct cHtmlAttributeNode_008FFF91
{
	cHtmlAttributeNode_008FFF91 *next;
	cRZString name;                  // +0x04
};
struct cHtmlAttributeTable_008FFF91;
// codegen-only: the bodies of begin(), ++ and FindNextBucket() are given here (from the code at 0x0097C081,
// 0x008FF7E7 and 0x008FF123) because the original compiler saw them: it reuses the iterator's table word
// once the loop is over. With declarations only the function's frame is one slot larger.
// (Written from their code, not byte-verified here.)
struct cHtmlAttributeIterator_008FFF91
{
	cHtmlAttributeIterator_008FFF91(cHtmlAttributeNode_008FFF91 *n, cHtmlAttributeTable_008FFF91 *t) : node(n), table(t) {}
	cHtmlAttributeIterator_008FFF91 &operator++()
	{
		node = node->next ? node->next : FindNextBucket();
		return *this;
	}
	cHtmlAttributeNode_008FFF91 *FindNextBucket();
	cHtmlAttributeNode_008FFF91 *node;
	cHtmlAttributeTable_008FFF91 *table;
};
struct cHtmlAttributeTable_008FFF91
{
	uint32_t BucketOf(const cRZString &name) const;   // 0x008FEA32
	uint32_t BucketCount() const { return bucketsEnd - buckets; }
	cHtmlAttributeIterator_008FFF91 begin()
	{
		for (uint32_t i = 0; i < BucketCount(); ++i)
			if (buckets[i])
				return cHtmlAttributeIterator_008FFF91(buckets[i], this);
		return cHtmlAttributeIterator_008FFF91(0, this);
	}

	uint32_t functors;
	cHtmlAttributeNode_008FFF91 **buckets;
	cHtmlAttributeNode_008FFF91 **bucketsEnd;
	cHtmlAttributeNode_008FFF91 **bucketsCapacity;
	uint32_t count;
};
inline cHtmlAttributeNode_008FFF91 *cHtmlAttributeIterator_008FFF91::FindNextBucket()
{
	uint32_t i = table->BucketOf(node->name) + 1;
	while (i < table->BucketCount())
	{
		if (table->buckets[i])
			return table->buckets[i];
		++i;
	}
	return 0;
}

class cHTMLDocument_008FFF91
{
public:
	virtual void vfn_0x00_008FFF91() = 0; virtual void vfn_0x04_008FFF91() = 0; virtual void vfn_0x08_008FFF91() = 0;
	virtual void vfn_0x0C_008FFF91() = 0; virtual void vfn_0x10_008FFF91() = 0; virtual void vfn_0x14_008FFF91() = 0;
	virtual void vfn_0x18_008FFF91() = 0; virtual void vfn_0x1C_008FFF91() = 0; virtual void vfn_0x20_008FFF91() = 0;
	virtual void vfn_0x24_008FFF91() = 0;
	virtual bool vfn_0x28_008FFF91() = 0;

	void GetToken_008FFF91(bool atEnd);
	bool ParseDocumentType();
	bool ParseText_008FFF91();        // 0x008FFAC2
	void ReadAttributes_008FFF91();   // 0x009056DA

protected:
	uint8_t pad_0x04[0x28 - 0x04];
	bool pending;                    // +0x28
	uint8_t pad_0x29[0x70 - 0x29];
	cRZString htmlVersion;           // +0x70
	cRZString language;              // +0x84
	uint8_t pad_0x98[0xD4 - 0x98];
	cRZString tagName;               // +0xD4
	int32_t tokenType;               // +0xE8 (0 none yet, 1 end, 3 text, else a tag's id)
	cRZString tagRest;               // +0xEC (what follows the tag's name)
	uint8_t pad_0x100[0x114 - 0x100];
	cHtmlAttributeTable_008FFF91 attributes;  // +0x114
	uint8_t pad_0x128[0x180 - 0x128];
	cRZString text;                  // +0x180
	uint32_t position;               // +0x194
};

#pragma code_seg(".text$008FFF91")
bool cHTMLDocument_008FFF91::ParseDocumentType()
{
	cRZString kind(tagRest.Left(4));
	kind.MakeUpper();
	if (kind == "HTML")
	{
		for (cHtmlAttributeIterator_008FFF91 it = attributes.begin(); it.node; ++it)
		{
			cRZString name(it.node->name);
			name.MakeUpper();
			uint32_t start = name.find("DTD HTML", 0);
			if (start < name.size())
			{
				++start;
				while (start < name.size() && IsSpaceAt_008FFF91(name, start))
					++start;
				uint32_t end = start;
				while (end < name.size() && (static_cast<uint32_t>(name[end] - '0') < 10 || name[end] == '.'))
					++end;
				htmlVersion.assign(name, start, end - start);
				uint32_t size = name.size();
				if (name[size - 4] == '/' && name[size - 3] == '/')
					language.assign(name, size - 2, 2);
				break;
			}
		}
		return vfn_0x28_008FFF91();
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
