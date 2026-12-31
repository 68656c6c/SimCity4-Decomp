// cS3DResModelFactory::SerialRead: reads an S3D model ("3DMD" record) with its HEAD, VERT, INDX, PRIM, MATS and ANIM
// chunks, and the PROP (minor version 1) and REGP (minor version 2) chunks of newer files.
#include <algorithm>
#include <map>
#include <string.h>
#include <vector>
// codegen-only: the game copies char ranges with a byte loop (0x00807D10)
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
#include "cRZString.h"

struct cGZPersistResourceKey
{
	uint32_t type;
	uint32_t group;
	uint32_t instance;
};

class cIGZPersistResource_00806FA0 : public cIGZUnknown
{
public:
	virtual void GetKey(cGZPersistResourceKey *key) = 0;
	virtual bool SetKey(const cGZPersistResourceKey &key) = 0;
	virtual uint32_t GetType() = 0;   // +0x14
};

class cIGZPersistDBRecord_00806FA0;
class cIGZVariant;

// Each pair is declared value first: cl gives the overload declared last the lower slot.
class cIGZPersistDBSerialRecord_00806FA0 : public cIGZUnknown
{
public:
	virtual cIGZPersistDBRecord_00806FA0 *AsIGZPersistDBRecord() = 0;
	virtual bool GetFieldUint8(uint8_t &value) = 0;
	virtual bool GetFieldUint8(uint8_t *values, uint32_t count) = 0;
	virtual bool GetFieldSint8(int8_t &value) = 0;
	virtual bool GetFieldSint8(int8_t *values, uint32_t count) = 0;
	virtual bool GetFieldUint16(uint16_t &value) = 0;
	virtual bool GetFieldUint16(uint16_t *values, uint32_t count) = 0;
	virtual bool GetFieldSint16(int16_t &value) = 0;
	virtual bool GetFieldSint16(int16_t *values, uint32_t count) = 0;
	virtual bool GetFieldUint32(uint32_t &value) = 0;
	virtual bool GetFieldUint32(uint32_t *values, uint32_t count) = 0;
	virtual bool GetFieldSint32(int32_t &value) = 0;
	virtual bool GetFieldSint32(int32_t *values, uint32_t count) = 0;
	virtual bool GetFieldUint64(uint64_t &value) = 0;
	virtual bool GetFieldUint64(uint64_t *values, uint32_t count) = 0;
	virtual bool GetFieldSint64(int64_t &value) = 0;
	virtual bool GetFieldSint64(int64_t *values, uint32_t count) = 0;
	virtual bool GetFieldFloat32(float &value) = 0;
	virtual bool GetFieldFloat32(float *values, uint32_t count) = 0;
	virtual bool GetFieldFloat64(double &value) = 0;
	virtual bool GetFieldFloat64(double *values, uint32_t count) = 0;
	virtual bool GetFieldString(cIGZString &value) = 0;
	virtual bool GetFieldResKey(cGZPersistResourceKey &value) = 0;
	virtual bool GetFieldVariant(cIGZVariant **value) = 0;
	virtual bool GetFieldVoid(void *data, uint32_t size) = 0;
};

void *AllocateSharedObject_00806FA0(size_t size);   // 0x00800E80
void FreeSharedObject_00806FA0(void *object, size_t size);   // 0x00800EC0

// The allocator of the shared mesh data: it takes its blocks from pools behind a lock (0x00B62698).
template <class T> class tPoolAllocator_00806FA0
{
public:
	typedef T value_type;
	typedef T *pointer;
	typedef const T *const_pointer;
	typedef T &reference;
	typedef const T &const_reference;
	typedef size_t size_type;
	typedef ptrdiff_t difference_type;
	template <class U> struct rebind { typedef tPoolAllocator_00806FA0<U> other; };

	T *allocate(size_type count);
	void deallocate(T *block, size_type count);   // 0x00614380
};

