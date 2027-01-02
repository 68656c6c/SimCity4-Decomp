// flags: o1
// cRZUnknownList (name inferred): the framework's cIGZUnknownList, a list of
// reference-counted cIGZUnknown pointers (vtable 0x00ACE650). Interface as in
// gzcom-dll; EnumElements and ConstEnumElements share one body.
#include "cIGZUnknownEnumerator.h"
#include "cRZUnknownList.h"

#pragma code_seg(".text$0090D9AE")
// (0x12E: GZIID_cIGZUnknownList; the goto reproduces the original block order)
bool cRZUnknownList::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0x12E)
		goto found;
	if (iid == 1)
	{
found:
		*outPtr = this;
		AddRef();
		return true;
	}
	return false;
}

#pragma code_seg(".text$0090D9D3")
uint32_t cRZUnknownList::Release()
{
	if (refCount > 1)
		return --refCount;
	delete this;
	return 0;
}

#pragma code_seg(".text$0090D9EA")
bool cRZUnknownList::CopyFrom(const cIGZUnknownList &list)
{
	Clear();
	return Push_Front(list);
}

#pragma code_seg(".text$0090DA48")
bool cRZUnknownList::EnumElements(cIGZUnknown &object, cIGZUnknown *context, uint32_t iid)
{
	cIGZUnknownEnumerator &enumerator = static_cast<cIGZUnknownEnumerator &>(object);
	List::iterator end = elements.end();
	for (List::iterator it = elements.begin(); it != end; ++it)
		enumerator.Enumerate(*it, context, iid);
	return true;
}

#pragma code_seg(".text$0090DA78")
bool cRZUnknownList::Peek_Front(uint32_t iid, void **outPtr)
{
	if (!elements.empty())
		return elements.front()->QueryInterface(iid, outPtr);
	return false;
}

#pragma code_seg(".text$0090DA8D")
bool cRZUnknownList::Peek_Back(uint32_t iid, void **outPtr)
{
	if (!elements.empty())
		return elements.back()->QueryInterface(iid, outPtr);
	return false;
}

#pragma code_seg(".text$0090DAA3")
bool cRZUnknownList::Clear()
{
	elements.clear();
	return true;
}

#pragma code_seg(".text$0090DB0B")
uint32_t cRZUnknownList::GetSize()
{
	return elements.size();
}

#pragma code_seg(".text$0090DB1C")
bool cRZUnknownList::GetElement(uint32_t index, uint32_t iid, void **outPtr)
{
	if (index < elements.size())
	{
		List::iterator it = elements.begin();
		for (uint32_t i = 0; it != elements.end() && i < index; i++)
			++it;
		return (*it)->QueryInterface(iid, outPtr);
	}
	return false;
}

#pragma code_seg(".text$0090DB64")
bool cRZUnknownList::Pop_Front(uint32_t iid, void **outPtr)
{
	if (!elements.empty())
	{
		bool result = elements.front()->QueryInterface(iid, outPtr);
		if (result)
			elements.pop_front();
		return result;
	}
	return false;
}

#pragma code_seg(".text$0090DB98")
bool cRZUnknownList::Pop_Back(uint32_t iid, void **outPtr)
{
	if (!elements.empty())
	{
		bool result = elements.back()->QueryInterface(iid, outPtr);
		if (result)
			elements.pop_back();
		return result;
	}
	return false;
}

#pragma code_seg(".text$0090DC0F")
cRZUnknownList::cRZUnknownList() : refCount(0)
{
}

#pragma code_seg(".text$0090DC2F")
cRZUnknownList::~cRZUnknownList()
{
}

#pragma code_seg(".text$0090DC3D")
bool cRZUnknownList::Push_Front(cIGZUnknown *element)
{
	elements.push_front(cRZAutoRefCount<cIGZUnknown>(element));
	return true;
}

// (the other list's elements, in order, ahead of this list's)
#pragma code_seg(".text$0090DC6A")
bool cRZUnknownList::Push_Front(const cIGZUnknownList &list)
{
	cIGZUnknown *element;
	List added;
	cIGZUnknownList &other = const_cast<cIGZUnknownList &>(list);
	uint32_t count = other.GetSize();
	for (uint32_t i = 0; i < count; i++)
	{
		if (other.GetElement(i, 1, (void **)&element))
		{
			added.push_back(cRZAutoRefCount<cIGZUnknown>(element));
			element->Release();
			element = NULL;
		}
	}
	elements.insert(elements.begin(), added.begin(), added.end());
	return true;
}

#pragma code_seg(".text$0090DD09")
bool cRZUnknownList::Push_Back(cIGZUnknown *element)
{
	elements.push_back(cRZAutoRefCount<cIGZUnknown>(element));
	return true;
}

#pragma code_seg(".text$0090DD36")
bool cRZUnknownList::Push_Back(const cIGZUnknownList &list)
{
	cIGZUnknownList &other = const_cast<cIGZUnknownList &>(list);
	uint32_t count = other.GetSize();
	for (uint32_t i = 0; i < count; i++)
	{
		cIGZUnknown *element;
		if (other.GetElement(i, 1, (void **)&element))
		{
			elements.push_back(cRZAutoRefCount<cIGZUnknown>(element));
			element->Release();
			element = NULL;
		}
	}
	return true;
}

#pragma code_seg(".text$0090DDA0")
bool cRZUnknownList::CreateClone(cIGZUnknownList **outList)
{
	*outList = new cRZUnknownList;
	(*outList)->AddRef();
	return (*outList)->Push_Front(*this);
}

#pragma code_seg()
