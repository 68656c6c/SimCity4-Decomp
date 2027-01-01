#ifndef SC4_CSC4NETWORKOCCUPANT_H
#define SC4_CSC4NETWORKOCCUPANT_H
// cSC4NetworkOccupant (0x180 bytes): a piece of road, rail, pipe or power line that is drawn on the ground of its cell, and the base of the pieces with a
// model. SC4000/SC4Networks/source/SC4NetworkOccupant.cpp in the Mac builds.
// Order of the virtual functions: class tables 0x00AA8080 (81 slots: 74 of cISC4NetworkOccupant and 7 of its own), 0x00AA7FF8 (cSC4Occupant), 0x00AA7FDC
// (cIGZSerializable), 0x00AA7F78 and 0x00AA7F60 (cSCExemplarPropertyHolder), 0x00AA7F5C (cS3DModelInstanceBasic) and 0x00AA7F10 (cIS3DModelInstance).
// The names of the functions are those of the interface headers and the Mac builds, except where a comment says that one is ours. The names of the fields
// are ours. They are shown by the constructor 0x0061BDD0, by Write() and Read(), and by the functions named beside them.
#include <stddef.h>
#include <vector>
#include "cIGZSerializable.h"
#include "cISC4NetworkOccupant.h"
#include "cRZAutoRefCount.h"
#include "cS3DModelInstanceBasic.h"
#include "cS3DTransform.h"
#include "cS3DVector3.h"
#include "cSC4Occupant.h"

class cISC4LightingManager;
class cISCResExemplar;
class cS3DTextureBinding;
struct cSC4PackedRenderState;
class SC4DrawContext;

// cSC4EdgeConnectionStore (0x10 bytes): what a network piece connects to at its four edges, one byte for each edge, for every network type it has. The first
// type has its place in the object, the others are in a block of their own.
class cSC4EdgeConnectionStore
{
public:
	struct tEntry   // 8 bytes, the name is ours
	{
		uint8_t type;
		uint32_t edges;
	};

	cSC4EdgeConnectionStore &operator=(const cSC4EdgeConnectionStore &other);   // 0x006199D0
	void SetEdges(uint8_t type, uint32_t edges);                                // 0x00619A40, our name; 0 clears a type
	uint32_t GetEdges(uint8_t type) const;                                      // 0x00619B70, our name
	uint32_t GetRaisedEdgeTypeConfig() const;                                   // 0x00619BC0
	bool Write(cIGZOStream &stream) const;                                      // 0x00619C10
	bool Read(cIGZIStream &stream);                                             // 0x00619C90

	uint8_t entryCount;   // +0x00, entries behind the pointer
	char pad_0x01[3];
	uint8_t type;         // +0x04, the first type
	uint32_t edges;       // +0x08
	tEntry *entries;      // +0x0c
};

class cSC4NetworkOccupant : public cISC4NetworkOccupant, public cSC4Occupant, public cS3DModelInstanceBasic
{
public:
	// Bits of networkFlags; the names are ours.
	enum tNetworkFlags
	{
		kPathConnectionsValid = 0x2000,   // set by AddPathConnection(), tested by PathConnectionExists()
		kTranslucent = 0x4000,            // SetNetworkFlag() and ClearNetworkFlag() call SetTranslucency() for it
		kLightingValid = 0x8000,          // UpdateLighting(), MarkLightingUpdateNeeded()
		kImmovable = 0x400000,            // SetImmovable()
		kFlippedDiagonal = 0x1000000,     // the quad is split along the other diagonal: sFlippedTriangleIndices in Draw()
		kFirstTriangle = 0x2000000,       // Draw() draws this half of the quad
		kSecondTriangle = 0x4000000,
		kUsable = 0x10000000,             // SetUsable()
		kLit = 0x20000000,                // IsLit(), SetLit()
		kSupportPylon = 0x40000000        // IsSupportPylonPresent()
	};