// std::vector with the resize of STLport 4.5.3, which takes the value by reference; the headers used here take it by value.
template <class T, class Allocator = std::allocator<T> > class tVector_00806FA0 : public std::vector<T, Allocator>
{
public:
	void resize(size_type newSize, const T &value)
	{
		if (newSize < size())
			erase(begin() + newSize, end());
		else
			insert(end(), newSize - size(), value);
	}
	void resize(size_type newSize) { resize(newSize, T()); }
};

struct cS3DMesh_00806FA0   // 0x30 bytes
{
	uint32_t format;
	uint16_t vertexSize;
	uint16_t vertexCount;
	tVector_00806FA0<char, tPoolAllocator_00806FA0<char> > data;   // +0x08
	float boundsMin[3];
	float boundsMax[3];
	uint16_t refCount;       // +0x2c

	cS3DMesh_00806FA0();              // 0x00802B90
	static void *operator new(size_t size) { return AllocateSharedObject_00806FA0(size); }
	static void operator delete(void *object, size_t size) { FreeSharedObject_00806FA0(object, size); }
	void ComputeBounds();    // 0x00801040
	void AddRef() { ++refCount; }
	uint32_t Release()   // 0x0050C660
	{
		if (refCount > 1)
			return --refCount;
		delete this;
		return 0;
	}
};

struct cS3DIndexList_00806FA0   // 0x10 bytes
{
	tVector_00806FA0<uint16_t, tPoolAllocator_00806FA0<uint16_t> > indices;
	uint16_t refCount;       // +0x0c

	cS3DIndexList_00806FA0() : refCount(0) {}
	static void *operator new(size_t size) { return AllocateSharedObject_00806FA0(size); }
	static void operator delete(void *object, size_t size) { FreeSharedObject_00806FA0(object, size); }
	void AddRef() { ++refCount; }
	uint32_t Release()   // 0x006160D0
	{
		if (refCount > 1)
			return --refCount;
		delete this;
		return 0;
	}
};

struct sPrimitive_00806FA0
{
	uint32_t type;
	uint32_t first;
	uint32_t count;
};

struct cS3DPrimitiveList_00806FA0   // 0x10 bytes
{
	uint16_t refCount;
	tVector_00806FA0<sPrimitive_00806FA0, tPoolAllocator_00806FA0<sPrimitive_00806FA0> > primitives;   // +0x04

	cS3DPrimitiveList_00806FA0() : refCount(0) {}
	static void *operator new(size_t size) { return AllocateSharedObject_00806FA0(size); }
	static void operator delete(void *object, size_t size) { FreeSharedObject_00806FA0(object, size); }
	void AddRef() { ++refCount; }
	uint32_t Release()   // 0x00616490
	{
		if (refCount > 1)
			return --refCount;
		delete this;
		return 0;
	}
};

class cS3DTextureBinding_00806FA0
{
public:
	uint32_t Release();      // 0x008090E0
};

struct sTextureSlot_00806FA0   // 0x14 bytes
{
	uint32_t instance;
	cS3DTextureBinding_00806FA0 *binding;
	uint32_t wrapU;
	uint32_t wrapV;
	uint32_t filter;
	~sTextureSlot_00806FA0()
	{
		if (binding)
			binding->Release();
	}
};

struct cS3DMaterial_00806FA0   // 0x34 bytes
{
	uint16_t flags;
	uint16_t refCount;
	uint32_t state[2];
	sTextureSlot_00806FA0 slots[2];   // +0x0c

	void AddRef() { ++refCount; }
	uint32_t Release()
	{
		if (refCount > 1)
			return --refCount;
		delete this;
		return 0;
	}
};

