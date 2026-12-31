// flags: o1
// cGZPersistResourceManager (clsid 0x656B8F27, interface cIGZPersistResourceManager
// 0x656B8EFC; primary vtable 0x00AD89D0, cRZSystemService base at +4 with
// vtable 0x00AD899C, cRZUnknown base at +8 with 0x00AD8984): the resource
// manager. It keeps the registered resources, the object factories and a
// deque of database segments, each behind a critical section of its own.
// The interface follows gzcom-dll's cIGZPersistResourceManager; overloads are
// listed in the order the compiler lays them out (reversed per group), which
// the primary vtable confirms. Names marked (inferred) come from evidence.
#include <stddef.h>
#include <deque>
#include <list>
#include <algorithm>
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cGZPersistResourceKey.h"
#include "cRZCriticalSection.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistDBSegment.h"
#include "cIGZPersistResource.h"
#include "cIGZPersistResourceFactory.h"
#include "cRZSystemService.h"
#include "cIGZPersistResourceKeyFilter.h"
#include "cIGZPersistCacheStrategy.h"
#include "tFactoryIterator.h"
#include "tFactoryTable.h"
#include "tTypeTable.h"
#include "cGZPersistResourceManager.h"

class cGZPersistResourceKeyFilter : public cIGZPersistResourceKeyFilter
{
public:
	cGZPersistResourceKeyFilter() : refCount(0) {}
	virtual ~cGZPersistResourceKeyFilter() {}

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool IsKeyIncluded(cGZPersistResourceKey const &key);

protected:
	uint32_t refCount;
};

class cGZPersistResourceKeyFilterByType : public cGZPersistResourceKeyFilter
{
public:
	cGZPersistResourceKeyFilterByType(uint32_t type) : type(type) {}
	virtual ~cGZPersistResourceKeyFilterByType() {}

	virtual bool IsKeyIncluded(cGZPersistResourceKey const &key);

protected:
	uint32_t type;
};

class cGZPersistResourceKeyList : public cIGZPersistResourceKeyList
{
public:
	cGZPersistResourceKeyList();
	virtual ~cGZPersistResourceKeyList() {}

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Insert(const cGZPersistResourceKey &key);
	virtual bool Insert(const cIGZPersistResourceKeyList &list);
	virtual bool Erase(const cGZPersistResourceKey &key);
	virtual bool EraseAll();
	virtual void EnumKeys(EnumKeysFunctionPtr fn, void *context) const;
	virtual bool IsPresent(const cGZPersistResourceKey &key) const;
	virtual uint32_t Size() const;
	virtual const cGZPersistResourceKey &GetKey(uint32_t index) const;

protected:
	static void InsertKeyCallback(const cGZPersistResourceKey &key, void *context);

	typedef std::deque<cGZPersistResourceKey> ResourceKeyDeque;
	uint32_t unknown04;      // +0x04
	uint32_t unknown08;
	uint32_t unknown0C;
	uint32_t unknown10;
	uint32_t refCount;       // +0x14
	ResourceKeyDeque keys;   // +0x18
};

// (the two hash tables of the factory bookkeeping: the object factory ids by
// resource type at +0x3C, the factories by id at +0x28; only lookups are
// called, so they are stood in for by their out-of-line members)
struct tFactoryNode
{
	tFactoryNode *next;   // +0x00
	uint32_t key;         // +0x04
	uint32_t value;       // +0x08
};

#pragma code_seg(".text$00972B51")
bool cGZPersistResourceManager::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x656B8EFC)
		return cRZSystemService::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZPersistResourceManager *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$00972B73")
bool cGZPersistResourceManager::RegisterDBSegment(cIGZPersistDBSegment &segment)
{
	return RegisterDBSegmentFront(segment);
}

#pragma code_seg(".text$00972BBF")
bool cGZPersistResourceManager::CloseDBRecord(const cGZPersistResourceKey &key, cIGZPersistDBRecord **record)
{
	bool result = (*record)->Close();
	(*record)->Release();
	return result;
}