	// 0x18 bytes, SetVertexBuffer(10, ...) in Draw(). The position is three floats and no cS3DVector3: AddPart() copies a triangle in one
	// piece (at 0x0061C8F4). The names of the two types are ours.
	struct tVertex
	{
		const cS3DVector3 &GetPosition() const { return *reinterpret_cast<const cS3DVector3 *>(&x); }   // our name

		float x, y, z;
		uint8_t blue, green, red, alpha;
		float u, v;
	};

	struct tTriangle   // 0x4c bytes
	{
		uint32_t texture;
		tVertex vertices[3];
	};

	cSC4NetworkOccupant();   // 0x0061BDD0

	static void *operator new(size_t size);                 // 0x00619E90
	static bool StaticInit();                               // 0x0061C690
	static bool StaticShutdown(void *);                     // 0x0061C520, registered by StaticInit()

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006192C0
	virtual uint32_t AddRef();    // 0x005E28F0
	virtual uint32_t Release();   // 0x005E2900

	// cISC4NetworkOccupant
	virtual bool Init(const float corners[3]);                                           // 0x00619050, reads four corners; the [3] is that of the interface header
	virtual bool Shutdown();                                                             // 0x00619100
	virtual bool IsManagedGlobally() const;                                              // 0x00648EF0
	virtual bool CheckForRetrofit();                                                     // 0x00619180
	virtual void SetRetrofitFlag(bool value);                                            // 0x0061A120
	virtual bool HasNetworkFlag(uint32_t flag) const;                                    // 0x00604D10
	virtual bool HasAnyNetworkFlag(uint32_t flag) const;                                 // 0x00604D30
	virtual void SetNetworkFlag(uint32_t flag);                                          // 0x00619EC0
	virtual void ClearNetworkFlag(uint32_t flag);                                        // 0x00619F70
	virtual uint32_t GetNetworkFlag();                                                   // 0x006E3000
	virtual bool GetConnectionNodeEdgeTypes(uint32_t &first, uint32_t &second);          // 0x00619110
	virtual void SetConnectionNodeEdgeTypes(uint32_t first, uint32_t second);            // 0x0061A020
	virtual uint32_t GetConnectionPathIDOverride();                                      // 0x00619150
	virtual void SetConnectionPathIDOverride(uint32_t pathID);                           // 0x0061A090
	virtual bool IsImmovable() const;                                                    // 0x00604D50
	virtual void SetImmovable(bool value);                                               // 0x00604D60
	virtual bool IsUsable() const;                                                       // 0x00604D80
	virtual void SetUsable(bool value);                                                  // 0x00604D90
	virtual bool IsPlaced();                                                             // 0x00604DB0
	virtual bool IsOfType(int32_t type) const;                                           // 0x00619520
	virtual uint32_t PieceId() const;                                                    // 0x00459960
	virtual uint8_t GetRotation() const;                                                 // 0x00604DC0
	virtual uint8_t GetFlip() const;                                                     // 0x00604DD0
	virtual uint8_t GetRotationAndFlip() const;                                          // 0x00604DE0
	virtual void SetVariation(uint8_t value);                                            // 0x0061B7F0
	virtual uint8_t GetVariation();                                                      // 0x00619880
	virtual void SetUnderTexture(uint32_t textureID);                                    // 0x0061B880
	virtual void SetQuadDraw(uint32_t textureID, uint8_t rotationAndFlip);               // 0x0061B490
	virtual void AddPart(const float vertices[3], const float texCoords[2], const uint32_t *indices, uint32_t textureID); // 0x0061C800, reads three vertices, three pairs and three indices
	virtual bool HasViewDependentModel();                                                // 0x00648EF0
	virtual void GetModelInstances(int32_t zoom, int32_t rotation, cIS3DModelInstance **models, int32_t capacity, int32_t *count); // 0x0061AF90
	virtual void GetVertexHeights(float heights[4]) const;                               // 0x0065A6C0
	virtual float GetVertexHeight(int32_t corner) const;                                 // 0x006194C0
	virtual void SetVertexHeights(const float heights[4]);                               // 0x00619650
	virtual void SetEdgeTypesFlag(int32_t type, uint32_t edges);                         // 0x0061B480
	virtual uint32_t GetEdgeTypesFlag(int32_t type);                                     // 0x0061AF80
	virtual void SetEdgeType(int32_t type, int32_t edge, uint8_t edgeType);              // 0x0061B430
	virtual uint32_t GetActiveEdges();                                                   // 0x0061AE90
	virtual uint32_t GetActiveEdgesForType(int32_t type);                                // 0x0061AEE0
	virtual uint32_t GetActiveEdgesForTypeNoGroup(int32_t type);                         // 0x0061AF10
	virtual uint32_t GetGroupedEdges();                                                  // 0x0061AF40
	virtual void SetEdgeStore(const cSC4EdgeConnectionStore &store);                     // 0x00604E00
	virtual cSC4EdgeConnectionStore *GetEdgeStore() const;                               // 0x00798030
	virtual void MarkLightingUpdateNeeded();                                             // 0x00619540
	virtual bool ConnectsToNeighbor(int32_t edge, int32_t type);                         // 0x00619320
	virtual cISC4Occupant *AsOccupant();                                                 // 0x005FD7E0
	virtual cISC4PathInfo *GetPathInfo();                                                // 0x0061B510
	virtual void ReleasePathInfo();                                                      // 0x00619680
	virtual void SetPathIDOverride(uint32_t pathID);                                     // 0x006197D0
	virtual uint32_t GetPathIDOverride();                                                // 0x006197E0
	virtual bool PathConnectionExists(uint32_t pathType, uint8_t entryEdge, uint8_t exitEdge); // 0x006196A0
	virtual void AddPathConnection(uint32_t pathType, uint8_t entryEdge, uint8_t exitEdge); // 0x00619790
	virtual bool IsIntersection() const;                                                 // 0x0061BD80
	virtual float GetAltitude(float x, float z) const;                                   // 0x006197F0
	virtual cS3DVector3 GetNormal(float x, float z) const;                               // 0x0061B6C0
	virtual void SetTranslucency(bool translucent, uint8_t alpha);                       // 0x0061B750
	virtual void GetOccupiedCell(uint32_t &x, uint32_t &z);                              // 0x0061B010
	virtual bool IsLit() const;                                                          // 0x00619890
	virtual void SetLit(bool lit);                                                       // 0x0061B910
	virtual bool CanBeLit() const;                                                       // 0x00648EF0
	virtual int64_t GetCostOfDemolition();                                               // 0x00604E10
	virtual void SetCostOfDemolition(int64_t value);                                     // 0x00604E20
	virtual void TransformNode(cS3DVector3 &vector);                                     // 0x00648F10
	virtual bool IsPartOfTheSameStructure(cISC4NetworkOccupant *other);                  // 0x006198A0
	virtual bool GetPassageCeiling(float &height);                                       // 0x00619900
	virtual void SetPassageCeiling(float height);                                        // 0x0061B9A0
	virtual uint8_t GetOneWayDirections();                                               // 0x00619940
	virtual void SetOneWayDirections(uint8_t directions);                                // 0x0061B9F0
	virtual bool GetComplexPieceOrigin(int32_t &x, int32_t &z);                          // 0x00619970
	virtual void SetComplexPieceOrigin(int32_t x, int32_t z);                            // 0x0061BA90
	virtual bool IsSupportPylonPresent() const;                                          // 0x006199C0

