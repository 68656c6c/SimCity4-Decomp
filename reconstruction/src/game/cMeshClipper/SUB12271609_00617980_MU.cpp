#include <algorithm>
#include <vector>

struct cAllocatorLock_00617980                                   // global lock of the small block pool
{
	virtual void vfn_0x00_00617980();
	virtual void Lock();
	virtual void Unlock();
};
struct cSmallBlockPool_00617980
{
	void *Alloc(unsigned int size);                     // 0x5B9FC0
};
extern char DAT_00b62698_00617980[];                             // the cAllocatorLock_00617980
extern cSmallBlockPool_00617980 DAT_00b626a0_00617980;

template <class T> struct cPoolAllocator_00617980
{
	typedef T value_type; typedef T *pointer; typedef const T *const_pointer;
	typedef T &reference; typedef const T &const_reference;
	typedef size_t size_type; typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef cPoolAllocator_00617980<U> other; };
	cPoolAllocator_00617980() {}
	template <class U> cPoolAllocator_00617980(const cPoolAllocator_00617980<U> &) {}
	T *allocate(size_type count, const void * = 0)
	{
		reinterpret_cast<cAllocatorLock_00617980 *>(DAT_00b62698_00617980)->Lock();
		T *block = static_cast<T *>(DAT_00b626a0_00617980.Alloc(count * sizeof(T)));
		reinterpret_cast<cAllocatorLock_00617980 *>(DAT_00b62698_00617980)->Unlock();
		return block;
	}
	void deallocate(T *block, size_type count);         // 0x614380
	void construct(T *p, const T &value) { new (p) T(value); }
	void destroy(T *p) { p->~T(); }
};

struct cColorVertex_00617980                                    // 0x18 bytes
{
	float x, y, z;
	unsigned char color[4];
	float u, v;
};
// The bodies of Interpolate_00617980, ClipEdge_00617980 and GetOutcode_00617980 are visible to ClipPolygonXZ in the original. With all three the
// registers are the game's; without any one of them this and the current vertex change places. All three compile
// here to the bytes of the game at the address given.
// 0x614200
inline cColorVertex_00617980 Interpolate_00617980(const cColorVertex_00617980 &from, const cColorVertex_00617980 &to, float t)
{
	cColorVertex_00617980 result;
	result.x = (to.x - from.x) * t + from.x;
	result.y = (to.y - from.y) * t + from.y;
	result.z = (to.z - from.z) * t + from.z;
	result.color[3] = (unsigned char)((to.color[3] - from.color[3]) * t + from.color[3]);
	result.color[2] = (unsigned char)((to.color[2] - from.color[2]) * t + from.color[2]);
	result.color[1] = (unsigned char)((to.color[1] - from.color[1]) * t + from.color[1]);
	result.color[0] = (unsigned char)((to.color[0] - from.color[0]) * t + from.color[0]);
	result.u = (to.u - from.u) * t + from.u;
	result.v = (to.v - from.v) * t + from.v;
	return result;
}

struct cClippedPoint_00617980                                    // a corner of the polygon after the first pass
{
	const cColorVertex_00617980 *vertex;
	unsigned int outcode;                               // sides of the box that the vertex is outside of
	int index;                                          // of a vertex of the mesh, or -1 for a new one
};

// Clips the polygons of a mesh against a box and collects the triangles that are left.
class cColorMeshClipper_00617980
{
public:
	void ClipPolygonXZ(const unsigned short *indices, const unsigned int *outcodes, int count);
private:
	unsigned short AddMeshVertex_00617980(unsigned short index);                       // 0x616EC0
	// 0x6145D0
	cColorVertex_00617980 ClipEdge_00617980(unsigned char planes, const cColorVertex_00617980 &outside, const cColorVertex_00617980 &inside)
	{
		float t = 0.0f;
		if (planes & 1)
		{
			float side = (mMinX - outside.x) / (inside.x - outside.x);
			if (side >= t)
				t = side;
		}
		if (planes & 0x10)
		{
			float side = (mMinY - outside.y) / (inside.y - outside.y);
			if (side >= t)
				t = side;
		}
		if (planes & 2)
		{
			float side = (mMinZ - outside.z) / (inside.z - outside.z);
			if (side >= t)
				t = side;
		}
		if (planes & 4)
		{
			float side = (mMaxX - outside.x) / (inside.x - outside.x);
			if (side >= t)
				t = side;
		}
		if (planes & 0x20)
		{
			float side = (mMaxY - outside.y) / (inside.y - outside.y);
			if (side >= t)
				t = side;
		}
		if (planes & 8)
		{
			float side = (mMaxZ - outside.z) / (inside.z - outside.z);
			if (side >= t)
				t = side;
		}
		return Interpolate_00617980(outside, inside, t);
	}
	// 0x614100
	int GetOutcode_00617980(float x, float y, float z) const
	{
		int outcode = 0;
		if (x < mMinX) outcode = 1;
		if (y < mMinY) outcode += 0x10;
		if (z < mMinZ) outcode += 2;
		if (x > mMaxX) outcode += 4;
		if (y > mMaxY) outcode += 0x20;
		if (z > mMaxZ) outcode += 8;
		return outcode;
	}
	int GetOutcode_00617980(const cColorVertex_00617980 &vertex) const { return GetOutcode_00617980(vertex.x, vertex.y, vertex.z); }
	const cColorVertex_00617980 &GetMeshVertex_00617980(unsigned short index) const { return *reinterpret_cast<const cColorVertex_00617980 *>(mMeshVertices + index * mVertexStride); }