#pragma code_seg(".text$00972BDC")
bool cGZPersistResourceManager::Save(const cGZPersistResourceKey &key, cIGZPersistDBSegment *segment)
{
	cIGZPersistResource *resource = NULL;
	bool result = false;
	if (GetResource(key, 0x456B8F1D, (void **)&resource, 0, 0))
	{
		result = SaveResource(resource, key, segment);
		resource->Release();
	}
	return result;
}

#pragma code_seg(".text$00972C24")
bool cGZPersistResourceManager::SaveResource(cIGZPersistResource *resource, const cGZPersistResourceKey &key, cIGZPersistDBSegment *segment)
{
	cIGZPersistDBRecord *record = NULL;
	cIGZPersistResourceFactory *factory = NULL;
	bool result;
	if (segment->TestForRecord(resource->GetKey()))
		result = segment->OpenRecord(resource->GetKey(), &record, 3);
	else
		result = segment->CreateNewRecord(key, &record);
	if (result && FindObjectFactory(resource, &factory))
	{
		if (factory->Write(*resource, *record))
		{
			if (segment->CloseRecord(&record))
			{
				record = NULL;
				result = true;
			}
		}
		factory->Release();
	}
	if (record)
		segment->AbortRecord(&record);
	return result;
}

#pragma code_seg(".text$00972CDC")
bool cGZPersistResourceManager::Save(cIGZPersistResourceKeyList *list, cIGZPersistDBSegment *segment)
{
	uint32_t i = 0;
	bool result = true;
	uint32_t count = list->Size();
	for (; i < count; i++)
	{
		if (!Save(list->GetKey(i), segment))
			result = false;
	}
	return result;
}

#pragma code_seg(".text$00972D30")
bool cGZPersistResourceManager::FindObjectFactory(cIGZPersistResource *resource, cIGZPersistResourceFactory **factory)
{
	return FindObjectFactory(resource->GetType(), factory);
}

#pragma code_seg(".text$00972D4E")
bool cGZPersistResourceManager::FindObjectFactory(const cGZPersistResourceKey &key, cIGZPersistResourceFactory **factory)
{
	return FindObjectFactory(key.type, factory);
}

#pragma code_seg(".text$00972D60")
bool cGZPersistResourceManager::GetPrivateResource(const cGZPersistResourceKey &key, uint32_t riid, void **ppv, uint32_t unknown1, cIGZUnknown *unknown2)
{
	cIGZPersistResource *resource;
	bool result = false;
	if (GetResourceInternal(key, 0x456B8F1D, (void **)&resource, unknown1, (cIGZUnknown *)unknown2))
	{
		result = resource->QueryInterface(riid, ppv);
		resource->Release();
	}
	return result;
}

#pragma code_seg(".text$00972DA2")
bool cGZPersistResourceManager::GetNewResource(const cGZPersistResourceKey &key, uint32_t riid, void **ppv, uint32_t unknown1, cIGZUnknown *unknown2)
{
	cRZCriticalSectionHolder lock(createLock);
	cIGZPersistResource *resource = NULL;
	bool result = false;
	if (CreateResourceInternal(&key, 0x456B8F1D, (void **)&resource, unknown1, unknown2))
	{
		resource->SetKey(key);
		if (resource->QueryInterface(riid, ppv))
		{
			result++;
			RegisterResourceInternal(key, resource);
		}
		resource->Release();
		resource = NULL;
	}
	return result;
}

#pragma code_seg(".text$00972E2B")
bool cGZPersistResourceManager::RegisterResource(const cGZPersistResourceKey &key, cIGZPersistResource &resource)
{
	resource.SetKey(key);
	return RegisterResource(&resource);
}

#pragma code_seg(".text$00972E4B")
bool cGZPersistResourceManager::RegisterResource(cIGZPersistResource *resource)
{
	if (!resource)
		return false;
	cRZCriticalSectionHolder lock(createLock);
	cGZPersistResourceKey key = resource->GetKey();
	bool result = HasRegisteredResource(key);
	if (!result)
		result = RegisterResourceInternal(key, resource);
	return result;
}