template <class T> class tSharedRef_00806FA0
{
public:
	tSharedRef_00806FA0() : object(0) {}
	tSharedRef_00806FA0(const tSharedRef_00806FA0 &other) : object(other.object)
	{
		if (object)
			object->AddRef();
	}
	~tSharedRef_00806FA0()
	{
		if (object)
			object->Release();
	}
	tSharedRef_00806FA0 &operator=(const tSharedRef_00806FA0 &other)
	{
		if (&other != this)
			*this = other.object;
		return *this;
	}
	tSharedRef_00806FA0 &operator=(T *newObject)
	{
		T *oldObject = object;
		if (newObject != oldObject)
		{
			if (newObject)
				newObject->AddRef();
			object = newObject;
			if (oldObject)
				oldObject->Release();
		}
		return *this;
	}
	void Reset()
	{
		if (object)
		{
			T *oldObject = object;
			object = 0;
			oldObject->Release();
		}
	}
	T **Receive()
	{
		Reset();
		return &object;
	}

private:
	T *object;
};

struct sFrameRef_00806FA0
{
	int16_t mesh;
	int16_t indices;
	int16_t primitives;
	int16_t material;
	sFrameRef_00806FA0() : mesh(-1), indices(-1), primitives(-1), material(-1) {}
};

struct sAnimPart_00806FA0   // 0x1c bytes
{
	uint8_t flags;
	cRZString name;        // +0x04
	sFrameRef_00806FA0 *frames;     // +0x18, new[]
	sAnimPart_00806FA0() : frames(0) {}
};

struct sPropertyGroup_00806FA0   // 0x2c bytes
{
	int16_t mesh;
	int16_t frame;
	cRZString name;        // +0x04
	cRZString value;       // +0x18
	// the sort key is the frame, and the assignment copies it first: both as in 0x008053F0
	bool operator<(const sPropertyGroup_00806FA0 &other) const
	{
		if (frame < other.frame)
			return true;
		return false;
	}
	sPropertyGroup_00806FA0 &operator=(const sPropertyGroup_00806FA0 &other)
	{
		frame = other.frame;
		mesh = other.mesh;
		name = other.name;
		value = other.value;
		return *this;
	}
};

struct sRegistrationPoint_00806FA0   // 0x1c bytes
{
	float translation[3];
	float orientation[4];
};

struct sTextureDescription_00806FA0   // 0x20 bytes
{
	uint32_t instance;
	cRZString name;        // +0x04
	uint16_t animRate;     // +0x18
	uint16_t animMode;
	uint8_t wrapU;         // +0x1c
	uint8_t wrapV;
	uint8_t magFilter;
	uint8_t minFilter;
};

struct sMaterialDescription_00806FA0   // 0x54 bytes
{
	uint32_t flags;
	uint8_t alphaFunc;
	uint8_t depthFunc;
	uint8_t sourceBlend;
	uint8_t destBlend;
	uint16_t alphaThreshold;
	uint32_t materialClass;            // +0x0c
	uint32_t textureCount;             // +0x10
	sTextureDescription_00806FA0 textures[2];   // +0x14
	sMaterialDescription_00806FA0();            // 0x00804B70
};

class cIS3DMaterialFactory_00806FA0 : public cIGZUnknown
{
public:
	virtual bool CreateMaterial(const sMaterialDescription_00806FA0 &description, cS3DMaterial_00806FA0 **material) = 0;   // +0x0c
};

struct tMaterialFactoryRef_00806FA0
{
	cIS3DMaterialFactory_00806FA0 *object;
	tMaterialFactoryRef_00806FA0() : object(0) {}
	~tMaterialFactoryRef_00806FA0();   // 0x00804220
	cIS3DMaterialFactory_00806FA0 *operator->() { return object; }
};

class cIGZFramework : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual bool GetSystemService(uint32_t clsid, uint32_t iid, void **out) = 0;   // +0x14
};
cIGZFramework *RZGetFramework();   // 0x008793EC

int GDVertexFormatStride_00806FA0(int format);   // 0x008D0370

class cIS3DResModel_00806FA0 : public cIGZUnknown {};

class cGZPersistResourceImpl_00806FA0 : public cIGZPersistResource_00806FA0
{
	uint32_t refCount;                // +0x04
	uint32_t field_0x08;
	cGZPersistResourceKey key;        // +0x0c
};