	// cSC4Occupant
	virtual bool Init();                                                             // 0x0061CB50
	virtual void GetPosition(cS3DVector3 *position);                                 // 0x00604E40, GetCenter()
	virtual void GetBoundingBox(cS3DVector3 *minCorner, cS3DVector3 *maxCorner);     // 0x00619360
	virtual bool SetHighlight(uint32_t highlight, bool sendMessage);                 // 0x00619870
	virtual bool Write(cIGZOStream &stream);                                         // 0x0061A190, not const: see cSC4Occupant.h
	virtual bool Read(cIGZIStream &stream);                                          // 0x0061CC00
	virtual uint32_t GetGZCLSID();                                                   // 0x00619040
	virtual bool HasProperty(uint32_t propertyID) const;                             // 0x00619500

	// cIS3DModelInstance
	virtual cIGZUnknown *GetOwner();                                                 // 0x006193A0
	virtual void GetBounds(cS3DBoundingBox &box);                                    // 0x0061B1D0
	virtual void GetWorldBounds(cS3DBoundingBox &box);                               // 0x006194E0
	virtual void GetTransform(cS3DTransform &transform);                             // 0x0061B0B0
	virtual void SetTransform(const cS3DTransform &transform);                       // 0x0061B140
	virtual bool Pick(cSC4PickContext *context);                                     // 0x0061B3A0
	virtual int32_t Draw(SC4DrawContext *context, bool highlighted);                 // 0x0061A850
	virtual void GetSortValue(uint32_t &value) const;                                // 0x0061B060