#pragma code_seg(".text$00972EAE")
bool cGZPersistResourceManager::GetResourceInternal(const cGZPersistResourceKey &key, uint32_t riid, void **ppv, uint32_t unknown1, cIGZUnknown *unknown2)
{
	cIGZPersistResourceFactory *factory;
	cIGZPersistDBSegment *segment;
	bool result = false;
	if (FindObjectFactory(key, &factory))
	{
		if (FindDBSegment(key, &segment))
		{
			if (ReadResourceFromSegment(key, factory, segment, riid, ppv, unknown1, unknown2))
				result++;
			segment->Release();
		}
		factory->Release();
	}
	return result;
}

#pragma code_seg(".text$00972F1D")
bool cGZPersistResourceManager::ReadResourceFromSegment(const cGZPersistResourceKey &key, cIGZPersistResourceFactory *factory, cIGZPersistDBSegment *segment, uint32_t riid, void **ppv, uint32_t unknown1, cIGZUnknown *unknown2)
{
	cIGZPersistDBRecord *record = NULL;
	bool result = false;
	if (segment->OpenRecord(key, &record, 1))
	{
		cIGZPersistResource *resource = NULL;
		if (factory->CreateInstance(*record, 0x456B8F1D, (void **)&resource, unknown1, unknown2))
		{
			resource->SetKey(key);
			result = resource->QueryInterface(riid, ppv);
			segment->CloseRecord(record);
			record->Release();
			resource->Release();
		}
		else
			segment->AbortRecord(&record);
	}
	else if (record)
		segment->AbortRecord(&record);
	return result;
}

#pragma code_seg(".text$00972FAE")
bool cGZPersistResourceManager::CreateResourceInternal(const cGZPersistResourceKey *key, uint32_t riid, void **ppv, uint32_t unknown1, cIGZUnknown *unknown2)
{
	cIGZPersistResourceFactory *factory = NULL;
	bool result = false;
	if (FindObjectFactory(*key, &factory))
	{
		result = factory->CreateInstance(key->type, riid, ppv, unknown1, unknown2);
		factory->Release();
	}
	return result;
}

#pragma code_seg(".text$009732C7")
uint32_t cGZPersistResourceManager::GetFactoryCount()
{
	cRZCriticalSectionHolder lock(factoryLock);
	return factories.count;
}

#pragma code_seg(".text$0097371F")
bool cGZPersistResourceManager::TestDBSegment(cIGZPersistDBSegment &segment)
{
	cRZCriticalSectionHolder lock(resourceLock);
	bool result = false;
	std::deque<cIGZPersistDBSegment *>::iterator it = segments.begin();
	std::deque<cIGZPersistDBSegment *>::iterator end = segments.end();
	for (; it != end; ++it)
	{
		if (*it == &segment)
		{
			result = true;
			break;
		}
	}
	return result;
}

#pragma code_seg(".text$0097377F")
bool cGZPersistResourceManager::FindDBSegment(const cGZPersistResourceKey &key, cIGZPersistDBSegment **segment)
{
	cRZCriticalSectionHolder lock(resourceLock);
	*segment = NULL;
	bool result = false;
	std::deque<cIGZPersistDBSegment *>::iterator it = segments.begin();
	std::deque<cIGZPersistDBSegment *>::iterator end = segments.end();
	for (; it != end; ++it)
	{
		cIGZPersistDBSegment *candidate = *it;
		if (candidate->TestForRecord(key))
		{
			*segment = candidate;
			candidate->AddRef();
			result = true;
			break;
		}
	}
	return result;
}

#pragma code_seg(".text$009737FA")
bool cGZPersistResourceManager::FindDBSegment(uint32_t segmentID, cIGZPersistDBSegment **segment)
{
	cRZCriticalSectionHolder lock(resourceLock);
	*segment = NULL;
	bool result = false;
	std::deque<cIGZPersistDBSegment *>::iterator it = segments.begin();
	std::deque<cIGZPersistDBSegment *>::iterator end = segments.end();
	for (; it != end; ++it)
	{
		cIGZPersistDBSegment *candidate = *it;
		if (candidate->GetSegmentID() == segmentID)
		{
			*segment = candidate;
			candidate->AddRef();
			result = true;
			break;
		}
	}
	return result;
}

