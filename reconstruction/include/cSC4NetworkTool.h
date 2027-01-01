#ifndef SC4_CSC4NETWORKTOOL_H
#define SC4_CSC4NETWORKTOOL_H
// cSC4NetworkTool: plans and places one kind of network, 0x368 bytes, and the classes it is made of. Bases and virtual functions: the two
// class tables (0x00AA8748, 81 slots, and 0x00AA8738) that the constructor (0x0062C5F0) stores at +0 and +4. Names and arguments of the
// functions and the names of the nested classes: the Mac build, unless the line says otherwise; it does not give results, they are
// those of the sources. Beside the virtual functions only those are declared that a source of this class defines or calls. Layout:
// the constructor, Init (0x006269C0) and the sources of the functions. The names of the members are ours, after the functions that use them.
// A cell key is z << 16 | x, unsigned long as in tSolvedCell. A step is one row of cells across the network that is being dragged. A direction counts eighths of a turn.
#include <stddef.h>
#include <hash_map>
#include <hash_set>
#include <list>
#include <map>
#include <set>
#include <vector>
#include "cIGZMessageTarget2.h"
#include "cISC4NetworkTool.h"
#include "cRZAutoRefCount.h"
#include "SC4Point.h"
#include "tSolvedCell.h"

class cGZPersistResourceKey;
class cIGZMessage2;
class cISC4LotManager;
class cISC4NetworkOccupant;
class cISC4Occupant;
class cISC4OccupantFilter;
class cISC4OccupantManager;
class cISCResExemplar;
class cISTETerrain;
class cRZString;
class cSC4NetworkSupportStructInfo;
class cSC4TileEvaluator;
template <class T> class SC4CellRegion;

// How a network leaves the four sides of a cell: one byte per side, the low three bits are the kind of edge. The constructor is ours: the
// one of cSC4NetworkCellInfo clears the edges.
class cSC4TileNeighborhoodCompact
{
public:
	cSC4TileNeighborhoodCompact() : edges(0) {}
	cSC4TileNeighborhoodCompact(const cSC4TileNeighborhoodCompact &other);   // 0x00620DD0

	void SetEdgeCondition(int32_t side, uint8_t condition);   // 0x00620FC0
	// The names of these three are ours. The sides that the network leaves straight and those that it leaves at a slant, and how many there are of each.
	void GetStraightAndDiagonalEdges(int32_t *straight, int32_t *diagonal, int32_t *straightCount, int32_t *diagonalCount) const;   // 0x00620DF0
	void SetEdgeTypeMinor(int32_t side, uint8_t type);   // 0x00621070, bits 3 and up of the side
	void SetEdgeTypeMajor(int32_t side, uint8_t type);   // 0x006335B0, bits 0 to 2

	uint32_t edges;
};

// What the tool knows about one cell, 0xBC bytes. Layout: the constructor and 0x00633030, which fills it from the occupant of the cell.
class cSC4NetworkCellInfo
{
public:
	struct tHeightRange { float low, high; };   // our name

	cSC4NetworkCellInfo();   // 0x00647850
	cSC4NetworkCellInfo(const cSC4NetworkCellInfo &other);   // 0x006478A0
	cSC4NetworkCellInfo &operator=(const cSC4NetworkCellInfo &other);   // 0x00632D50

	void RecomputeEdgesFromAllTypes();   // 0x00647830

	int32_t x, z;
	uint32_t networkFlags;                            // +0x08, one bit for each type of network
	cRZAutoRefCount<cISC4NetworkOccupant> occupant;   // +0x0C, the network that is there already
	bool isNew;                                       // +0x10
	int32_t step;                                     // +0x14, -1 for a cell that the drag does not touch
	cSC4TileNeighborhoodCompact edges[13];            // +0x18, by type of network
	cSC4TileNeighborhoodCompact combinedEdges;        // +0x4C, those of all types
	uint8_t oneWayDirections;                         // +0x50
	bool isExisting;                                  // +0x51
	bool isIntersection;                              // +0x52, part of a highway intersection
	bool isImmovable;                                 // +0x53
	bool isInserted;                                  // +0x54, the result of cISC4OccupantManager::InsertOccupant
	bool isTunnel;                                    // +0x55, set for the cells of a step of type 3 (0x00633250)
	bool isRaised;                                    // +0x56, its network does not lie on the ground
	bool flag_0x57;                                   // +0x57
	float heights[4];                                 // +0x58, at the corners
	tHeightRange allowedHeights[4];                   // +0x68
	tHeightRange preferredHeights[4];                 // +0x88
	int32_t vertices[4];                              // +0xA8, the terrain vertices at the corners
	int32_t solvedIndex;                              // +0xB8, index into the solved cells, -1 if none
};