	virtual ~cSC4NetworkOccupant();   // 0x0061C170

	// slots 74 to 80 of the first table
	virtual void SetRotationAndFlip(uint8_t value);                                  // 0x00604DF0, our name
	virtual void GetCenter(cS3DVector3 *center) const;                               // 0x006193D0, our name; x and z are the middle of the corners, y is the highest
	virtual void DrawOneWayArrow(SC4DrawContext *context, bool highlighted, cSC4PackedRenderState *state, uint8_t directions);   // 0x0061AC70
	virtual cS3DTextureBinding *GetTexture(uint32_t textureID, uint32_t fallbackID); // 0x0061C950
	virtual void ChangeZoomLevel(SC4DrawContext *context);                           // 0x0061C5F0
	virtual void UpdateLighting(cISC4LightingManager *lightingManager);              // 0x0061BB60
	virtual void ComputeBoundingBox(cS3DVector3 *minCorner, cS3DVector3 *maxCorner); // 0x0061A430; the Mac name of 0x0061DB50, which replaces it

	void SetTextureCoordinates(uint8_t rotationAndFlip);   // 0x00619550

	cS3DTransform transform;                  // +0x64
	tVertex corners[4];                       // +0x9c, Init(const float *) sets the positions
	uint32_t quadTexture;                     // +0xfc, SetQuadDraw()
	uint32_t underTexture;                    // +0x100, SetUnderTexture()
	uint8_t rotationAndFlip;                  // +0x104, GetRotation() gives the lower seven bits, GetFlip() the last one
	uint8_t variation;                        // +0x105, GetVariation()
	cSC4EdgeConnectionStore edgeStore;        // +0x108, GetEdgeStore()
	std::vector<tTriangle> triangles;         // +0x118, AddPart()
	cS3DVector3 minBound;                     // +0x124, ComputeBoundingBox()
	cS3DVector3 maxBound;                     // +0x130
	uint32_t networkFlags;                    // +0x13c, GetNetworkFlag()
	cISC4PathInfo *pathInfo;                  // +0x140, GetPathInfo()
	uint8_t pathConnections[8][4];            // +0x144, one bit per exit edge for each path type and entry edge, type 0 stands for all types; AddPathConnection()
	uint32_t pathIDOverride;                  // +0x164, GetPathIDOverride()
	float pathOffsetX;                        // +0x168, GetPathInfo() moves the paths by these two when there is an override, 0x0061D660 adds them to a point
	float pathOffsetZ;                        // +0x16c
	int64_t costOfDemolition;                 // +0x170, GetCostOfDemolition()

private:
	struct CheckLayout;
};