#pragma code_seg(".text$00973873")
uint32_t cGZPersistResourceManager::GetSegmentCount()
{
	cRZCriticalSectionHolder lock(resourceLock);
	return segments.size();
}

#pragma code_seg(".text$009738A2")
uint32_t cGZPersistResourceManager::EnumerateDBSegments(cIGZPersistDBSegment **out, uint32_t *count)
{
	uint32_t size = segments.size();
	if (out && *count)
	{
		uint32_t n = std::min(*count, size);
		*count = 0;
		std::deque<cIGZPersistDBSegment *>::iterator it = segments.begin();
		while (*count < n)
		{
			out[*count] = *it;
			out[*count]->AddRef();
			++it;
			(*count)++;
		}
	}
	return size;
}

#pragma code_seg(".text$0097391B")
void cGZPersistResourceManager::EnumerateDBSegments(bool (__cdecl *callback)(cIGZPersistDBSegment *, void *), void *context)
{
	if (callback)
	{
		std::deque<cIGZPersistDBSegment *>::iterator it = segments.begin();
		std::deque<cIGZPersistDBSegment *>::iterator end = segments.end();
		for (; it != end; ++it)
		{
			cIGZPersistDBSegment *segment = *it;
			if (!callback(segment, context))
				break;
		}
	}
}

#pragma code_seg(".text$00973964")
bool cGZPersistResourceManager::TestForKey(const cGZPersistResourceKey &key)
{
	cRZCriticalSectionHolder lock(resourceLock);
	bool result = false;
	std::deque<cIGZPersistDBSegment *>::iterator it = segments.begin();
	std::deque<cIGZPersistDBSegment *>::iterator end = segments.end();
	for (; it != end; ++it)
	{
		if ((*it)->TestForRecord(key))
		{
			result = true;
			break;
		}
	}
	return result;
}

#pragma code_seg(".text$00973D88")
cIGZPersistDBSegment *cGZPersistResourceManager::GetSegmentByIndex(uint32_t index)
{
	cRZCriticalSectionHolder lock(resourceLock);
	cIGZPersistDBSegment *result = NULL;
	if (index < segments.size())
		result = segments[index];
	return result;
}

#pragma code_seg(".text$009731C2")
uint32_t cGZPersistResourceManager::GetResourceList(cIGZPersistResourceKeyList **list, cIGZPersistResourceKeyFilter *filter)
{
	cRZCriticalSectionHolder lock(createLock);
	uint32_t count = 0;
	cGZPersistResourceKeyList *keyList = new cGZPersistResourceKeyList();
	keyList->AddRef();
	*list = keyList;
	for (std::list<cIGZPersistCacheStrategy *>::iterator it = cacheStrategies.begin(); it != cacheStrategies.end(); ++it)
		count += (*it)->GetCachedResourceList(keyList, filter);
	return count;
}

#pragma code_seg(".text$009739CB")
uint32_t cGZPersistResourceManager::GetAvailableResourceList(cIGZPersistResourceKeyList **list, cIGZPersistResourceKeyFilter *filter)
{
	cRZCriticalSectionHolder lock(createLock);
	uint32_t count = 0;
	cGZPersistResourceKeyList *keyList = new cGZPersistResourceKeyList();
	keyList->AddRef();
	*list = keyList;
	std::deque<cIGZPersistDBSegment *>::iterator it = segments.begin();
	std::deque<cIGZPersistDBSegment *>::iterator end = segments.end();
	for (; it != end; ++it)
		count += (*it)->GetResourceKeyList(keyList, filter);
	return count;
}

#pragma code_seg(".text$00973239")
uint32_t cGZPersistResourceManager::GetResourceListForType(cIGZPersistResourceKeyList **list, uint32_t type)
{
	cIGZPersistResourceKeyFilter *filter = new cGZPersistResourceKeyFilterByType(type);
	filter->AddRef();
	uint32_t result = GetResourceList(list, filter);
	filter->Release();
	return result;
}

