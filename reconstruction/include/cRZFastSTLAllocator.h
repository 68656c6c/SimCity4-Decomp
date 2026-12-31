#ifndef SC4_CRZFASTSTLALLOCATOR_H
#define SC4_CRZFASTSTLALLOCATOR_H
// Allocator for the lists of the game that take their nodes from the framework's allocator service. The name is the original one
// (names/mac64_pairs.tsv, 0x005BBFD0). The names of the members that the standard library does not ask for are ours.
#include <new>
#include <stddef.h>
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"
#include "cRZAutoRefCount.h"

cIGZFramework *RZGetFramework();   // 0x008793EC

template <> cRZAutoRefCount<cIGZAllocatorService>::~cRZAutoRefCount();   // 0x00411870, called and not expanded

template <class T> class cRZFastSTLAllocator
{
public:
	typedef T value_type;
	typedef T *pointer;
	typedef const T *const_pointer;
	typedef T &reference;
	typedef const T &const_reference;
	typedef size_t size_type;
	typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef cRZFastSTLAllocator<U> other; };

	cRZFastSTLAllocator() {}
	cRZFastSTLAllocator(const cRZFastSTLAllocator &) {}
	template <class U> cRZFastSTLAllocator(const cRZFastSTLAllocator<U> &) {}

	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	T *allocate(size_type n, const void * = 0) { return (T *)GetService()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { GetService()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &value) { new (p) T(value); }
	void destroy(T *p) { p->~T(); }

private:
	// Asks the framework for the service the first time.
	static cIGZAllocatorService *GetService()
	{
		if (service == 0)
		{
			cRZAutoRefCount<cIGZAllocatorService> found;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)&found.p);
			service = found.p;
		}
		return service;
	}

	// One for each type of element: 0x00B207E4 for the lists of cISC4Occupant *, 0x00B207DC for those of cISC4NeighborConnection.
	// Declared only: the game has them in its data.
	static cIGZAllocatorService *service;
};

template <class T, class U> inline bool operator==(const cRZFastSTLAllocator<T> &, const cRZFastSTLAllocator<U> &) { return true; }
template <class T, class U> inline bool operator!=(const cRZFastSTLAllocator<T> &, const cRZFastSTLAllocator<U> &) { return false; }

#endif