struct cSC4NetworkOccupant::CheckLayout
{
	typedef char AtTransform[offsetof(cSC4NetworkOccupant, transform) == 0x64 ? 1 : -1];
	typedef char AtCorners[offsetof(cSC4NetworkOccupant, corners) == 0x9c ? 1 : -1];
	typedef char AtEdgeStore[offsetof(cSC4NetworkOccupant, edgeStore) == 0x108 ? 1 : -1];
	typedef char AtTriangles[offsetof(cSC4NetworkOccupant, triangles) == 0x118 ? 1 : -1];
	typedef char AtNetworkFlags[offsetof(cSC4NetworkOccupant, networkFlags) == 0x13c ? 1 : -1];
	typedef char AtCostOfDemolition[offsetof(cSC4NetworkOccupant, costOfDemolition) == 0x170 ? 1 : -1];
	typedef char Size[sizeof(cSC4NetworkOccupant) == 0x180 ? 1 : -1];
	typedef char TriangleSize[sizeof(tTriangle) == 0x4c ? 1 : -1];
	typedef char EdgeStoreSize[sizeof(cSC4EdgeConnectionStore) == 0x10 ? 1 : -1];
};

// cSC4NetworkOccupantWithPreBuiltModel (0x1d8 bytes): a piece with a model of its own, and a second one for a support.
// SC4000/SC4Networks/source/SC4NetworkOccupantWithPreBuiltModel.cpp in the Mac builds. Class tables 0x00AA7038
// (82 slots, one of its own), 0x00AA6FB0, 0x00AA6F94, 0x00AA6F30, 0x00AA6F18, 0x00AA6F14 and 0x00AA6EC8. The ground of the cell is two planes, one on each side
// of the diagonal. A plane is a slope along x, a slope along z and the height at the middle of the cell, above GetPosition().
class cSC4NetworkOccupantWithPreBuiltModel : public cSC4NetworkOccupant
{
public:
	cSC4NetworkOccupantWithPreBuiltModel();   // 0x0061E1A0

	static void *operator new(size_t size);   // 0x0061D200

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x0061D060
	virtual uint32_t AddRef();    // 0x0065A860
	virtual uint32_t Release();   // 0x0065A870

	virtual bool Shutdown();                                                             // 0x0061D0D0
	virtual bool IsManagedGlobally() const;                                              // 0x00648F00
	virtual bool HasViewDependentModel();                                                // 0x00648F00
	virtual void GetModelInstances(int32_t zoom, int32_t rotation, cIS3DModelInstance **models, int32_t capacity, int32_t *count); // 0x0061E8A0
	virtual cISC4PathInfo *GetPathInfo();                                                // 0x0061D380
	virtual float GetAltitude(float x, float z) const;                                   // 0x0061D790
	virtual cS3DVector3 GetNormal(float x, float z) const;                               // 0x0061D840
	virtual void SetTranslucency(bool translucent, uint8_t alpha);                       // 0x0061D540
	virtual void SetLit(bool lit);                                                       // 0x0061F4A0
	virtual void TransformNode(cS3DVector3 &vector);                                     // 0x0061D660
	virtual bool IsSupportPylonPresent() const;                                          // 0x0061D040

	virtual bool Init();                                                // 0x0061DB00
	virtual uint8_t SetVisibility(bool visible, bool sendMessage);      // 0x0061F430; this one and the next leave no result in the program
	virtual cISC4Occupant *SetAllFlags(uint32_t flags);                 // 0x0061F460
	virtual bool Write(cIGZOStream &stream);                            // 0x0061D8E0
	virtual bool Read(cIGZIStream &stream);                             // 0x0061D9B0
	virtual uint32_t GetGZCLSID();                                      // 0x00604E50

	virtual int32_t Draw(SC4DrawContext *context, bool highlighted);    // 0x0061E860

	virtual ~cSC4NetworkOccupantWithPreBuiltModel();   // 0x00604CA0

	virtual void UpdateLighting(cISC4LightingManager *lightingManager);              // 0x0061F480
	virtual void ComputeBoundingBox(cS3DVector3 *minCorner, cS3DVector3 *maxCorner); // 0x0061DB50

	virtual void OnModelCreated(cIS3DModelInstance *model);   // slot 81, 0x00648F10, our name: GetModelInstances() calls it with a new main model, not with the one of the support