#pragma code_seg(".text$00973280")
uint32_t cGZPersistResourceManager::GetAvailableResourceListForType(cIGZPersistResourceKeyList **list, uint32_t type)
{
	cIGZPersistResourceKeyFilter *filter = new cGZPersistResourceKeyFilterByType(type);
	filter->AddRef();
	uint32_t result = GetAvailableResourceList(list, filter);
	filter->Release();
	return result;
}

#pragma code_seg(".text$009734DC")
bool cGZPersistResourceManager::IsGarbageCollectionActive()
{
	cRZCriticalSectionHolder lock(cacheLock);
	bool result = false;
	for (std::list<cIGZPersistCacheStrategy *>::iterator it = cacheStrategies.begin(); it != cacheStrategies.end(); ++it)
		result |= (*it)->IsGarbageCollectionActive();
	return result;
}

#pragma code_seg(".text$00973526")
void cGZPersistResourceManager::SetGarbageCollectionActive(bool active)
{
	cRZCriticalSectionHolder lock(cacheLock);
	for (std::list<cIGZPersistCacheStrategy *>::iterator it = cacheStrategies.begin(); it != cacheStrategies.end(); ++it)
		(*it)->SetGarbageCollectionActive(active);
}

#pragma code_seg(".text$009735B8")
bool cGZPersistResourceManager::ForceGarbageCollection()
{
	cRZCriticalSectionHolder lock(createLock);
	bool result = false;
	for (std::list<cIGZPersistCacheStrategy *>::iterator it = cacheStrategies.begin(); it != cacheStrategies.end(); ++it)
		result |= (*it)->ForceGarbageCollection();
	return result;
}

#pragma code_seg(".text$00972FF2")
uint32_t cGZPersistResourceManager::AllocateNewResourceInstance()
{
	cRZCriticalSectionHolder lock(cacheLock);
	return nextNewInstance++;
}

#pragma code_seg(".text$00973023")
uint32_t cGZPersistResourceManager::GetNewResourceGroup()
{
	cRZCriticalSectionHolder lock(cacheLock);
	return newResourceGroup;
}

#pragma code_seg(".text$009730CC")
bool cGZPersistResourceManager::GetNewResource(uint32_t type, uint32_t riid, void **ppv, uint32_t unknown1, cIGZUnknown *unknown2)
{
	cRZCriticalSectionHolder lock(createLock);
	bool result = false;
	cGZPersistResourceKey key(type, GetNewResourceGroup(), AllocateNewResourceInstance());
	cIGZPersistResource *resource;
	if (CreateResourceInternal(&key, 0x456B8F1D, (void **)&resource, unknown1, unknown2))
	{
		resource->SetKey(key);
		if (resource->QueryInterface(riid, ppv))
		{
			result++;
			RegisterResourceInternal(key, resource);
		}
		resource->Release();
	}
	return result;
}

#pragma code_seg(".text$009732EB")
bool cGZPersistResourceManager::GetResource(const cGZPersistResourceKey &key, uint32_t riid, void **ppv, uint32_t unknown1, cIGZUnknown *unknown2)
{
	cRZCriticalSectionHolder lock(createLock);
	cRZAutoRefCount<cIGZPersistResource> resource;
	bool result = false;
	for (std::list<cIGZPersistCacheStrategy *>::iterator it = cacheStrategies.begin(); it != cacheStrategies.end() && !result; ++it)
	{
		cIGZPersistCacheStrategy *strategy = *it;
		if (strategy->GetResource(key, (cIGZPersistResource **)resource.AsPPVoid()))
			result = true;
	}
	if (!result)
	{
		if (GetResourceInternal(key, 0x456B8F1D, resource.AsPPVoid(), unknown1, unknown2))
			RegisterResourceInternal(key, resource);
		else
			goto done;
	}
	result = resource->QueryInterface(riid, ppv);
done:
	return result;
}

#pragma code_seg(".text$0097341B")
bool cGZPersistResourceManager::UnregisterResource(const cGZPersistResourceKey &key)
{
	cRZCriticalSectionHolder lock(createLock);
	bool result = false;
	for (std::list<cIGZPersistCacheStrategy *>::iterator it = cacheStrategies.begin(); it != cacheStrategies.end() && !result; ++it)
	{
		cIGZPersistCacheStrategy *strategy = *it;
		if (strategy->HasCachedResource(key))
			result = strategy->UncacheResource(key);
	}
	return result;
}