// The cells that the tool has looked at, 0x28 bytes: two hash tables (0x00648000).
class cSC4NetworkWorldCache
{
public:
	cSC4NetworkWorldCache();   // 0x00648000
	~cSC4NetworkWorldCache();   // 0x00647AE0

	cSC4NetworkCellInfo *GetCell(unsigned long cellKey);   // 0x00647A20
	void Clear();   // 0x00647B20
	cSC4NetworkCellInfo &CreateCell(unsigned long cellKey);   // 0x00647E10

private:
	uint32_t unknown_0x00[10];
};

// Finds vertex heights that fit all the limits it was given, 0x64 bytes.
class cSC4VertexHtConstraintSatisfier
{
public:
	// Our name. 0x0065FB60 fills it in.
	struct tVertex { float low, high; char unknown_0x08[0xC]; float height; int32_t unknown_0x18; };

	void Init(float lowestHeight, float highestHeight);   // 0x0065E710
	bool GetHeight(int32_t vertex, float &height) const;   // 0x0065EB00
	void InsertPreferredValueConstraint(int32_t vertex, float height);   // 0x0065EB90
	void InsertPreferredRangeConstraint(int32_t vertex, float low, float high);   // 0x0065EBE0
	void AddVertexToSolve(int32_t vertex, float height);   // 0x0065FB60
	void InsertRangeConstraint(int32_t vertex, float low, float high);   // 0x0065FED0
	void Shutdown();   // 0x006601A0
	void InsertFixedVertex(int32_t vertex, float height);   // 0x00660360
	bool Solve();   // 0x00660B10

	char unknown_0x00[8];
	float minimum, maximum;                               // +0x08
	char unknown_0x10[4];
	std::hash_map<unsigned long, float> heights;          // +0x14
	std::hash_map<unsigned long, tVertex> vertices;       // +0x28
	char unknown_0x3C[0x28];
};

// Limits for the shape of a network, 0xAC bytes. Layout: the assignment and the destructor. The name is that of cISC4NetworkTool.h.
class tPlacementParams
{
public:
	tPlacementParams &operator=(const tPlacementParams &other);   // 0x00626860
	~tPlacementParams();   // 0x00624F70

	float maxSlope;                             // +0x00, height over length
	char unknown_0x04[8];
	float maxTerrainRise;                       // +0x0C, how far 0x00644B20 lets the terrain move up
	float maxTerrainDrop;                       // +0x10
	float existingTolerance;                    // +0x14, for the heights of a cell with a network (0x00633250)
	float maxSlopeAngle;                        // +0x18
	float tunnelSlopeAngle;                     // +0x1C
	float heightTolerance;                      // +0x20
	bool flag_0x24;
	bool straightOnly;                          // +0x25
	std::vector<int32_t> unknown_0x28;
	float newTolerance;                         // +0x34, for the heights of a cell without a network
	char unknown_0x38[4];
	float supportClearance;                     // +0x3C
	char unknown_0x40[0x14];
	std::vector<uint32_t> tunnelExemplars;      // +0x54
	std::vector<int32_t> tunnelRotations;       // +0x60
	std::vector<float> tunnelHeights;           // +0x6C
	char unknown_0x78[0x24];
	uint32_t demolitionCost;                    // +0x9C, the cost that the occupants get (0x00624210)
	std::vector<uint32_t> supportModels;        // +0xA0
};

// A bridge that is put together from ready pieces: what stands in each cell, for one length of bridge.
class cSC4NetworkBridgeSpecialization
{
public:
	struct tPiece { float heightOffset; uint32_t pieceId; uint8_t rotation; int32_t networkFlags; int32_t slopeKind; };   // our name
	std::vector<tPiece> pieces;
	std::vector<float> stepHeights;
};

// One type of bridge, 0x178 bytes. Members: 0x0062DCB0, 0x0062EEB0 and 0x0062F760.
class cSC4NetworkBridgeTypeInfo
{
public:
	char unknown_0x00[4];
	uint32_t minLength;                         // +0x04, in steps
	uint32_t maxLength;                         // +0x08
	char unknown_0x0C[0x74];
	std::vector<float> columnOffsets;           // +0x80, by rotation
	std::vector<float> columnOffsetsKind1;      // +0x8C, for a piece of kind 1
	bool isLandBridge;                          // +0x98, 0x0062F9D0 sorts the types by these two
	bool isWaterBridge;                         // +0x99
	char unknown_0x9A[0x16];
	uint32_t suspenderTopTexture;               // +0xB0
	uint32_t suspenderTexture;                  // +0xB4
	float suspenderWidth;                       // +0xB8, 0: as wide as the side
	float suspenderBase;                        // +0xBC
	float suspenderInset;                       // +0xC0
	char unknown_0xC4[4];
	float minSlope, maxSlope;                   // +0xC8
	float baseHeight;                           // +0xD0
	char unknown_0xD4[0x98];
	std::map<int, cSC4NetworkBridgeSpecialization> specializations;   // +0x16C, by the number of steps
};

