#ifndef SC4_CSTETERRAIN_H
#define SC4_CSTETERRAIN_H

// cSTETerrain: the terrain of the city (0x1e0 bytes). Class name, bases and functions are names of the Mac build unless marked; virtual functions: class
// table 0x00AB3D18 (98 slots), then 0x00AB3D08 (cIGZMessageTarget2) and 0x00AB3CF0 (cIGZSerializable). Names of the fields are ours. They are
// shown by Init() (0x0074FEA0), Shutdown() (0x007435C0), DoPostCityInit() (0x00749540), the destructor (0x0074C740) and the functions named beside them.
#include <hash_set>
#include <list>
#include <map>
#include <vector>
#include <stddef.h>
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISTETerrain.h"
#include "cS3DVector3.h"
#include "cSTETerrainVertex.h"
#include "SC4Rect.h"

class cISC4City;
class cISC4RegionalCity;
class cISC4WeatherSimulator;
class cSTESurfaceWater;
class cSTETerrainView3D;
class cS3DTextureBufferInfo;

struct cISTETerrain::tBrushParameters                   // at least 0x38 bytes, 0x0074D730, 0x0074F0E0
{
	float previousX, previousZ;
	float x, z;
	int32_t level;                                      // +0x10, below zero: the level of the terrain itself
	bool redisplay;                                     // +0x14
	float strength;                                     // +0x18
	float radius;                                       // +0x1c
	uint32_t redisplayFlags;                            // +0x20
	SC4Rect<int32_t> touchedArea;                       // +0x24
	float field_0x34;
};