class cS3DResModel_00806FA0 : public cIS3DResModel_00806FA0, public cGZPersistResourceImpl_00806FA0
{
public:
	tVector_00806FA0<tSharedRef_00806FA0<cS3DMesh_00806FA0> > meshes;                     // +0x1c
	tVector_00806FA0<tSharedRef_00806FA0<cS3DIndexList_00806FA0> > indexLists;            // +0x28
	tVector_00806FA0<tSharedRef_00806FA0<cS3DPrimitiveList_00806FA0> > primitiveLists;    // +0x34
	tVector_00806FA0<tSharedRef_00806FA0<cS3DMaterial_00806FA0> > materials;              // +0x40
	uint16_t frameCount;                                           // +0x4c
	uint16_t frameRate;
	uint8_t animMode;                                              // +0x50
	uint8_t animFlags;
	float displacement;                                            // +0x54
	uint16_t partCount;                                            // +0x58
	uint32_t groupCount;                                           // +0x5c
	sPropertyGroup_00806FA0 *groups;                                        // +0x60, new[]
	std::map<cRZString, std::vector<sRegistrationPoint_00806FA0> > registrationPoints;   // +0x64
	std::vector<sAnimPart_00806FA0> animParts;                              // +0x70
};

class cS3DResModelFactory_00806FA0
{
public:
	bool SerialRead(cIGZPersistResource_00806FA0 *resource, cIGZPersistDBSerialRecord_00806FA0 *record);
};

// Reads from the record.
// codegen-only: the small inline functions from here to ReadChunkHeader; with the calls written out two loads or the operands of
// an address come in another order. Their names and cut are inferred.
inline bool ReadValue_00806FA0(cIGZPersistDBSerialRecord_00806FA0 *record, uint8_t &value)
{
	return record->GetFieldUint8(value);
}
inline bool ReadValue_00806FA0(cIGZPersistDBSerialRecord_00806FA0 *record, uint16_t &value)
{
	return record->GetFieldUint16(value);
}
inline bool ReadValue_00806FA0(cIGZPersistDBSerialRecord_00806FA0 *record, int16_t &value)
{
	return record->GetFieldSint16(value);
}
inline bool ReadValue_00806FA0(cIGZPersistDBSerialRecord_00806FA0 *record, uint32_t &value)
{
	return record->GetFieldUint32(value);
}
inline bool ReadValue_00806FA0(cIGZPersistDBSerialRecord_00806FA0 *record, float &value)
{
	return record->GetFieldFloat32(value);
}

// Reads the characters of a text.
inline bool ReadChars_00806FA0(cIGZPersistDBSerialRecord_00806FA0 *record, char *text, uint8_t length)
{
	return record->GetFieldUint8(reinterpret_cast<uint8_t *>(text), length);
}

// True if the four characters read as tag are the expected ones.
inline bool IsTag_00806FA0(const uint32_t &tag, const char *expected)
{
	return strncmp(reinterpret_cast<const char *>(&tag), expected, 4) == 0;
}

inline bool ReadTag_00806FA0(cIGZPersistDBSerialRecord_00806FA0 *record, uint32_t &tag, const char *expected)
{
	bool ok = ReadValue_00806FA0(record, tag);   // codegen-only: a local; known only from the bytes
	return ok && IsTag_00806FA0(tag, expected);
}

// Reads the tag and the size of a chunk.
// codegen-only: __forceinline; known only from the bytes
__forceinline bool ReadChunkHeader_00806FA0(cIGZPersistDBSerialRecord_00806FA0 *record, uint32_t &tag, uint32_t &size, const char *expected)
{
	return ReadTag_00806FA0(record, tag, expected) && ReadValue_00806FA0(record, size);
}