// One type of network, 0x114 bytes.
class cSC4NetworkTypeInfo
{
public:
	char unknown_0x00[0xC];
	uint32_t resourceGroup;                              // +0x0C
	char unknown_0x10[0xC];
	uint32_t width;                                      // +0x1C, in cells; unsigned in 0x0063AF40
	uint32_t length;                                     // +0x20
	char unknown_0x24[0xC];
	std::vector<cSC4NetworkBridgeTypeInfo> bridgeTypes;  // +0x30
	char unknown_0x3C[0x14];                             // +0x3C, a hash table: support structures by piece (0x00625860)
	tPlacementParams placementParams;                    // +0x50
	uint32_t crossableNetworks;                          // +0xFC, one bit for each type of network
	float slope, slopeDiagonal;                          // +0x100, diagonal: 1/sqrt(2) of the straight value
	float smoothness, smoothnessDiagonal;                // +0x108
	char unknown_0x110[4];
};

// Exchanges two pieces that lie side by side for two others. The name is that of the Mac build; the rules are a multimap by the first piece.
class cSC4NetworkTileConflictRule
{
public:
	struct tPiece   // our name
	{
		uint32_t id;
		uint8_t rotation;   // bits 0-1 quarter turns, bit 7 mirrored
	};
	tPiece from[2];         // the piece of the cell (its id is the key) and the piece of the neighbour
	tPiece to[2];           // to[0].id 0: the pair is not allowed
};
typedef std::multimap<uint32_t, cSC4NetworkTileConflictRule> tConflictRules;   // our names
typedef std::pair<tConflictRules::iterator, tConflictRules::iterator> tConflictRuleRange;

// Draws the cells of a network that is not built yet, 0x58 bytes. Three class tables (0x00620AD0).
class cSC4NetworkPreview : public cIGZUnknown
{
public:
	cSC4NetworkPreview();   // 0x00620AD0

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	bool Init();   // 0x0061FD10
	void AddUntexturedSelection(const SC4Point<int32_t> &cell, uint32_t color, const float *heights, float offset, bool);   // 0x00620820
	void AddTexturedSelection(const SC4Point<int32_t> &cell, uint32_t color, const float *heights, const cGZPersistResourceKey &key, int32_t rotation, bool flip, float offset, bool);   // 0x00620BC0
	void Erase(const SC4Point<int32_t> &cell);   // 0x00620CF0

	uint32_t unknown_0x04[21];
};

class cSC4NetworkTool : public cISC4NetworkTool, public cIGZMessageTarget2
{
public:
	struct tDraggedStep
	{
		uint32_t first, last;   // indices into the dragged cells, the last one included
		int32_t type;           // 0: an ordinary step (IsRegularStep), 2: the end of a tunnel, 3: inside it (0x00639490)
	};
	struct tImmovablePortion { int32_t firstStep, lastStep; float startHeight, endHeight; };
	struct tTunnel { float startAltitude, endAltitude; int32_t firstStep, lastStep; };
	// A highway intersection on the way.
	struct tIntersection
	{
		uint32_t ruleId;
		int32_t x, z;
		int32_t step;
		int32_t firstStep, lastStep;
		// Nothing here reads or sets it; 0x0062C0F0 copies it. Its type is taken from the bytes of 0x0063B340, which needs a float.
		float unknown_0x18;
		std::vector<unsigned long> cellKeys;   // +0x1C
	};
	// One cell of a bridge, 0x50 bytes.
	struct tBridgePiece
	{
		// Our name. A part of its structure.
		struct tSegment { float from[3], to[3]; float halfHeight; uint32_t texture; };