class cSTETerrain : public cISTETerrain, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x00741E90
	virtual uint32_t AddRef();
	virtual uint32_t Release();   // 0x00741F70

	// cISTETerrainMap
	virtual bool Init();   // 0x0074FEA0
	virtual bool Shutdown();   // 0x007435C0
	virtual bool IsInitialized();
	virtual float CellWidth();   // 0x0074C5C0
	virtual uint32_t CellCountX();
	virtual uint32_t CellCountZ();
	virtual int32_t GetVertIndex(int32_t x, int32_t z) const;   // 0x0074C5D0
	virtual void GetVertex(int32_t index, int32_t &x, int32_t &z) const;   // 0x0074C5E0
	virtual bool LocationIsInBounds(float x, float z) const;   // 0x0074C610
	virtual float GetAltitude(float x, float z);   // 0x00741260
	virtual float GetAltitude(int32_t index);   // 0x007413C0
	virtual float GetAltitudeAtVertex(int32_t x, int32_t z);   // 0x007413E0
	virtual void GetAltitudes(const SC4Rect<int32_t> &unknown1, float *unknown2, int32_t unknown3, int32_t unknown4);   // 0x00742A00
	virtual void GetWaterDepths(const SC4Rect<int32_t> &unknown1, float *unknown2, int32_t unknown3, int32_t unknown4);   // 0x007443C0
	virtual void GetCellCornerAltitudes(uint32_t x, uint32_t z, float *altitudes);   // 0x007415F0
	virtual float GetMaxSurfaceLevel(uint32_t x, uint32_t z);   // 0x00744620
	virtual float GetAltitudeAtNearestGrid(float x, float z);   // 0x00741420
	virtual float GetAltitudeCheckSum(const SC4Rect<int32_t> &unknown1) const;   // 0x007414A0
	virtual float MinHeight();   // 0x0074C670
	virtual float MaxHeight();   // 0x0074C680
	virtual float MinAllowedHeight();   // 0x0074C690
	virtual float MaxAllowedHeight();   // 0x0074C6A0
	virtual int32_t GetTerrainGridIndex(float x, float z);   // 0x0074C6B0
	virtual void GetFaceNormal(float x, float z, cS3DVector3 &normal);   // 0x00742B10
	virtual void GetLerpedNormal(float x, float z, cS3DVector3 &normal);   // 0x00742CF0
	virtual void GetVertexNormal(uint32_t x, uint32_t z, cS3DVector3 &normal);   // 0x007417D0
	virtual float GetSeaLevel() const;   // 0x00741760
	virtual float GetWaterLevel(int32_t index);   // 0x00744980
	virtual float GetWaterLevel(float x, float z);   // 0x007449B0
	virtual float GetLerpedWaterLevel(float x, float z);   // 0x007444E0
	virtual float GetWaterDepthAtVertex(int32_t x, int32_t z);   // 0x00744AB0
	virtual bool CellHasWater(uint32_t x, uint32_t z) const;   // 0x00743FA0
	virtual bool CellHasLand(uint32_t x, uint32_t z) const;   // 0x00744030
	virtual bool IsLandVertex(uint32_t x, uint32_t z) const;   // 0x00747680
	virtual bool IsWaterVertex(uint32_t x, uint32_t z) const;   // 0x007476D0
	virtual bool IsSeaVertex(uint32_t x, uint32_t z) const;   // 0x00741B30
	virtual bool AreSeaVertices(const SC4Rect<int32_t> &area) const;   // 0x00740750

	// cISTETerrain
	virtual void DoPostCityInit();   // 0x00749540
	virtual bool SetTerrainType(int32_t type);   // 0x00749A00
	virtual int32_t TerrainType();
	virtual void CreateFlatAreas(bool redisplay);   // 0x0074A220
	virtual bool CreateShoreCliffs(bool redisplay);   // 0x0074C0F0
	virtual bool SetSeaLevel(float level);   // 0x00743550
	virtual bool ChangeSeaLevel(bool raise);   // 0x00740850
	virtual float GetDefaultTerrainRaiseLowerAmount() const;   // 0x0074C660
	virtual void ChangeTerrainLevel(bool raise, float amount);   // 0x00746440
	virtual void SetAltitude(int32_t index, float altitude);   // 0x00744E60
	virtual void SetAltitudeAtVertex(int32_t x, int32_t z, float altitude);   // 0x00744F90
	virtual void SetAltitude(const SC4Rect<int32_t> &area, float altitude, bool unknown3, uint32_t unknown4);   // 0x00744F10
	virtual void LockAltitude(const SC4Rect<int32_t> &area, bool lock);   // 0x00741F90
	virtual uint32_t NumberOfWaterVertices() const;   // 0x0074C6E0
	virtual uint32_t NumberOfWaterVertices(const SC4Rect<int32_t> &area);   // 0x00744B40
	virtual float GetSedimentValue(float x, float z);   // 0x007448C0
	virtual void StartFlood();   // 0x00747720
	virtual bool ApplyBrush(uint32_t brush, tBrushParameters &parameters);   // 0x0074F0E0
	virtual bool GetBrushExemplarID(int32_t type, uint32_t &exemplarID);   // 0x007415D0
	virtual void BeginBrushScrub(uint32_t unknown1, uint32_t unknown2);   // 0x00747A30
	virtual void EndBrushScrub(uint32_t unknown1, uint32_t unknown2);   // 0x00747BB0
	virtual float BrushRadius(uint32_t brush) const;   // 0x00747AE0
	virtual int64_t GetCostPerBrushApplication(uint32_t brush);   // 0x00747C90
	virtual bool GetUIElementsForBrush(uint32_t brush, tUIElementsForBrush &elements) const;   // 0x00747D60
	virtual void UpdateWaveProducers();   // 0x0074BAD0
	virtual bool IsGoodWaveProducerLocation(float x, float z, float orientation) const;   // 0x00747510
	virtual cISTETerrainView *GetView();   // 0x00741810
	virtual void DoLighting(const SC4Rect<int32_t> &area);   // 0x00742930
	virtual void RedisplayTerrain(bool isShapeChanged, bool isAppearanceChanged, const SC4Point<int32_t> &corner, const SC4Point<int32_t> &otherCorner, uint32_t flags);   // 0x00743460
	virtual void RedisplayTerrain(bool isShapeChanged, bool isAppearanceChanged, const SC4Rect<int32_t> &area, uint32_t flags);   // 0x00749850
	virtual bool IsTriangulationFlipped(uint32_t x, uint32_t z);   // 0x00741C20
	virtual void HideTerrainCell(uint32_t x, uint32_t z, bool hide);   // 0x007418F0
	virtual void HideEvenTriangle(uint32_t x, uint32_t z, bool hide);   // 0x00741830
	virtual void HideOddTriangle(uint32_t x, uint32_t z, bool hide);   // 0x00741890
	virtual bool IsEvenTriangleHidden(uint32_t x, uint32_t z) const;   // 0x00741AB0
	virtual bool IsOddTriangleHidden(uint32_t x, uint32_t z) const;   // 0x00741AF0
	virtual bool IsWholeCellHidden(uint32_t x, uint32_t z) const;   // 0x00741C60
	virtual bool IsPointHidden(float x, float z) const;   // 0x00741CB0
	virtual void StartAccumulatingTextureUpdates();   // 0x007420B0
	virtual void StopAccumulatingTextureUpdates();   // 0x00749A70
	virtual bool IsAccumulatingTextureUpdates();   // 0x0074C6F0
	virtual bool SetTerrainCellFlags(uint32_t cX, uint32_t cZ, uint32_t flags);   // 0x00742000
	virtual uint32_t GetTerrainCellFlags(uint32_t cX, uint32_t cZ);   // 0x00741770
	virtual bool GetWaterSurfaceDisplayState();   // 0x00741740
	virtual void SetWaterSurfaceDisplayState(bool visible);   // 0x007434E0
	virtual bool GetPlumbingInfoDisplayState();   // 0x00741750
	virtual void SetPlumbingInfoDisplayState(bool visible);   // 0x00741FF0
	virtual void BeginLongTerrainOperation();   // 0x00743B40
	virtual void EndLongTerrainOperation();   // 0x007443A0
	virtual void ReconcileEdgesWithNeighboringCities(bool unknown1, bool unknown2, bool unknown3);   // 0x0074ED40
	virtual bool SaveObliterated(cIGZPersistDBSegment *segment);   // 0x00742150

	virtual ~cSTETerrain();   // 0x0074C740
	virtual float GetWaterDepthAtVertex(int32_t index) const;   // 0x00744A80
	virtual void FlipInternalTriangulation(uint32_t x, uint32_t z, bool flip);   // 0x00741180
	virtual void FlipExternalTriangulation(uint32_t x, uint32_t z, bool flip);   // 0x007411F0
	virtual bool LoadObliterated(cIGZPersistDBSegment *segment);   // 0x00742170
	virtual bool Load(cIGZPersistDBSegment *segment);   // 0x00747800
	virtual bool Save(cIGZPersistDBSegment *segment) const;   // 0x007477C0

	// cIGZMessageTarget2
	virtual bool DoMessage(cIGZMessage2 *message);   // 0x0074A470

	// cIGZSerializable
	virtual bool Write(cIGZOStream &stream);   // 0x00745300
	virtual bool Read(cIGZIStream &stream);   // 0x00745380
	virtual uint32_t GetGZCLSID();   // 0x007405D0

	struct tBrushComponent                              // 0x4c bytes, read at 0x0074F4A0: 0x0074FC70, 0x0074D730, 0x00749130, 0x00749310, 0x0073DFF0
	{
		uint32_t imageID;
		uint32_t type;
		void *image;                                    // +0x08
		bool followsStroke;                             // +0x0c
		std::vector<float> radii;                       // +0x10, one per level
		std::vector<float> strengths;                   // +0x1c, one per level
		uint8_t emptyValue;                             // +0x28, the value of the image where the brush has no effect
		uint32_t maxPerCell;                            // +0x2c
		uint32_t modelID;                               // +0x30
		float maxTurn;                                  // +0x34
		uint32_t effectGroupID, effectInstanceID;       // +0x38
		std::vector<float> field_0x40;
	};
	struct tBrushDescription                            // 0x70 bytes: 0x0074FC70, 0x00747DE0, 0x0074D730
	{
		uint32_t id;
		bool rotates;
		float angleStep;                                // +0x08
		std::vector<float> field_0x0c;
		std::vector<tBrushComponent> components;        // +0x18
		uint32_t field_0x24[5];
		uint32_t effectIDs[4][2];                       // +0x38, group and instance, 0x00747DE0
		uint32_t field_0x58, field_0x5c;
		int32_t field_0x60, field_0x64;
		float angle;                                    // +0x68
		float strokeAngle;                              // +0x6c
	};
	struct tBrushContext                                // what a brush function gets for each vertex; offsets: 0x007479B0, 0x00745DE0, 0x0074D730
	{
		float x, z;
		float previousX, previousZ;
		int32_t level;                                  // +0x10
		uint8_t value;                                  // +0x14, of the brush image at this vertex, 0x00743A10
		float strength;                                 // +0x18
		float field_0x1c;
		tBrushComponent *component;                     // +0x20
		tBrushParameters *parameters;
		tBrushDescription *brush;
	};
	struct tAshZone                                     // 0x00748950
	{
		SC4Rect<int32_t> area;
		uint32_t age;                                   // +0x10
		uint32_t timer;                                 // +0x14
	};
	typedef bool (cSTETerrain::*tVertexTest)(int32_t index) const;
	typedef bool (cSTETerrain::*tBrushFunction)(int32_t index, const tBrushContext &context);

	// The functions that a source here uses or defines. Names and arguments of the Mac build; those marked "our name" are not known from it.
	bool VertexIsInBounds(int32_t x, int32_t z) const;   // 0x007404E0, our name
	bool IsSeaVertex(int32_t index) const;   // 0x00740500
	bool IsMarkedVertex(int32_t index) const;   // 0x00740530, our name
	bool IsVertexWithMark3(int32_t index) const;   // 0x00740550, name not certain
	bool IsUnmarkedLandVertex(int32_t index) const;   // 0x00740570, our name
	bool IsLandAndNotMark3(int32_t index) const;   // 0x007405A0, name not certain
	void AddLandTypeAtVertex(uint32_t index, uint16_t landType, float amount);   // 0x007405E0
	bool BrushFnRain(int32_t index, const tBrushContext &context);   // 0x0073D490, name not certain; in the source file of cSTESurfaceWater
	bool BrushFnVolcanoAsh(int32_t index, const tBrushContext &context);   // 0x00740820
	void ClearVertexCliffFlipTriangulationFlags(const SC4Rect<int32_t> &area);   // 0x00740900
	void ClearVertexPropertyFlags(uint16_t flags);   // 0x00740980
	void ClearVertexPropertyFlags(const SC4Rect<int32_t> &area, uint16_t flags);   // 0x007409B0
	void ComputeBoundsOfMarkedRegion(SC4Rect<int32_t> &area, uint16_t mark) const;   // 0x00740A20
	void ComputeSpansForRectangle(SC4Point<float> *corners, int32_t *first, int32_t *last, int32_t &minZ, int32_t &maxZ) const;   // 0x00740BB0
	void FindMinAndMaxHeights();   // 0x00740F70
	void FindMinAndMaxHeights(const SC4Rect<int32_t> &area, float &minimum, float &maximum);   // 0x00740FC0
	void GetCityVertRect(SC4Rect<int32_t> &area);   // 0x00741660, our name
	int32_t GetNeighboringSeaVertex(int32_t index) const;   // 0x00741680
	uint8_t GetNeighbors(int32_t x, int32_t z) const;   // 0x00741710
	void InitBrushParameters();   // 0x00741970
	void SetFlagsWhere(tVertexTest test, uint16_t flags);   // 0x00741DE0, our name
	void PadRectangle(SC4Rect<int32_t> &area, int32_t margin);   // 0x00741E30
	bool QuadIsInBounds(const SC4Point<float> *corners) const;   // 0x00741F10, our name
	void ApplyBrushAtLocation(const cS3DTextureBufferInfo *image, int32_t x, int32_t z, float size, float angle, tBrushFunction function, tBrushContext &context, SC4Rect<int32_t> &area);   // 0x00742180
	void ApplySquareBrush(int32_t x, int32_t z, float size, float angle, tBrushFunction function, uint32_t passes, tBrushContext &context, SC4Rect<int32_t> &area);   // 0x00742440, our name
	void ComputeMinAndMaxAltitudeForTerrainRedisplay(const SC4Rect<int32_t> &area, float &minimum, float &maximum);   // 0x00742660
	bool ComputeBooleanFnForRect(SC4Point<float> *corners, tVertexTest test, float fraction) const;   // 0x00742590
	void DetectShoreVertices();   // 0x007428E0
	uint32_t GetTextureFamilyMember(uint32_t index, uint32_t texture);   // 0x00742F60, our name
	void MarkCliff(int32_t index, bool evenTriangle, bool oddTriangle);   // 0x00742FC0
	void MarkRegion(int32_t distance, tVertexTest isSource, tVertexTest canSpread, uint16_t mark);   // 0x00743210, our name
	bool GetTextureValue(int32_t x, int32_t z, tBrushContext &context);   // 0x00743A10
	void CalculateNormalsAndAssignCliffTextures(const SC4Rect<int32_t> &area);   // 0x00743B60
	void ComputeWaterProximityValues(const SC4Rect<int32_t> &area);   // 0x007440C0
	int32_t GetNeighborWithLowestWaterLevel(int32_t index);   // 0x00744760
	void LowerVertex(uint32_t index, float amount);   // 0x00744AF0
	void RaiseVertex(uint32_t index, float amount);   // 0x00744CA0
	void RestoreWaterLevelsFromTempArray(SC4Rect<int32_t> &area);   // 0x00744D60
	void SmoothenMarkedRegion(const SC4Rect<int32_t> &area, int32_t passes, uint16_t mark);   // 0x00745020
	bool LoadMiscTerrainData(cIGZPersistDBSegment *segment);   // 0x00745490
	bool LoadAltitudes(cIGZPersistDBSegment *segment);   // 0x007455F0
	bool LoadVertexProperties(cIGZPersistDBSegment *segment);   // 0x00745760
	bool SaveEdgeAltitudes(int32_t edge, cIGZPersistDBSegment *segment) const;   // 0x00745800
	bool IsLandVertex(int32_t index) const;   // 0x00745920
	bool IsWaterVertex(int32_t index) const;   // 0x00745950
	bool BrushFnFlora(int32_t index, const tBrushContext &context);   // 0x00745A40
	bool BrushFnLevel(int32_t index, const tBrushContext &context);   // 0x00745BA0
	bool BrushFnRaiseLower(int32_t index, const tBrushContext &context);   // 0x00745C60
	bool BrushFnLakeBed(int32_t index, const tBrushContext &context);   // 0x00745CD0
	bool BrushFnSmoothen(int32_t index, const tBrushContext &context);   // 0x00745DE0, our name
	void DoFloodFlowStep();   // 0x007467F0
	void DoWaterErosion(const SC4Rect<int32_t> &area, int32_t passes);   // 0x00746AD0
	void DoThermalErosion(int32_t passes);   // 0x00746F40, our name
	void ApplyWaterErosionBrush(tBrushContext &context, int32_t size, SC4Rect<int32_t> &area);   // 0x007479B0
	void DoErosion(uint32_t mode, bool isInteractive);   // 0x00747B20
	void AddAshZone(const SC4Rect<int32_t> &area);   // 0x00748040, our name
	bool Create();   // 0x00748130
	void DecideSurfaceCover(const SC4Rect<int32_t> &area);   // 0x007482C0
	void SprayVolcanicAsh(const SC4Rect<int32_t> &area);   // 0x00748950
	void AssignSurfaceTexturesAndColors(SC4Rect<int32_t> &area);   // 0x007490B0
	bool BrushFnPaint(int32_t index, const tBrushContext &context);   // 0x00749130
	bool BrushFnPlaceEffect(int32_t index, const tBrushContext &context);   // 0x00749310
	bool LevelAreaStartingAt(int32_t index, float tolerance, uint16_t mark);   // 0x00749660
	void DoAnimationTick(uint32_t tickCount);   // 0x0074A390
	void UpdateMaxHeightsForEdgeVerticesAssumingDefaultNeighborHt(int32_t side, int32_t cityX, int32_t cityZ, int32_t x, int32_t z, float height, std::map<int32_t, float> &heights);   // 0x0074B000
	void ComputeCellsAndVertsAffectedByReconcilliation(const std::map<int32_t, float> &heights, std::hash_set<int32_t> &affectedCells, std::hash_set<int32_t> &affectedVertices);   // 0x0074B0D0
	void InitFloraBrushInfo();   // 0x0074B5E0
	void ComputeMaxHeightsForEdgeVertices(int32_t side, const SC4Rect<int32_t> &vertexArea, const cISC4RegionalCity *neighbor, std::map<int32_t, float> &heights);   // 0x0074BE80
	void ComputeEdgeVerticesToReconcile(std::map<int32_t, float> &heights, bool useDefaultHeight);   // 0x0074D010
	void ApplyBrushComponents(tBrushDescription &brush, tBrushParameters &parameters);   // 0x0074D730

	bool isInitialized;                                 // +0x0c
	int32_t refCount;                                   // +0x10, AddRef (0x004F7BA0)
	bool isPostCityInitDone;                            // +0x14, 0x00749540
	int32_t terrainType;                                // +0x18, TerrainType (0x0040CF10)
	cISC4City *city;                                    // +0x1c, SL::spCity
	cIGZUnknown *simulator;                             // +0x20, SL::spSimulator
	cSTESurfaceWater *surfaceWater;                     // +0x24, SL::spSurfaceWater
	uint32_t cellCountX, cellCountZ;                    // +0x28, CellCountX (0x0060FB80), CellCountZ (0x004ABAD0)
	uint32_t maxCellX, maxCellZ;                        // +0x30, the counts less one
	uint32_t vertexCountX, vertexCountZ;                // +0x38, the counts plus one
	SC4Rect<int32_t> bounds;                            // +0x40, 0 to the number of cells
	float sizeX, sizeZ;                                 // +0x50, cells times 16, LocationIsInBounds (0x0074C610)
	int32_t field_0x58;
	uint32_t vertexCount;                               // +0x5c
	int32_t field_0x60, field_0x64;
	bool field_0x68;
	cSTETerrainVertex *vertices;                        // +0x6c
	float minHeight, maxHeight;                         // +0x70, MinHeight (0x0074C670), MaxHeight (0x0074C680)
	int32_t field_0x78;
	float seaLevel;                                     // +0x7c, GetSeaLevel (0x00741760)
	int32_t field_0x80;
	int32_t neighborOffsets[8];                         // +0x84, from a vertex to the eight around it
	uint8_t field_0xa4;
	char pad_0xa5[3];
	int32_t field_0xa8;
	SC4Rect<int32_t> pendingArea;                       // +0xac, 0x007440C0, 0x00749850
	int32_t zoom;                                       // +0xbc, 0x007482C0, 0x00749540
	bool isAccumulatingTextureUpdates;                  // +0xc0, 0x0074C6F0
	SC4Rect<int32_t> textureUpdateArea;                 // +0xc4, 0x007420B0
	bool isFlooding;                                    // +0xd4, 0x007467F0
	char pad_0xd5[8];
	bool isWaterSurfaceVisible;                         // +0xdd, 0x00741740
	char pad_0xde[2];
	float *normalWaterLevels;                           // +0xe0, one per vertex, 0x007467F0
	int32_t waterVertexCount;                           // +0xe4, 0x0074C6E0
	cSTETerrainView3D *view;                            // +0xe8, 0x00749540
	bool isViewReady;                                   // +0xec, 0x00749540
	cIGZUnknown *field_0xf0, *field_0xf4;               // from the view, 0x00749540
	cIGZUnknown *field_0xf8;                            // from the view, gets the textures of BrushFnPaint() (0x00749130)
	cIGZUnknown *field_0xfc;                            // makes the effects of BrushFnPlaceEffect() (0x00749310)
	cISC4WeatherSimulator *weather;                     // +0x100
	cIGZUnknown *field_0x104;
	uint32_t floraCount;                                // +0x108, 0x0074D730
	std::vector<cS3DVector3> field_0x10c;
	std::vector<cS3DVector3> previousNormals;           // +0x118, two face normals per cell of a row, 0x00743B60
	std::vector<cS3DVector3> currentNormals;            // +0x124
	char pad_0x130[0x60];
	std::vector<std::vector<uint8_t> > waterProximity;  // +0x190, 0x007440C0
	SC4Rect<int32_t> floodRegion;                       // +0x19c, 0x007467F0
	int32_t floodIteration;                             // +0x1ac
	std::list<tAshZone> ashZones;                       // +0x1b0, 0x00748950
	char pad_0x1b4[0x20];
	std::map<uint32_t, uint32_t> placedPerCell;         // +0x1d4, 0x00749310