	void AddModel(cISCResExemplar *exemplar, const float *offset, uint8_t rotationAndFlip);   // 0x0061D120
	void AddSupportModel(uint32_t modelID, float angle, cS3DVector3 offset);                  // 0x0061D340
	void RecomputeShearTransform();                                                           // 0x0061D230
	void UpdateShadow(bool force);                                                            // 0x0061E340

	float modelOffset[3];                // +0x178, AddModel(); no cS3DVector3: the constructor does not fill it
	cS3DVector3 firstPlane;              // +0x184, RecomputeShearTransform()
	cS3DVector3 secondPlane;             // +0x190
	uint32_t supportModelID;             // +0x19c, AddSupportModel()
	float supportAngle;                  // +0x1a0
	cS3DVector3 supportOffset;           // +0x1a4
	uint32_t shadowTexture;              // +0x1b0, UpdateShadow() takes it instead of PieceId() when it is not 0
	uint8_t shadowRotationAndFlip;       // +0x1b4
	int32_t shadowID;                    // +0x1b8, UpdateShadow(): the shadow on the ground, -1 for none, -2 when there is nothing to draw
	int32_t waterShadowID;               // +0x1bc, the same for the shadow on water
	int8_t lastZoom;                     // +0x1c0, GetModelInstances()
	int8_t lastShadowDetail;             // +0x1c1, Draw()
	cRZAutoRefCount<cIS3DModelInstance> model;          // +0x1c4, GetModelInstances()
	cRZAutoRefCount<cIS3DModelInstance> supportModel;   // +0x1c8

private:
	struct CheckLayout;
};

struct cSC4NetworkOccupantWithPreBuiltModel::CheckLayout
{
	typedef char AtModelOffset[offsetof(cSC4NetworkOccupantWithPreBuiltModel, modelOffset) == 0x178 ? 1 : -1];
	typedef char AtShadowTexture[offsetof(cSC4NetworkOccupantWithPreBuiltModel, shadowTexture) == 0x1b0 ? 1 : -1];
	typedef char AtModel[offsetof(cSC4NetworkOccupantWithPreBuiltModel, model) == 0x1c4 ? 1 : -1];
	typedef char Size[sizeof(cSC4NetworkOccupantWithPreBuiltModel) == 0x1d8 ? 1 : -1];
};

// cSC4NetworkTunnelOccupant (0x1e0 bytes): the entrance of a tunnel. Class tables 0x00AA9308, 0x00AA9280, 0x00AA9264, 0x00AA9200, 0x00AA91E8, 0x00AA91E4 and
// 0x00AA9198. SC4000/SC4Networks/source/SC4NetworkTunnelOccupant.cpp in the Mac builds.
class cSC4NetworkTunnelOccupant : public cSC4NetworkOccupantWithPreBuiltModel
{
public:
	cSC4NetworkTunnelOccupant();   // 0x006476F0

	static void *operator new(size_t size);   // 0x00647230

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x00647170
	virtual uint32_t AddRef();    // 0x006471A0
	virtual uint32_t Release();   // 0x006471B0

	virtual bool Shutdown();                    // 0x006474F0
	virtual bool Init();                        // 0x006471C0
	virtual bool Write(cIGZOStream &stream);    // 0x00647580
	virtual bool Read(cIGZIStream &stream);     // 0x00647610
	virtual uint32_t GetGZCLSID();              // 0x006472D0

	virtual ~cSC4NetworkTunnelOccupant();   // 0x00647260

	void SetOtherEndOccupant(cISC4NetworkOccupant *occupant);   // 0x00647530
	cISC4NetworkOccupant *GetOtherEndOccupant();                // 0x00647570

	cRZAutoRefCount<cISC4NetworkOccupant> otherEnd;   // +0x1d0

private:
	struct CheckLayout;
};

struct cSC4NetworkTunnelOccupant::CheckLayout
{
	typedef char AtOtherEnd[offsetof(cSC4NetworkTunnelOccupant, otherEnd) == 0x1d0 ? 1 : -1];
	typedef char Size[sizeof(cSC4NetworkTunnelOccupant) == 0x1e0 ? 1 : -1];
};

#endif