		int32_t kind;
		int32_t x, z;
		uint32_t pieceId;                 // +0x0C
		uint8_t rotation;                 // +0x10
		float cornerHeights[4];           // +0x14
		float height;                     // +0x24
		float columnHeight;               // +0x28
		float suspenderHeights[4];        // +0x2C, relative to suspenderScale
		float suspenderScale;             // +0x3C
		uint8_t suspenderFlags;           // +0x40
		std::vector<tSegment> segments;   // +0x44
	};
	struct tBridge
	{
		int32_t networkType;
		int32_t firstStep, lastStep;
		int32_t bridgeType;                 // +0x0C
		float roadHeight;                   // +0x10
		float height;                       // +0x14
		bool isLandBridge;                  // +0x18
		std::vector<tBridgePiece> pieces;   // +0x1C
	};
	// Our names, the Mac build gives none for these three: a cell in which the network may meet another one, the edges that
	// AddEdgesToTile (0x00629170) notes for a cell, and a connection to a neighbour city.
	struct tChangedCell { int32_t x, z; uint32_t networks; };
	struct tAdditionalDraw { int32_t x, z; uint32_t edges; int32_t networkType; uint8_t unknown_0x10, unknown_0x11; };
	struct tNeighborConnection
	{
		int32_t cellKey;
		uint32_t edgeMask;
		int32_t outsideX, outsideZ;
		int32_t connectionType;
		bool isSecondary;
	};

	cSC4NetworkTool(int32_t networkType);   // 0x0062C5F0

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x00623290
	virtual uint32_t AddRef();   // 0x00695330
	virtual uint32_t Release();   // 0x00623270

	virtual bool Init();   // 0x006269C0
	virtual bool Shutdown();   // 0x00626D30
	virtual void Reset();   // 0x00626F90
	virtual uint8_t GetUITool(cISC4NetworkToolUI **outUi);   // 0x00623B20
	virtual bool PlaceNetworkOccupants(uint32_t startX, uint32_t startZ, uint32_t endX, uint32_t endZ, uint32_t networkMask, cISC4NetworkTool *toolCallback, bool bUseWorldCache, int32_t networkType);   // 0x00629210
	virtual void PlaceNetworkOccupantById(int32_t x, int32_t z, uint32_t occupantId, bool usable, int32_t networkType);   // 0x00624FD0
	virtual bool OccupantExists(uint32_t x, uint32_t z, uint32_t networkMask, uint32_t &outOccupantId);   // 0x006248D0
	virtual void UpdateOnZoneChange(SC4Rect<int32_t> rect, uint32_t unknown2);   // 0x0062C900
	virtual void ForceReload();   // 0x0062C8C0
	virtual void SetTraceFinal(bool enable);   // 0x00648F10
	virtual void ClearFailureReason();   // 0x0062C8E0
	virtual uint8_t GetFailureState() const;   // 0x0062C8F0
	virtual void GetFailureReasonString(cIGZString &outStr) const;   // 0x0062CA40
	virtual void ClearCellPreviews();   // 0x00625580
	virtual void ClearOccupantHighlights();   // 0x00625F10
	virtual bool DrawNetworkLine(SC4Point<uint32_t> &start, SC4Point<uint32_t> &end, bool snap, int32_t networkType);   // 0x0063AF40
	virtual void PlaceAllSegments(bool commit, bool previewOnly, bool allowDemolition, int32_t networkType);   // 0x0063BDC0
	virtual int32_t GetCostOfSolution() const;   // 0x00625640
	virtual void EnablePreviewUpdate(bool enable);   // 0x0062C8D0
	virtual void SetAnchorPoints(const std::vector<SC4Point<uint32_t> > &points);   // 0x0062CA20
	virtual void GetDraggedCells(std::vector<SC4Point<uint32_t> > &outCells) const;   // 0x0062CA30
	virtual void SetValidStepCount(uint32_t count);   // 0x0062CA10
	virtual uint32_t GetValidStepCount() const;   // 0x00407AB0
	virtual uint32_t GetStraightStepCount() const;   // 0x00407AC0
	virtual uint32_t GetTotalStepCount() const;   // 0x00809240
	virtual bool IsRegularStep(uint32_t stepIndex) const;   // 0x0062C9C0
	virtual void GetLastValidPoint(SC4Point<uint32_t> &outPoint) const;   // 0x0062C9E0
	virtual bool GetPossibleBridges(std::vector<int32_t> &outBridgeInstanceIds) const;   // 0x00626E80
	virtual int32_t GetPreferredBridge() const;   // 0x00623B70
	virtual void SetPreferredBridge(int32_t bridgeId);   // 0x00623B80
	virtual float GetBridgeAltitudeOverride();   // 0x00623B90
	virtual void SetBridgeAltitudeOverride(float altitude);   // 0x00623BA0
	virtual void GetBridgeName(cIGZString &outStr, int32_t bridgeInstanceId) const;   // 0x00624AF0
	virtual int32_t GetMajorBridge() const;   // 0x00624130
	virtual bool GetMajorBridgeAltitude(float &outAltitude) const;   // 0x00624180
	virtual bool GetMajorBridgeReferenceAltitude(float &outAltitude) const;   // 0x00624150
	virtual bool IsMajorBridgeLandBridge() const;   // 0x006241B0
	virtual bool GetBridgeBitmapKey(int32_t bridgeId, uint32_t &outGroup, uint32_t &outInstance) const;   // 0x00624B20
	virtual bool GetPossibleNeighborConnection(NeighborConnectionInfo &outInfo) const;   // 0x006241D0
	virtual uint32_t ViewInputControlId() const;   // 0x0062C910
	virtual uint32_t CursorId() const;   // 0x0062C930
	virtual uint32_t DirectionalCursorBase() const;   // 0x0062C940
	virtual void PenWidth(int32_t &outWidthX, int32_t &outWidthZ) const;   // 0x0062C950
	virtual bool StopPickAtWater() const;   // 0x00648F00
	virtual uint32_t GetToolViewId() const;   // 0x0062C920
	virtual void GetPlacementParams(tPlacementParams &outParams) const;   // 0x0062CAD0
	virtual void QueryUserForPotentialIntersections();   // 0x0062D450
	virtual void DestroyOccupantsAndResolve(const std::vector<cISC4NetworkOccupant *> &occupants);   // 0x0062A5C0

