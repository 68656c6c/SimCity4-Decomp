#include <list>
#include <vector>
#include <stddef.h>
#include <new>
#include "cIGZAllocatorService.h"
#include "cIGZFramework.h"
#include "cSC4NetworkTool.h"

cIGZFramework *__cdecl RZGetFramework();
struct cAllocatorRef_00639170 { cIGZAllocatorService *p; ~cAllocatorRef_00639170(); };   // dtor 0x411870
extern cIGZAllocatorService *DAT_00b207e4_00639170;
inline cIGZAllocatorService *GetAllocator_00639170()
{
    if (DAT_00b207e4_00639170 == 0) {
        cAllocatorRef_00639170 ref;
        ref.p = DAT_00b207e4_00639170;
        cIGZFramework *fw = RZGetFramework();
        if (fw != 0)
            fw->GetSystemService(0x3ae4bea3, 0x3ae4beab, reinterpret_cast<void **>(&ref));
        DAT_00b207e4_00639170 = ref.p;
    }
    return DAT_00b207e4_00639170;
}
template <class T> class cGZAllocator_00639170
{
public:
    typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
    typedef T &reference; typedef const T &const_reference;
    typedef size_t size_type; typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef cGZAllocator_00639170<U> other; };
    cGZAllocator_00639170() {}
    cGZAllocator_00639170(const cGZAllocator_00639170 &) {}
    template <class U> cGZAllocator_00639170(const cGZAllocator_00639170<U> &) {}
    pointer address(reference x) const { return &x; }
    const_pointer address(const_reference x) const { return &x; }
    T *allocate(size_type n, const void * = 0) { return (T *)GetAllocator_00639170()->Allocate(n * sizeof(T)); }
    void deallocate(T *p, size_type) { GetAllocator_00639170()->Deallocate(p); }
    size_type max_size() const { return 0x0fffffff; }
    void construct(T *p, const T &v) { new (p) T(v); }
    void destroy(T *p) { p->~T(); }
};
template <class T, class U> inline bool operator==(const cGZAllocator_00639170<T> &, const cGZAllocator_00639170<U> &) { return true; }
template <class T, class U> inline bool operator!=(const cGZAllocator_00639170<T> &, const cGZAllocator_00639170<U> &) { return false; }

#pragma code_seg(".text$00639170")
void cSC4NetworkTool::CheckForReservedTiles(int32_t &stepCount, int32_t networkType, bool skipSteps)
{
    std::list<int, cGZAllocator_00639170<int> > cells;
    if (!skipSteps)
    {
        for (int i = 0; i < stepCount; ++i)
        {
            if (steps[i].type != 3)
            {
                for (unsigned int cell = steps[i].first; cell <= steps[i].last; ++cell)
                {
                    if (CheckForReservedTiles(draggedCells[cell].x, draggedCells[cell].y, networkType))
                    {
                        stepCount = i;
                        return;
                    }
                }
            }
        }
    }
    for (std::vector<tAdditionalDraw>::iterator draw = additionalDraws.begin(), last = additionalDraws.end(); draw != last; ++draw)
    {
        if (CheckForReservedTiles(draw->x, draw->z, draw->networkType))
        {
            stepCount = 0;
            return;
        }
    }
}
#pragma code_seg()