private:
	struct CheckLayout;
};

struct cSTETerrain::CheckLayout
{
	typedef char AtIsInitialized[offsetof(cSTETerrain, isInitialized) == 0xc ? 1 : -1];
	typedef char AtTerrainType[offsetof(cSTETerrain, terrainType) == 0x18 ? 1 : -1];
	typedef char AtCellCountX[offsetof(cSTETerrain, cellCountX) == 0x28 ? 1 : -1];
	typedef char AtBounds[offsetof(cSTETerrain, bounds) == 0x40 ? 1 : -1];
	typedef char AtVertexCount[offsetof(cSTETerrain, vertexCount) == 0x5c ? 1 : -1];
	typedef char AtVertices[offsetof(cSTETerrain, vertices) == 0x6c ? 1 : -1];
	typedef char AtSeaLevel[offsetof(cSTETerrain, seaLevel) == 0x7c ? 1 : -1];
	typedef char AtNeighborOffsets[offsetof(cSTETerrain, neighborOffsets) == 0x84 ? 1 : -1];
	typedef char AtPendingArea[offsetof(cSTETerrain, pendingArea) == 0xac ? 1 : -1];
	typedef char AtZoom[offsetof(cSTETerrain, zoom) == 0xbc ? 1 : -1];
	typedef char AtTextureUpdateArea[offsetof(cSTETerrain, textureUpdateArea) == 0xc4 ? 1 : -1];
	typedef char AtIsFlooding[offsetof(cSTETerrain, isFlooding) == 0xd4 ? 1 : -1];
	typedef char AtIsWaterSurfaceVisible[offsetof(cSTETerrain, isWaterSurfaceVisible) == 0xdd ? 1 : -1];
	typedef char AtNormalWaterLevels[offsetof(cSTETerrain, normalWaterLevels) == 0xe0 ? 1 : -1];
	typedef char AtView[offsetof(cSTETerrain, view) == 0xe8 ? 1 : -1];
	typedef char AtWeather[offsetof(cSTETerrain, weather) == 0x100 ? 1 : -1];
	typedef char AtFloraCount[offsetof(cSTETerrain, floraCount) == 0x108 ? 1 : -1];
	typedef char AtPreviousNormals[offsetof(cSTETerrain, previousNormals) == 0x118 ? 1 : -1];
	typedef char AtWaterProximity[offsetof(cSTETerrain, waterProximity) == 0x190 ? 1 : -1];
	typedef char AtFloodRegion[offsetof(cSTETerrain, floodRegion) == 0x19c ? 1 : -1];
	typedef char AtAshZones[offsetof(cSTETerrain, ashZones) == 0x1b0 ? 1 : -1];
	typedef char AtPlacedPerCell[offsetof(cSTETerrain, placedPerCell) == 0x1d4 ? 1 : -1];
	typedef char SizeOfBrushComponent[sizeof(tBrushComponent) == 0x4c ? 1 : -1];
	typedef char SizeOfBrushDescription[sizeof(tBrushDescription) == 0x70 ? 1 : -1];
	typedef char Size[sizeof(cSTETerrain) == 0x1e0 ? 1 : -1];
};

#endif