	virtual ~cSC4NetworkTool();   // 0x0062CAF0, slot 51 is 0x0062CD30
	virtual void GetFailureReasonString(int32_t reason, cRZString &outStr);   // 0x0062BF60
	virtual bool DoNetworkSpecificPlacement(bool, bool);   // 0x0062C980
	virtual void CreateNetworkOccupant(cSC4NetworkCellInfo *cell, cISC4NetworkOccupant **outOccupant, float (*vertices)[3], uint32_t occupantClass);   // 0x00624210
	virtual void InsertOccupantsForSolvedCells(std::vector<tSolvedCell> &cells, std::list<cISC4NetworkOccupant *> *occupants, bool previewOnly);   // 0x006258C0
	virtual bool CanTilesBeSupportedOnTerrain(int32_t networkType);   // 0x00644B20
	virtual void UpdateTerrainHeights(std::vector<uint32_t> &vertices);   // 0x00644530
	virtual void AddCellPreview(cSC4NetworkCellInfo &cell, const tSolvedCell &solved);   // 0x006246A0
	virtual int32_t UpdateOccupantHighlights(int32_t stepCount);   // 0x006299A0
	virtual void DestroyHilightedOccupants();   // 0x00624920
	virtual bool AllowBridges();   // 0x00648F00
	virtual bool AllowTunnels();   // 0x00648F00
	virtual bool IsStoppedByWater();   // 0x00648F00
	virtual bool ShouldAutoConnect();   // 0x00648EF0, a body that other classes share
	virtual bool TestForAutoConnectOccupant(int32_t x, int32_t z);   // 0x00638680
	virtual bool IdentifyStartingConditions(int32_t &stepCount);   // 0x00638710
	// The compiler puts overloads into the table in reverse order: 0x006392F0 is slot 67, 0x00639170 slot 68.
	virtual void CheckForReservedTiles(int32_t &stepCount, int32_t networkType, bool skipSteps);   // 0x00639170
	virtual bool CheckForReservedTiles(int32_t x, int32_t z, int32_t networkType);   // 0x006392F0
	virtual bool CheckForGoodTerrain(int32_t &stepCount);   // 0x00638990
	virtual void StartPlacing();   // 0x00407990
	virtual void CreateCellInfosForCurrentPlacementTiles(int32_t networkType);   // 0x00633250
	virtual void InsertNetworkOccupant(cSC4NetworkCellInfo &cell, const tSolvedCell &solved, std::list<cISC4NetworkOccupant *> *occupants);   // 0x006278A0
	virtual float GetNetworkVertexHt(int32_t vertex) const;   // 0x006444F0
	virtual float GetNetworkHeightForTerrainHeight(float altitude) const;   // 0x0062C990
	virtual void PropagateSolvedCellsForSmoothing();   // 0x00407990
	virtual void InsertRangeConstraintsForCell(unsigned long cellKey);   // 0x006360C0
	virtual void ApplyPlaneConstraintToRegularCells(std::vector<tImmovablePortion> &portions);   // 0x00637B90
	virtual void InsertNetworkSpecificConstraintsForCell(unsigned long cellKey);   // 0x00648F10
	virtual void ReloadNetworkSpecificInfo(uint32_t);   // 0x00648F10
	virtual void SetQuadTrianglesToDraw(cISC4NetworkOccupant *occupant, const cSC4TileNeighborhoodCompact &edges);   // 0x00623CE0

