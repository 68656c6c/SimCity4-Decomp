#ifndef SC4_CGZALLOCATORSERVICESTLALLOCATOR_H
#define SC4_CGZALLOCATORSERVICESTLALLOCATOR_H
// Allocator of the game's containers that take their memory from the framework's allocator service. The name is the original one: the Mac build
// has it for the list functions 0x00413F70 (cISC4Occupant *), 0x00411D70 (cISC4NeighborConnection) and others (work/gx/winmac.tsv). The names
// GetService and service are ours. cRZFastSTLAllocator (0x005BBFD0) is another class: it does not ask the service.
#include <new>
#include <stddef.h>
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"
#include "cRZAutoRefCount.h"

cIGZFramework *RZGetFramework();   // 0x008793EC

template <> cRZAutoRefCount<cIGZAllocatorService>::~cRZAutoRefCount();   // 0x00411870, called and not expanded

template <class T> class cGZAllocatorServiceSTLAllocator
{
public:
	typedef T value_type;
	typedef T *pointer;
	typedef const T *const_pointer;
	typedef T &reference;
	typedef const T &const_reference;
	typedef size_t size_type;
	typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef cGZAllocatorServiceSTLAllocator<U> other; };

	cGZAllocatorServiceSTLAllocator() {}
	cGZAllocatorServiceSTLAllocator(const cGZAllocatorServiceSTLAllocator &) {}
	template <class U> cGZAllocatorServiceSTLAllocator(const cGZAllocatorServiceSTLAllocator<U> &) {}

	pointer address(reference x) const { return &x; }
	const_pointer address(const_reference x) const { return &x; }
	T *allocate(size_type n, const void * = 0) { return (T *)GetService()->Allocate(n * sizeof(T)); }
	void deallocate(T *p, size_type) { GetService()->Deallocate(p); }
	size_type max_size() const { return 0x0fffffff; }
	void construct(T *p, const T &value) { new (p) T(value); }
	void destroy(T *p) { p->~T(); }

private:
	// Asks the framework for the service the first time. The two inline calls on found (AsPPObj and the conversion to a pointer) are inferred:
	// they give no code, but use up inlining budget, and 0x006A3ED0 expands the right number of container destructors only with them.
	static cIGZAllocatorService *GetService()
	{
		if (service == 0)
		{
			cRZAutoRefCount<cIGZAllocatorService> found;
			cIGZFramework *framework = RZGetFramework();
			if (framework)
				framework->GetSystemService(0x3ae4bea3, 0x3ae4beab, (void **)found.AsPPObj());
			service = found;
		}
		return service;
	}

	// One for each type of element: 0x00B207E4 for cISC4Occupant *, 0x00B207DC for cRZAutoRefCount<cISC4NeighborConnection>, 0x00B207E0 for
	// cRZAutoRefCount<cISC4RegionalCity>, 0x00B20D58 for cRZAutoRefCount<cISC4NeighborDeal>, 0x00B45238 for cISC4NetworkOccupant *.
	// Declared only: the game has them in its data.
	static cIGZAllocatorService *service;
};

template <class T, class U> inline bool operator==(const cGZAllocatorServiceSTLAllocator<T> &, const cGZAllocatorServiceSTLAllocator<U> &) { return true; }
template <class T, class U> inline bool operator!=(const cGZAllocatorServiceSTLAllocator<T> &, const cGZAllocatorServiceSTLAllocator<U> &) { return false; }

#endif