	float mMinX, mMinY, mMinZ;                          // +0x00
	float mMaxX, mMaxY, mMaxZ;                          // +0x0C
	const char *mMeshVertices;                          // +0x18
	int mVertexStride;                                  // +0x1C
	std::vector<cColorVertex_00617980, cPoolAllocator_00617980<cColorVertex_00617980> > mVertices;                 // +0x20
	std::vector<unsigned short, cPoolAllocator_00617980<unsigned short> > mIndices;    // +0x2C
};
#pragma code_seg(".text$00617980")
void cColorMeshClipper_00617980::ClipPolygonXZ(const unsigned short *indices, const unsigned int *outcodes, int count)
{
	unsigned short polygon[16];
	cClippedPoint_00617980 points[16];
	cColorVertex_00617980 newVertices[16];
	unsigned short *end = polygon;
	cClippedPoint_00617980 *point = points;
	int newVertexCount = 0;             // the address of the next one is only set up after the loop's entry test
	for (int i = 0; i < count; ++i)
	{
		// both indices are read before either vertex address is worked out
		unsigned short nextIndex = indices[i == count - 1 ? 0 : i + 1];
		unsigned short index = indices[i];
		const cColorVertex_00617980 &next = GetMeshVertex_00617980(nextIndex);
		const cColorVertex_00617980 &current = GetMeshVertex_00617980(index);
		unsigned int nextPlanes = outcodes[i == count - 1 ? 0 : i + 1] & 5;
		unsigned int planes = outcodes[i] & 5;
		if (planes == 0)
		{
			point->vertex = &current;
			point->outcode = outcodes[i];
			point->index = index;
			++point;
			if (nextPlanes != 0)
			{
				newVertices[newVertexCount] = ClipEdge_00617980(nextPlanes, next, current);
				point->vertex = &newVertices[newVertexCount++];
				point->outcode = GetOutcode_00617980(*point->vertex);
				point->index = -1;
				++point;
			}
		}
		else if (nextPlanes == 0)
		{
			newVertices[newVertexCount] = ClipEdge_00617980(planes, current, next);
			point->vertex = &newVertices[newVertexCount++];
			point->outcode = GetOutcode_00617980(*point->vertex);
			point->index = -1;
			++point;
		}
		else if ((nextPlanes & planes) == 0)
		{
			float t0 = (mMinX - current.x) / (next.x - current.x);
			float t1 = (mMaxX - current.x) / (next.x - current.x);
			if (t0 > t1)
				std::swap(t0, t1);
			newVertices[newVertexCount] = Interpolate_00617980(current, next, t0);
			point->vertex = &newVertices[newVertexCount++];
			point->outcode = GetOutcode_00617980(*point->vertex);
			point->index = -1;
			++point;
			newVertices[newVertexCount] = Interpolate_00617980(current, next, t1);
			point->vertex = &newVertices[newVertexCount++];
			point->outcode = GetOutcode_00617980(*point->vertex);
			point->index = -1;
			++point;
		}
	}
	count = point - points;
	for (int i = 0; i < count; ++i)
	{
		const cClippedPoint_00617980 &nextPoint = points[i == count - 1 ? 0 : i + 1];
		const cColorVertex_00617980 &current = *points[i].vertex;
		const cColorVertex_00617980 &next = *nextPoint.vertex;
		unsigned int nextPlanes = nextPoint.outcode & 0xa;
		unsigned int planes = points[i].outcode & 0xa;
		if (planes == 0)
		{
			if (points[i].index >= 0)
				*end++ = AddMeshVertex_00617980(points[i].index);
			else
			{
				*end++ = mVertices.size();
				mVertices.push_back(current);
			}
			if (nextPlanes != 0)
			{
				*end++ = mVertices.size();
				mVertices.push_back(ClipEdge_00617980(nextPlanes, next, current));
			}
		}
		else if (nextPlanes == 0)
		{
			*end++ = mVertices.size();
			mVertices.push_back(ClipEdge_00617980(planes, current, next));
		}
		else if ((nextPlanes & planes) == 0)
		{
			float t0 = (mMinZ - current.z) / (next.z - current.z);
			float t1 = (mMaxZ - current.z) / (next.z - current.z);
			if (t0 > t1)
				std::swap(t0, t1);
			*end++ = mVertices.size();
			mVertices.push_back(Interpolate_00617980(current, next, t0));
			*end++ = mVertices.size();
			mVertices.push_back(Interpolate_00617980(current, next, t1));
		}
	}
	for (const unsigned short *index = polygon + 2; index < end; ++index)
	{
		mIndices.push_back(polygon[0]);
		mIndices.push_back(index[-1]);
		mIndices.push_back(index[0]);
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