	virtual bool DoMessage(cIGZMessage2 *pMessage);   // 0x00624480

	uint32_t DetermineSupportType(cSC4NetworkCellInfo &cell);   // 0x00623BB0
	static bool IsSimpleDiagonalNetwork(cSC4NetworkCellInfo &cell, int32_t networkType);   // 0x00623C90
	cISCResExemplar *GetOccupantExemplar(uint32_t pieceId, uint32_t group);   // 0x006244B0
	bool HasEvenNeighborX(int32_t x, int32_t z, uint32_t networkMask);   // 0x00624510, our name
	bool HasEvenNeighborZ(int32_t x, int32_t z, uint32_t networkMask);   // 0x00624590, our name
	void SetExemplarForOccupant(cISC4NetworkOccupant *occupant, uint32_t exemplarId, const float *offset, uint8_t rotation, uint32_t group);   // 0x00624860
	void SetTerrainHilight(int32_t stepCount);   // 0x00624BF0
	cSC4NetworkSupportStructInfo *GetSupportStructureInfo(uint32_t pieceId);   // 0x00625860, our name
	void ClearNetworkOccsFromCell(uint32_t x, uint32_t z, cISC4OccupantFilter *filter);   // 0x006272F0
	void CopyTunnelElevationConstraintsIntoCellInfo(std::vector<tImmovablePortion> &portions);   // 0x006274B0
	void InsertHighwayIntersectionPiece(cSC4NetworkCellInfo *cell, std::list<cISC4NetworkOccupant *> *occupants, bool commit, uint32_t pieceId, uint32_t rotation, int32_t x, int32_t z, uint32_t modelId);   // 0x006276D0
	cISC4NetworkOccupant *InsertTunnelPiece(uint8_t direction, uint8_t piece, cSC4NetworkCellInfo *cell);   // 0x00628390
	void InsertTunnelPieces(int32_t networkType);   // 0x006287D0
	// unsigned long: its address is the key for the table of the rules (0x00B452B0)
	void InsertHighwayIntersection(int32_t x, int32_t z, unsigned long ruleId, std::list<cISC4NetworkOccupant *> *occupants, bool build, bool commit);   // 0x0062C3A0
	bool InsertIsolatedHighwayIntersection(int32_t x, int32_t z, uint32_t ruleId, bool build);   // 0x0062CD50
	void GetVertexPosition(uint32_t vertex, float *x, float *z) const;   // 0x0062DB30, our name
	void AddSuspendedBridgeStructures(cISC4NetworkOccupant *occupant, const tBridgePiece &piece, cSC4NetworkCellInfo *cell, const cSC4NetworkBridgeTypeInfo &bridgeType);   // 0x0062DF30
	bool CheckBridgeStepEdgeTypes(int32_t step, int32_t networkType);   // 0x0062EB80
	bool PadStepsToMakeMinBridgeSpan(int32_t length, int32_t &firstStep, int32_t &lastStep, int32_t networkType);   // 0x0062ECD0
	void InsertBridgePiece(const tBridgePiece &piece, cSC4NetworkCellInfo *cell, const cSC4NetworkBridgeTypeInfo &bridgeType, std::list<cISC4NetworkOccupant *> *occupants);   // 0x0062EEB0
	cSC4NetworkCellInfo *CreatePlaceholderCellInfo(uint32_t x, uint32_t z, int32_t networkType);   // 0x00632EF0
	cSC4NetworkCellInfo *ComputeAndStoreCellInfo(unsigned long cellKey);   // 0x00633030
	cSC4NetworkCellInfo *GetCellInfo(unsigned long cellKey);   // 0x00633220
	bool MarkExtendingDiagonalEdges(const cSC4NetworkCellInfo &cell, bool *extending, int32_t networkType);   // 0x006335E0
	enum { kNoRule, kReplaced, kBlocked };   // our names, results of PatchTilePair
	int32_t PatchTilePair(const tConflictRuleRange &rules, tSolvedCell &cell, tSolvedCell &neighbor, int32_t side);   // 0x006337E0
	bool AssignSimpleEdgeSubtypes(cSC4NetworkCellInfo *cell, int32_t networkType, const std::hash_set<unsigned long> &cells, bool apply);   // 0x00633A60
	bool AssignComplexEdgeSubtypes(cSC4NetworkCellInfo *cell, int32_t networkType, const std::hash_set<unsigned long> &cells, bool apply);   // 0x00633C10
	bool SolveMultiTypeSeparation(const SC4Point<int32_t> &cell, int32_t networkType, uint32_t &pieceId, uint8_t &rotation, bool &flip);   // 0x00633FA0
	void ApplyNetworkRules(std::hash_set<unsigned long> &open, std::hash_set<unsigned long> &targets, std::hash_set<unsigned long> &closed, cSC4TileEvaluator *evaluator, cISC4OccupantManager *occupantManager, int32_t networkType);   // 0x006340D0
	void SolveMultiTypeIntersections(const std::hash_set<unsigned long> &cells, std::vector<uint32_t> &solved, int32_t networkType);   // 0x00634820
	bool AdjustTileSubsets(std::vector<tSolvedCell> &cells, bool dropBlockedCells);   // 0x00634D70
	bool VerifyTileSubsets(std::vector<tSolvedCell> &cells);   // 0x00635290
	void ComputeInitialSmoothingSet(int32_t radius);   // 0x00636AB0
	void InsertIntersectionCellsIntoSolvedSet();   // 0x006371E0
	void GetElevationForReferencePlaneVertex(int32_t vertex, float &elevation, bool &isFixed);   // 0x006374B0
	void ComputeReferencePlaneForVertexMovement(float *plane, int32_t firstStep, int32_t lastStep, float firstHeight, float lastHeight);   // 0x00637780, plane: a, b, c, d
	void BreakIntoStraightAndDiagSegments(const SC4Point<uint32_t> &start, SC4Point<uint32_t> &end, int32_t &length, int32_t &straightLength, int32_t &majorDirection, int32_t &minorDirection, int32_t &sideX, int32_t &sideZ, bool snap, int32_t width, int32_t networkLength);   // 0x00637EB0
	bool FindTunnelEnd(tTunnel &tunnel);   // 0x00638770
	void IdentifyTunnelCells(int32_t &stepCount);   // 0x00639490
	void ComputeDraggedCells(const SC4Point<uint32_t> &start, const SC4Point<uint32_t> &end, int32_t sideX, int32_t sideZ, int32_t networkType);   // 0x00639790
	static void AddSupportColumnToOccupant(cISC4NetworkOccupant *occupant, const float (*top)[3], const float (*bottom)[3], bool reversed);   // 0x00643B70, the two const are ours
	void AddSupportStructures(cISC4NetworkOccupant *occupant, cSC4NetworkCellInfo &cell, cSC4NetworkSupportStructInfo *support, int32_t kind);   // 0x00643FB0
	void InsertIntersectionConstraints(cSC4VertexHtConstraintSatisfier &satisfier);   // 0x00644710

