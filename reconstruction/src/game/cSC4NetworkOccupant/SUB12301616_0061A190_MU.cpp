// flags: o2
// cSC4NetworkOccupant::Write (persistence interface at +8 of the object), the counterpart of Read 0x0061CC00. The members and
// their offsets are those of Read; member and helper names are inferred from their use here.
#include <vector>
#include "cIGZOStream.h"

struct cS3DTransform_0061A190 { char pad_0x00[0x38]; };
struct cNetworkVertex_0061A190
{
	float x, y, z;	// 0x00
	uint8_t color[4];	// 0x0c, the last one is the alpha value
	float u, v;	// 0x10
};
// The four corners of the network piece. The index is an unsigned long and the counters are unsigned int, so cl makes a
// converted copy for each call; with the same type on both sides the loops come out differently.
struct cNetworkQuad_0061A190
{
	cNetworkVertex_0061A190 corners[4];
	const cNetworkVertex_0061A190 &operator[](const unsigned long &corner) const { return corners[corner]; }
};
// The three corners of an add-on, indexed the same way.
struct cNetworkTriangle_0061A190
{
	cNetworkVertex_0061A190 corners[3];
	const cNetworkVertex_0061A190 &operator[](const unsigned long &corner) const { return corners[corner]; }
};
struct cNetworkAddOn_0061A190
{
	uint32_t id;	// 0x00
	cNetworkTriangle_0061A190 vertices;	// 0x04
};
struct cSC4EdgeConnectionStore_0061A190 { int field_0x00[4]; bool Write(cIGZOStream &stream); };	// 0x00619C10

cIGZOStream &operator<<(cIGZOStream &stream, const cS3DTransform_0061A190 &transform);	// 0x005DA8C0
bool WriteObject_0061A190(cIGZOStream &stream, void *object);	// 0x005D9940

class cISC4NetworkOccupant_0061A190 { public: virtual void vfn_0x00(); };
class cISC4Occupant_0061A190 { public: virtual void vfn_0x00_occupant(); };
class cIGZSerializable_0061A190
{
public:
	virtual bool QueryInterface(uint32_t riid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Write(cIGZOStream &stream);
	virtual bool Read(void *stream);
};
class cSC4Occupant_0061A190 : public cISC4Occupant_0061A190, public cIGZSerializable_0061A190
{
public:
	virtual bool Write(cIGZOStream &stream);
private:
	char pad_0x08[0x2c];
};
class cS3DModelInstance_0061A190 { public: virtual void instance_0x00(); };
class cS3DModelInstanceBasic_0061A190 : public virtual cS3DModelInstance_0061A190
{
public:
	virtual void vfn_0x00_basic();
private:
	char pad_0x08[0x24];
};

class cSC4NetworkOccupant_0061A190 : public cISC4NetworkOccupant_0061A190, public cSC4Occupant_0061A190, public cS3DModelInstanceBasic_0061A190
{
public:
	virtual bool Write(cIGZOStream &stream);
private:
	cS3DTransform_0061A190 mTransform;	// 0x64
	cNetworkQuad_0061A190 mVertices;	// 0x9c
	uint32_t mField_0xfc;
	uint32_t mField_0x100;
	uint8_t mField_0x104;
	uint8_t mField_0x105;
	cSC4EdgeConnectionStore_0061A190 mEdgeConnections;	// 0x108
	std::vector<cNetworkAddOn_0061A190> mAddOns;	// 0x118
	float mField_0x124[3];
	float mField_0x130[3];
	uint32_t mNetworkFlags;	// 0x13c
	void *mField_0x140;
	char pad_0x144[0x20];
	uint32_t mIsIntersection;	// 0x164
	char pad_0x168[8];
	__int64 mField_0x170;
};

#pragma code_seg(".text$0061A190")
bool cSC4NetworkOccupant_0061A190::Write(cIGZOStream &stream)
{
	stream.SetUint16(8);	// the version
	if (cSC4Occupant_0061A190::Write(stream))
	{
		stream << mTransform;
		for (uint32_t corner = 0; corner < 4; ++corner)
		{
			stream.SetFloat32(mVertices[corner].x);
			stream.SetFloat32(mVertices[corner].y);
			stream.SetFloat32(mVertices[corner].z);
			stream.SetFloat32(mVertices[corner].u);
			stream.SetFloat32(mVertices[corner].v);
			stream.SetUint8(mVertices[corner].color[2]);
			stream.SetUint8(mVertices[corner].color[1]);
			stream.SetUint8(mVertices[corner].color[0]);
			stream.SetUint8(mVertices[corner].color[3]);
		}
		stream.SetUint32(mField_0xfc);
		stream.SetUint8(mField_0x105);
		stream.SetUint32(mField_0x100);
		stream.SetUint8(mField_0x104);
		mEdgeConnections.Write(stream);

		uint32_t addOnCount = mAddOns.size();
		stream.SetUint32(addOnCount);
		for (uint32_t i = 0; i < addOnCount; ++i)
		{
			stream.SetUint32(mAddOns[i].id);
			for (uint32_t j = 0; j < 3; ++j)
			{
				stream.SetFloat32(mAddOns[i].vertices[j].x);
				stream.SetFloat32(mAddOns[i].vertices[j].y);
				stream.SetFloat32(mAddOns[i].vertices[j].z);
				stream.SetFloat32(mAddOns[i].vertices[j].u);
				stream.SetFloat32(mAddOns[i].vertices[j].v);
				stream.SetUint8(mAddOns[i].vertices[j].color[2]);
				stream.SetUint8(mAddOns[i].vertices[j].color[1]);
				stream.SetUint8(mAddOns[i].vertices[j].color[0]);
				stream.SetUint8(mAddOns[i].vertices[j].color[3]);
			}
		}
		for (int axis = 0; axis < 3; ++axis)
		{
			stream.SetFloat32(mField_0x124[axis]);
			stream.SetFloat32(mField_0x130[axis]);
		}

		stream.SetUint32(mNetworkFlags);
		stream.SetUint32(mIsIntersection);
		WriteObject_0061A190(stream, mField_0x140);
		stream.SetSint64(mField_0x170);
	}
	return !stream.GetError();
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