#pragma code_seg(".text$00973485")
bool cGZPersistResourceManager::HasRegisteredResource(const cGZPersistResourceKey &key)
{
	cRZCriticalSectionHolder lock(createLock);
	bool result = false;
	for (std::list<cIGZPersistCacheStrategy *>::iterator it = cacheStrategies.begin(); it != cacheStrategies.end() && !result; ++it)
	{
		if ((*it)->HasCachedResource(key))
			result++;
	}
	return result;
}

#pragma code_seg(".text$009733C6")
bool cGZPersistResourceManager::RegisterResourceInternal(const cGZPersistResourceKey &key, cIGZPersistResource *resource)
{
	bool result = false;
	for (std::list<cIGZPersistCacheStrategy *>::iterator it = cacheStrategies.begin(); it != cacheStrategies.end() && !result; ++it)
	{
		cIGZPersistCacheStrategy *strategy = *it;
		if (strategy->CanCacheResource(key))
		{
			strategy->CacheResource(key, *resource);
			result = true;
		}
	}
	return result;
}

#pragma code_seg(".text$0097437B")
bool cGZPersistResourceManager::RegisterDBSegmentFront(cIGZPersistDBSegment &segment)
{
	cRZCriticalSectionHolder lock(resourceLock);
	segment.AddRef();
	UnregisterDBSegment(segment);
	segments.push_front(&segment);
	return true;
}

#pragma code_seg(".text$009743C1")
bool cGZPersistResourceManager::RegisterDBSegmentBack(cIGZPersistDBSegment &segment)
{
	cRZCriticalSectionHolder lock(resourceLock);
	segment.AddRef();
	UnregisterDBSegment(segment);
	segments.push_back(&segment);
	return true;
}

#pragma code_seg(".text$009742B7")
bool cGZPersistResourceManager::UnregisterDBSegment(cIGZPersistDBSegment &segment)
{
	cRZCriticalSectionHolder lock(resourceLock);
	bool result = false;
	std::deque<cIGZPersistDBSegment *>::iterator it = segments.begin();
	std::deque<cIGZPersistDBSegment *>::iterator end = segments.end();
	for (; it != end; ++it)
	{
		cIGZPersistDBSegment *candidate = *it;
		if (candidate == &segment)
		{
			candidate->Release();
			segments.erase(it);
			result = true;
			break;
		}
	}
	return result;
}

#pragma code_seg(".text$00974042")
bool cGZPersistResourceManager::FindObjectFactory(uint32_t type, cIGZPersistResourceFactory **factory)
{
	cRZCriticalSectionHolder lock(factoryLock);
	bool result = false;
	tFactoryNode *typeNode = factoryTypes.Find(type);
	if (typeNode)
	{
		type = typeNode->value;
		tFactoryNode *node = factories.Find(type);
		if (node)
		{
			*factory = (cIGZPersistResourceFactory *)node->value;
			(*factory)->AddRef();
			result++;
		}
	}
	return result;
}

#pragma code_seg(".text$0097409E")
cIGZPersistResourceFactory *cGZPersistResourceManager::GetFactoryByIndex(uint32_t index)
{
	cRZCriticalSectionHolder lock(factoryLock);
	cIGZPersistResourceFactory *result = NULL;
	if (index < factories.count)
	{
		tFactoryIterator it = factories.begin();
		for (; index > 0; index--)
			it.Increment();
		result = (cIGZPersistResourceFactory *)it.node->value;
	}
	return result;
}

// (the result is never initialised before the |= below; the original has
// the same defect)
#pragma code_seg(".text$0097356D")
bool cGZPersistResourceManager::OnIdle(uint32_t totalIdleFrames)
{
	cRZCriticalSectionHolder lock(createLock);
	bool result;
	for (std::list<cIGZPersistCacheStrategy *>::iterator it = cacheStrategies.begin(); it != cacheStrategies.end(); ++it)
		result |= (*it)->OnIdle(totalIdleFrames);
	return result;
}

#pragma code_seg()