	std::vector<tChangedCell> changedCells;                       // +0x08
	uint32_t refCount;                                            // +0x14
	bool isInitialized;                                           // +0x18
	cSC4NetworkWorldCache worldCache;                             // +0x1C
	cISTETerrain *terrain;                                        // +0x44
	cISC4OccupantManager *occupantManager;                        // +0x48
	cISC4LotManager *lotManager;                                  // +0x4C
	bool isPlacing;                                               // +0x50, false: only the preview is drawn
	char unknown_0x51[3];                                         // +0x51, two flags at +0x52 and +0x53; ForceReload sets the second one
	std::vector<tDraggedStep> steps;                              // +0x54
	std::vector<SC4Point<uint32_t> > draggedCells;                // +0x60
	bool rowsAlongX;                                              // +0x6C
	int32_t totalStepCount;                                       // +0x70, GetTotalStepCount
	int32_t straightStepCount;                                    // +0x74, GetStraightStepCount
	int32_t validStepCount;                                       // +0x78, GetValidStepCount
	int32_t majorDirection;                                       // +0x7C, bit 1: which axis the network follows
	int32_t minorDirection;                                       // +0x80
	std::hash_set<unsigned long> rejectedCells;                   // +0x84
	std::vector<tSolvedCell> solvedCells;                         // +0x98
	std::hash_set<unsigned long> cellsToBeSolved;                 // +0xA4
	std::hash_set<unsigned long> fixedVertices;                   // +0xB8
	std::vector<tIntersection> intersections;                     // +0xCC
	std::vector<tBridge> bridges;                                 // +0xD8
	std::vector<tTunnel> tunnels;                                 // +0xE4
	std::vector<tAdditionalDraw> additionalDraws;                 // +0xF0
	uint32_t supportVariation;                                    // +0xFC
	std::vector<tNeighborConnection> newConnections;              // +0x100
	std::vector<tNeighborConnection> allConnections;              // +0x10C
	std::vector<SC4Point<uint32_t> > anchorPoints;                // +0x118, SetAnchorPoints
	cSC4VertexHtConstraintSatisfier networkSatisfier;             // +0x124, the heights of the network
	cSC4VertexHtConstraintSatisfier terrainSatisfier;             // +0x188, those of the terrain below it
	uint32_t unknown_0x1EC;
	cRZAutoRefCount<cSC4NetworkPreview> preview;                  // +0x1F0
	std::vector<int32_t> possibleBridges;                         // +0x1F4, GetPossibleBridges
	int32_t preferredBridge;                                      // +0x200, -1: none
	float bridgeAltitudeOverride;                                 // +0x204, -1: none
	int32_t insertOptions;                                        // +0x208, for cISC4OccupantManager::InsertOccupant
	uint32_t failureReason;                                       // +0x20C
	SC4CellRegion<int32_t> *demolitionRegion;                     // +0x210
	std::set<cRZAutoRefCount<cISC4Occupant> > demolishedOccupants; // +0x214
	int64_t demolitionCost;                                       // +0x220
	char unknown_0x228[0xC];                                      // +0x228, a second set
	bool previewUpdateEnabled;                                    // +0x234, EnablePreviewUpdate
	float cellSize;                                               // +0x238
	float maxStepHeight;                                          // +0x23C, over one cell
	uint32_t cellCountX, cellCountZ;                              // +0x240
	uint32_t vertexCountX, vertexCountZ;                          // +0x248
	int32_t nearVertexOffsets[8];                                 // +0x250, by direction: steps in the grid of corner heights from the first vertex of a cell
	int32_t farVertexOffsets[8];                                  // +0x270
	tPlacementParams placementParams;                             // +0x290, GetPlacementParams
	std::vector<int32_t> waterBridgeTypes;                        // +0x33C, indices into the bridge types, from 0x0062F9D0
	std::vector<int32_t> landBridgeTypes;                         // +0x348
	bool hasBridges;                                              // +0x354
	cSC4NetworkTypeInfo *typeInfo;                                // +0x358
	int32_t networkType;                                          // +0x35C
	uint32_t filterNetworks;                                      // +0x360, those that networkFilter lets through
	cISC4OccupantFilter *networkFilter;                           // +0x364

private:
	static void CheckLayout()
	{
		typedef char AtWorldCache[offsetof(cSC4NetworkTool, worldCache) == 0x1C ? 1 : -1];
		typedef char AtSteps[offsetof(cSC4NetworkTool, steps) == 0x54 ? 1 : -1];
		typedef char AtRejectedCells[offsetof(cSC4NetworkTool, rejectedCells) == 0x84 ? 1 : -1];
		typedef char AtSupportVariation[offsetof(cSC4NetworkTool, supportVariation) == 0xFC ? 1 : -1];
		typedef char AtTerrainSatisfier[offsetof(cSC4NetworkTool, terrainSatisfier) == 0x188 ? 1 : -1];
		typedef char AtPreview[offsetof(cSC4NetworkTool, preview) == 0x1F0 ? 1 : -1];
		typedef char AtDemolitionCost[offsetof(cSC4NetworkTool, demolitionCost) == 0x220 ? 1 : -1];
		typedef char AtCellSize[offsetof(cSC4NetworkTool, cellSize) == 0x238 ? 1 : -1];
		typedef char AtPlacementParams[offsetof(cSC4NetworkTool, placementParams) == 0x290 ? 1 : -1];
		typedef char AtNetworkFilter[offsetof(cSC4NetworkTool, networkFilter) == 0x364 ? 1 : -1];
		typedef char SizeOfTool[sizeof(cSC4NetworkTool) == 0x368 ? 1 : -1];
		typedef char SizeOfCellInfo[sizeof(cSC4NetworkCellInfo) == 0xBC ? 1 : -1];
		typedef char SizeOfSatisfier[sizeof(cSC4VertexHtConstraintSatisfier) == 0x64 ? 1 : -1];
		typedef char SizeOfParams[sizeof(tPlacementParams) == 0xAC ? 1 : -1];
		typedef char SizeOfPreview[sizeof(cSC4NetworkPreview) == 0x58 ? 1 : -1];
		typedef char SizeOfBridgeType[sizeof(cSC4NetworkBridgeTypeInfo) == 0x178 ? 1 : -1];
		typedef char SizeOfNetworkType[sizeof(cSC4NetworkTypeInfo) == 0x114 ? 1 : -1];
		typedef char SizeOfIntersection[sizeof(tIntersection) == 0x28 ? 1 : -1];
		typedef char SizeOfBridge[sizeof(tBridge) == 0x28 ? 1 : -1];
		typedef char SizeOfBridgePiece[sizeof(tBridgePiece) == 0x50 ? 1 : -1];
	}
};

#endif