#pragma code_seg(".text$00806FA0")
bool cS3DResModelFactory_00806FA0::SerialRead(cIGZPersistResource_00806FA0 *resource, cIGZPersistDBSerialRecord_00806FA0 *record)
{
	if (resource->GetType() == 0x5ad0e817)
	{
		cS3DResModel_00806FA0 &model = static_cast<cS3DResModel_00806FA0 &>(*resource);
		uint32_t tag;
		uint32_t size;
		uint32_t count;
		uint32_t i;
		uint16_t major;
		uint16_t minor;

		bool ok = ReadChunkHeader_00806FA0(record, tag, size, "3DMD")
			&& ReadChunkHeader_00806FA0(record, tag, size, "HEAD")
			&& ReadValue_00806FA0(record, major) && ReadValue_00806FA0(record, minor);
		// codegen-only: this order of the two conditions; known only from the bytes
		if (!((major < 1 || (major == 1 && minor <= 5)) && ok))
			return false;

		ok = ReadChunkHeader_00806FA0(record, tag, size, "VERT") && ReadValue_00806FA0(record, count);
		if (!ok)
			return false;
		model.meshes.resize(count);
		bool oldVertexFormat = major == 1 && minor <= 3;
		for (i = 0; ok && i < count; i++)
		{
			cS3DMesh_00806FA0 *mesh = new cS3DMesh_00806FA0;
			model.meshes[i] = mesh;

			uint16_t flags;
			uint16_t vertexCount;
			ok = ok && ReadValue_00806FA0(record, flags) && ReadValue_00806FA0(record, vertexCount);
			if (oldVertexFormat)
			{
				uint16_t format;
				uint16_t vertexSize;
				ok = ok && ReadValue_00806FA0(record, format);
				mesh->format = format;
				ok = ok && ReadValue_00806FA0(record, vertexSize);
				mesh->vertexSize = vertexSize;
			}
			else
			{
				uint32_t format;
				ok = ok && ReadValue_00806FA0(record, format);
				mesh->format = format;
				mesh->vertexSize = GDVertexFormatStride_00806FA0(format);
			}
			uint32_t vertexTotal = vertexCount;   // codegen-only: a wider copy; known only from the bytes
			mesh->vertexCount = vertexTotal;
			mesh->data.resize(mesh->vertexSize * vertexTotal);
			ok = ok && record->GetFieldVoid(mesh->data.begin(), mesh->data.size());
			mesh->ComputeBounds();
		}
		ok = ok && ReadChunkHeader_00806FA0(record, tag, size, "INDX") && ReadValue_00806FA0(record, count);
		if (!ok)
			return false;
		model.indexLists.resize(count);
		for (i = 0; ok && i < count; i++)
		{
			uint16_t flags;
			uint16_t stride;
			uint16_t indexCount;
			ok = ok && ReadValue_00806FA0(record, flags) && ReadValue_00806FA0(record, stride) && ReadValue_00806FA0(record, indexCount);
			if (stride == sizeof(uint16_t))
			{
				if (indexCount == 0)
					model.indexLists[i] = 0;
				else
				{
					cS3DIndexList_00806FA0 *list = new cS3DIndexList_00806FA0;
					model.indexLists[i] = list;
					list->indices.resize(indexCount);
					ok = ok && record->GetFieldVoid(list->indices.begin(), indexCount * sizeof(uint16_t));
				}
			}
		}
		ok = ok && ReadChunkHeader_00806FA0(record, tag, size, "PRIM") && ReadValue_00806FA0(record, count);
		if (!ok)
			return false;
		model.primitiveLists.resize(count);
		for (i = 0; ok && i < count; i++)
		{
			cS3DPrimitiveList_00806FA0 *list = new cS3DPrimitiveList_00806FA0;
			model.primitiveLists[i] = list;

			uint16_t primitiveCount;
			ok = ok && ReadValue_00806FA0(record, primitiveCount);
			if (!ok)
				return false;
			list->primitives.resize(primitiveCount);
			if (primitiveCount > 0)
				ok = ok && record->GetFieldVoid(list->primitives.begin(), primitiveCount * sizeof(sPrimitive_00806FA0));
		}
		ok = ok && ReadChunkHeader_00806FA0(record, tag, size, "MATS") && ReadValue_00806FA0(record, count);
		if (!ok)
			return false;
		model.materials.resize(count);
		tMaterialFactoryRef_00806FA0 factory;
		cIGZFramework *framework = RZGetFramework();
		if (framework)
			framework->GetSystemService(0x1ac0e11b, 0xfac0e21a, reinterpret_cast<void **>(&factory.object));
		for (i = 0; ok && i < count; i++)
		{
			sMaterialDescription_00806FA0 description;
			uint8_t textureCount;
			ok = ok && ReadValue_00806FA0(record, description.flags)
				&& ReadValue_00806FA0(record, description.alphaFunc) && ReadValue_00806FA0(record, description.depthFunc)
				&& ReadValue_00806FA0(record, description.sourceBlend) && ReadValue_00806FA0(record, description.destBlend)
				&& ReadValue_00806FA0(record, description.alphaThreshold) && ReadValue_00806FA0(record, description.materialClass)
				&& ReadValue_00806FA0(record, textureCount)   // this byte is read and discarded
				&& ReadValue_00806FA0(record, textureCount);
			description.textureCount = textureCount;
			bool hasTexture = false;
			for (uint32_t j = 0; j < textureCount; j++)
			{
				sTextureDescription_00806FA0 &texture = description.textures[j];
				ok = ok && ReadValue_00806FA0(record, texture.instance);
				hasTexture = texture.instance != 0;   // only the last texture counts (as in the original)
				ok = ok && ReadValue_00806FA0(record, texture.wrapU) && ReadValue_00806FA0(record, texture.wrapV);
				if (major > 1 || (major == 1 && minor > 4))
					ok = ok && ReadValue_00806FA0(record, texture.magFilter) && ReadValue_00806FA0(record, texture.minFilter);
				else
				{
					texture.magFilter = 0;
					texture.minFilter = 0;
				}
				uint8_t nameLength;
				char name[256];
				ok = ok && ReadValue_00806FA0(record, texture.animRate) && ReadValue_00806FA0(record, texture.animMode)
					&& ReadValue_00806FA0(record, nameLength) && ReadChars_00806FA0(record, name, nameLength);
				texture.name.FromChar(name);
			}
			if (!hasTexture)
				description.textureCount = 0;
			factory->CreateMaterial(description, model.materials[i].Receive());
		}
		if (!ok)
			return false;

		uint16_t animMode;
		ok = ReadChunkHeader_00806FA0(record, tag, size, "ANIM")
			&& ReadValue_00806FA0(record, model.frameCount) && ReadValue_00806FA0(record, model.frameRate)
			&& ReadValue_00806FA0(record, animMode);
		model.animMode = static_cast<uint8_t>(animMode);
		uint32_t animFlags;
		ok = ok && ReadValue_00806FA0(record, animFlags);
		model.animFlags = static_cast<uint8_t>(animFlags);
		ok = ok && ReadValue_00806FA0(record, model.displacement) && ReadValue_00806FA0(record, model.partCount);
		if (!ok)
			return false;
		model.animParts.reserve(model.partCount);
		for (i = 0; ok && i < model.partCount; i++)
		{
			sAnimPart_00806FA0 part;
			part.frames = new sFrameRef_00806FA0[model.frameCount];

			uint8_t nameLength;
			char name[256];
			ok = ok && ReadValue_00806FA0(record, nameLength) && ReadValue_00806FA0(record, part.flags)
				&& ReadChars_00806FA0(record, name, nameLength);
			part.name.FromChar(name);
			ok = ok && record->GetFieldVoid(part.frames, model.frameCount * sizeof(sFrameRef_00806FA0));
			if (ok)   // on a failed read part.frames is not freed (as in the original)
			{
				// a part that refers to a missing list is dropped
				int meshCount = model.meshes.size();
				int indexListCount = model.indexLists.size();
				int primitiveListCount = model.primitiveLists.size();
				int materialCount = model.materials.size();
				for (int frame = 0; frame < model.frameCount; frame++)
				{
					const sFrameRef_00806FA0 &ref = part.frames[frame];
					if (ref.mesh < 0 || ref.mesh >= meshCount || ref.indices < 0 || ref.indices >= indexListCount
						|| ref.primitives < 0 || ref.primitives >= primitiveListCount
						|| ref.material < 0 || ref.material >= materialCount)
					{
						ok = false;
						break;
					}
				}
				if (ok)
					model.animParts.push_back(part);
				else
				{
					delete[] part.frames;
					ok = true;
				}
			}
		}
		if (!ok)
			return false;
		model.partCount = model.animParts.size();

		if (major > 1 || (major == 1 && minor >= 1))
		{
			ok = ReadChunkHeader_00806FA0(record, tag, size, "PROP") && ReadValue_00806FA0(record, count);
			if (ok && count)
			{
				model.groupCount = count;
				sPropertyGroup_00806FA0 *groups = new sPropertyGroup_00806FA0[count];
				model.groups = groups;
				for (i = 0; ok && i < count; i++)
				{
					int16_t mesh;
					int16_t frame;
					ok = ok && ReadValue_00806FA0(record, mesh);
					groups[i].mesh = mesh;
					ok = ok && ReadValue_00806FA0(record, frame);
					groups[i].frame = frame;
					if (!ok)
						return false;

					uint8_t length;
					char text[256];
					ok = ReadValue_00806FA0(record, length) && ReadChars_00806FA0(record, text, length);
					groups[i].name.FromChar(text);
					ok = ok && ReadValue_00806FA0(record, length) && ReadChars_00806FA0(record, text, length);
					groups[i].value.FromChar(text);
				}
				if (count)   // tested again in the binary (0x0080821C), in front of the test in std::sort
					std::sort(groups, groups + count);
			}
			else
			{
				model.groupCount = 0;
				model.groups = 0;
			}
		}

		if (major > 1 || (major == 1 && minor >= 2))
		{
			ok = ok && ReadChunkHeader_00806FA0(record, tag, size, "REGP") && ReadValue_00806FA0(record, count);
			if (!ok)
				return false;
			for (i = 0; ok && i < count; i++)
			{
				uint8_t nameLength;
				char text[256];
				ok = ok && ReadValue_00806FA0(record, nameLength) && ReadChars_00806FA0(record, text, nameLength);
				cRZString name;
				name.FromChar(text);
				name.MakeLower();

				uint16_t pointCount;
				ok = ok && ReadValue_00806FA0(record, pointCount);
				model.registrationPoints.insert(
					std::pair<const cRZString, std::vector<sRegistrationPoint_00806FA0> >(name, std::vector<sRegistrationPoint_00806FA0>()));
				std::vector<sRegistrationPoint_00806FA0> &points = model.registrationPoints.find(name)->second;
				for (uint32_t j = 0; j < pointCount; j++)
				{
					sRegistrationPoint_00806FA0 point;
					ok = ok && ReadValue_00806FA0(record, point.translation[0]) && ReadValue_00806FA0(record, point.translation[1])
						&& ReadValue_00806FA0(record, point.translation[2]) && ReadValue_00806FA0(record, point.orientation[0])
						&& ReadValue_00806FA0(record, point.orientation[1]) && ReadValue_00806FA0(record, point.orientation[2])
						&& ReadValue_00806FA0(record, point.orientation[3]);
					points.push_back(point);
				}
			}
		}
		return ok;
	}
	return false;
}
#pragma code_seg(".text$00804B70")
sMaterialDescription_00806FA0::sMaterialDescription_00806FA0()
{
}
#pragma code_seg()
// @place 00804600 ??0?$vector@UsRegistrationPoint_00806FA0@@V?$allocator@UsRegistrationPoint_00806FA0@@@_STL@@@_STL@@QAE@ABV01@@Z
// @place 008048D0 ??$__copy@PAV?$tSharedRef_00806FA0@UcS3DMaterial_00806FA0@@@@PAV1@H@_STL@@YAPAV?$tSharedRef_00806FA0@UcS3DMaterial_00806FA0@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
