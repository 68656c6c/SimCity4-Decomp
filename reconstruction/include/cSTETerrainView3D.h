#ifndef SC4_CSTETERRAINVIEW3D_H
#define SC4_CSTETERRAINVIEW3D_H

// cSTETerrainView3D: draws the terrain, the water and the side cliffs of the city (0xe8 bytes, 0x00757470 allocates it). Class name and
// functions are names of the Mac build unless marked. Bases and virtual functions: class tables 0x00AB4480 (cISC4ViewObject3D), 0x00AB4468
// (cRZUnknown), 0x00AB4410 (cISTETerrainView), 0x00AB4400 (cIGZMessageTarget2) and 0x00AB43E8 (cIGZSerializable). Names of the fields are ours.
// They are shown by the constructor (0x007567C0), Init() (0x0075C420), Shutdown() (0x007560F0), the destructor (0x00756980) and the functions
// named beside them. The tables that all views share (vertices, indices, which columns of a row are drawn) are static members in the Mac build:
// 0x00B4C668 to 0x00B4C7E4, see names/mac64_variables.tsv.
#include <list>
#include <set>
#include <vector>
#include <stddef.h>
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4ViewObject3D.h"
#include "cISTETerrainView.h"
#include "cRZAutoRefCount.h"
#include "cRZUnknown.h"
#include "SC4Rect.h"

class cIGZGDriver;
class cISC4City;
class cISC4LotManager;
class cISC4ZoneManager;
struct cRZRect;
class cS3DTextureBinding;
class cSTEOverlayManager;
class cSTESelectedTerrainArea;
class cSTESurfaceWater;
class cSTETerrain;
class cSTEWaterRipple;
class cSTEWaterWave;

// Draws rows of cells through a vertex buffer of the driver. All its data is static; the functions do not use the object.
class cSTEVertBufExtn
{
public:
	bool CreateBuffer();   // 0x0075C9F0, locks the buffer
	void ReleaseVertexBufferExtension();   // 0x0075CA90
	void SetIndexBuffer(unsigned short *indices, bool oneBlockPerRow);   // 0x0075CAB0
	void FlushBuffer();   // 0x0075CAD0
	void DrawPrimsIndexedUsingVertBuf(int32_t row, int32_t first, int32_t last);   // 0x0075CB50
	static cSTEVertBufExtn *GetVertexBufferExtension(cIGZGDriver *driver);   // 0x0075CD40
};

class cSTETerrainView3D : public cISC4ViewObject3D, public cRZUnknown, public cISTETerrainView, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	cSTETerrainView3D();   // 0x007567C0
	virtual ~cSTETerrainView3D();   // 0x00756980
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x00752730
	virtual uint32_t AddRef();   // 0x005BE3E0
	virtual uint32_t Release();   // 0x005BCB30

	// cISC4ViewObject3D
	virtual bool Update(SC4DrawContext *context);   // 0x0075BFD0
	virtual bool Pick(const cS3DVector3 &origin, const cS3DVector3 &direction, SC4DrawContext *context, float *hit);   // 0x00752700

	// cISTETerrainView
	virtual bool Pick(const cS3DVector3 &origin, const cS3DVector3 &direction, SC4DrawContext *context, float *hit, bool includeWater);   // 0x0075A230
	virtual bool MarkSelected(std::vector<SC4Point<int32_t> > &, int32_t, bool clearPreviousSelections);   // 0x00752660
	virtual bool MarkSelected(SC4Rect<int32_t> &, int32_t, bool clearPreviousSelections);   // 0x00752680
	virtual bool MarkSelected(const SC4Point<int32_t> &, int32_t, bool clearPreviousSelections);   // 0x007526A0
	virtual bool MarkSelected(const SC4Point<int32_t> &, const cGZPersistResourceKey &textureKey, uint8_t, bool,
		int32_t, uint8_t alpha, bool clearPreviousSelections);   // 0x007526C0
	virtual bool MarkSelected(const SC4Point<int32_t> &, const cGZPersistResourceKey &textureKey, uint8_t, bool,
		uint32_t, int32_t, bool clearPreviousSelections);   // 0x007526E0
	virtual void ClearCurrentSelections();   // 0x00751ED0
	virtual bool SetAutomaticCellCursorUpdateStatus(bool update);   // 0x00752860
	virtual bool IsWaterGlareEnabled() const;   // 0x007568E0
	virtual void SetWaterGlareStatus(bool enabled);   // 0x00756080
	virtual void SetLightingUpdateRect(const SC4Rect<int32_t> *area);   // 0x00755F30
	virtual void DrawTerrainQuad(SC4DrawContext *context, uint32_t x, uint32_t z);   // 0x00752870
	virtual void DrawTexturedTerrainQuad(SC4DrawContext *context, uint32_t x, uint32_t z,
		cS3DVector2 *textureCoordinates, float opacity, bool force);   // 0x00752940
	virtual void LevelCell(int32_t x, int32_t z, float height);   // 0x00759750
	virtual void RemoveCellLevelling(int32_t x, int32_t z);   // 0x00758620
	virtual cISTEOverlayManager *GetOverlayManager(int32_t index) const;   // 0x007558A0
	virtual bool HandleCheatCommand(cRZCmdLine &command);   // 0x0075A770
	virtual bool GetDisplayGridFlag() const;   // 0x00752AE0
	virtual void SetDisplayGridFlag(bool display);   // 0x00755E80

	// cIGZMessageTarget2
	virtual bool DoMessage(cIGZMessage2 *message);   // 0x00757560

	// cIGZSerializable. Write() and GetGZCLSID() are const in the Mac build, but not in the interface header.
	virtual bool Write(cIGZOStream &stream);   // 0x00752CD0
	virtual bool Read(cIGZIStream &stream);   // 0x007527D0
	virtual uint32_t GetGZCLSID();   // 0x007523E0

	struct tCellSpan                                    // cells first to last of a row, our name
	{
		int32_t first, last;
	};
	struct tTextureSpans                                // the cells of a row that use a texture, 0x0075AA60, our name
	{
		unsigned long texture;
		std::list<tCellSpan> spans;
	};
	struct tRenderTexInfo                               // the visible cells of a row that use the texture to draw, 0x0075B010
	{
		int32_t row;
		std::list<tCellSpan> spans;
	};

	// The functions that a source here uses or defines. Names and arguments of the Mac build; those marked "our name" are not known from it.
	static bool StaticInit();   // 0x0075C0C0
	static void ChangeTerrainType(int32_t terrainType);   // 0x007574A0
	static void ReleaseLoadedTerrainTextures();   // 0x00756CA0
	static void SetUpTexturesForCurrentTerrainTypeAndZoom(int32_t zoom);   // 0x007571D0
	static void UpdateBorderHeight(int32_t side, int32_t index, float height, float waterHeight);   // 0x00755B60

	bool Init(cSTETerrain *terrain);   // 0x0075C420
	void Shutdown();   // 0x007560F0

	// what the view shows
	void ComputeDrawFrustumOptimizationInfo(SC4DrawContext *context);   // 0x00756750
	void ComputeDrawRectsForDrawFrustum(SC4DrawContext *context);   // 0x00752E80
	void ComputeDrawRectsForViewFrustum(SC4DrawContext *context);   // 0x00753210
	void ComputeMinimumVisibleHtAtDrawRows(SC4DrawContext *context, float *heights);   // 0x00751EE0
	void ComputeMinimumVisibleHtAtViewRows(SC4DrawContext *context, float *heights);   // 0x00751FF0
	void ComputeHeightBasedCullingInfoForDrawFrustum(SC4DrawContext *context);   // 0x007535A0
	void ComputeHeightBasedCullingInfoForViewFrustum(SC4DrawContext *context);   // 0x007539D0
	void GetDrawRows(int32_t *firstRow, int32_t *endRow, int32_t **firstColumns, int32_t **endColumns);   // 0x00752820, our name

	// changes of the terrain and the view
	void AssignTerrainAndWaterTextureCoordinates(SC4DrawContext *context);   // 0x00751C80
	void ChangeRotation(SC4DrawContext *context);   // 0x007566C0
	void ChangeZoomLevel(SC4DrawContext *context);   // 0x007574D0
	void LightBorderCliffs();   // 0x007558B0
	void MarkTextureSpanInfoDirty(int32_t firstRow, int32_t lastRow);   // 0x00755ED0
	void ComputeTextureSpansForRow(int32_t row);   // 0x0075ABA0
	void AddTextureSpan(std::list<tTextureSpans> &spansOfRow, unsigned long texture, int32_t first, int32_t last);   // 0x0075AA60, our name
	void AddCellSpan(tTextureSpans &textureSpans, const tCellSpan &span);   // 0x00758B10, our name, joins the span with those that it touches
	void ObtainHeightFieldInfo(const SC4Rect<int32_t> &area);   // 0x007569F0
	void ObtainWaterSurfaceInfo(const SC4Rect<int32_t> &area);   // 0x00756B00
	void SetColorOfWaterSurface();   // 0x00756D20
	void SetTriangleIndicesForCell(int32_t z, int32_t x);   // 0x00752AF0
	void SetTriangleIndicesForAllRows();   // 0x00755FB0
	void SetWaterColorUpdateRect(const SC4Rect<int32_t> *area);   // 0x00756000, our name: the same as SetLightingUpdateRect() for the color of the water
	void UpdateLevelCellsFromTerrain(int32_t row, int32_t first, int32_t end);   // 0x00756350
	void UpdateLevelCellLighting(int32_t row, int32_t first, int32_t end);   // 0x007564F0

	// drawing
	void DrawTerrainLayers(SC4DrawContext *context, cSTEVertBufExtn *vertexBuffer);   // 0x0075BEE0
	bool DrawTerrainSurface(SC4DrawContext *context, cSTEVertBufExtn *vertexBuffer);   // 0x0075BD10
	bool DrawTexturedTerrainSurface(SC4DrawContext *context, cSTEVertBufExtn *vertexBuffer);   // 0x0075BA90
	// The set is one of unsigned long: 0x0075B460 and 0x0075B790 call _M_erase() of that tree (0x0046F820).
	void GetNextTextureToDraw(std::vector<int32_t> &rows, int32_t &index, std::set<unsigned long> &drawnTextures,
		unsigned long &texture, std::vector<tRenderTexInfo> &infos);   // 0x0075B1D0
	bool AddVisibleSpans(int32_t row, const tTextureSpans &textureSpans, std::vector<tRenderTexInfo> &infos);   // 0x0075B010, our name
	void DrawTerrainSurfaceRows(SC4DrawContext *context, std::vector<int32_t> &rows);   // 0x0075B460
	void DrawTerrainSurfaceRowsWithVertBufExtension(SC4DrawContext *context, cSTEVertBufExtn *vertexBuffer, std::vector<int32_t> &rows);   // 0x0075B790
	bool DrawTextureLessTerrainSurface(SC4DrawContext *context);   // 0x00752100
	bool DrawTextureLessTerrainSurfaceWithVertBufExtension(cSTEVertBufExtn *vertexBuffer);   // 0x007521C0
	void DrawWaterLayers(SC4DrawContext *context, cSTEVertBufExtn *vertexBuffer);   // 0x007572A0
	bool DrawWaterSurface(SC4DrawContext *context, cSTEVertBufExtn *vertexBuffer);   // 0x00752240
	bool DrawWaterBox(SC4DrawContext *context);   // 0x007551C0
	bool DrawSideCliffs(SC4DrawContext *context);   // 0x00753E00
	bool DrawGrid(SC4DrawContext *context, cSTEVertBufExtn *vertexBuffer);   // 0x00757650
	bool DrawPlumbingInfo(SC4DrawContext *context);   // 0x00759A80

	// Parts of the mesh. The functions for the draw frustum read the fields from +0x8c on, those for the view frustum the ones from +0xbc on.
	void DrawTerrainMeshSubsetInDrawFrustum(cRZRect cells, SC4DrawContext *context);   // 0x007541C0
	void DrawTerrainMeshSubsetInViewFrustum(cRZRect cells, SC4DrawContext *context);   // 0x007543C0
	void DrawTerrainMeshSubsetWithVertBufExtensionInDrawFrustum(SC4DrawContext *context, cSTEVertBufExtn *vertexBuffer, cRZRect cells);   // 0x007545C0
	void DrawTerrainMeshSubsetWithVertBufExtensionInViewFrustum(SC4DrawContext *context, cSTEVertBufExtn *vertexBuffer, cRZRect cells);   // 0x00754910
	// Mac names; which is which follows from the rows that they go through. The lists of names give 0x00754F10 the other one, as a candidate only.
	void DrawMixedMeshSubsetInDrawFrustum(const cRZRect &cells, SC4DrawContext *context);   // 0x00754C60, goes through firstDrawRow
	void DrawMixedMeshSubsetInViewFrustum(const cRZRect &cells, SC4DrawContext *context);   // 0x00754F10, goes through firstViewRow
	bool DrawWaterSurfaceSubsetInDrawFrustum(cRZRect cells, SC4DrawContext *context);   // 0x00755560, our name: 0x00755700 with the other fields
	bool DrawWaterSurfaceSubsetInViewFrustum(cRZRect cells, SC4DrawContext *context);   // 0x00755700

	bool isInitialized;                                 // +0x18
	bool isDisplayGridFlagRead;                         // +0x19, Read() (0x007527D0) sets it, then Init() keeps the flag
	cISC4City *city;                                    // +0x1c, SL::spCity
	cSTETerrain *terrain;                               // +0x20
	cSTESurfaceWater *surfaceWater;                     // +0x24, SL::spSurfaceWater
	cISC4ZoneManager *zoneManager;                      // +0x28, from the city
	cISC4LotManager *lotManager;                        // +0x2c, from the city
	bool isCellCursorUpdated;                           // +0x30, Pick() (0x0075A230) selects the cell, 0x00752860
	bool isLightingUpdateRectEmpty;                     // +0x31, 0x00755F30, 0x0075BEE0
	SC4Rect<int32_t> lightingUpdateRect;                // +0x34
	float waterColorBlend;                              // +0x44, from the message 0xC9DA96EA, 0x00756D20
	bool isWaterColorUpdateRectEmpty;                   // +0x48, 0x00756000
	bool isWaterGlareEnabled;                           // +0x49
	SC4Rect<int32_t> waterColorUpdateRect;              // +0x4c, 0x00756000, 0x00756D20
	int32_t visibleEdges[2];                            // +0x5c, sides of the city that face the view: (6 - side) % 4 for those of GetVisibleEdges(), 0x00756750
	float maxHeight, minHeight;                         // +0x64, MaxHeight() and MinHeight() of the terrain, 0x0075BFD0
	cSTESelectedTerrainArea *selectedArea;              // +0x6c
	cSTEWaterRipple *waterRipple;                       // +0x70
	cSTEWaterWave *waterWave;                           // +0x74
	cRZAutoRefCount<cSTEOverlayManager> overlayManagers[4];   // +0x78, below and above the water, twice; 0x007558A0
	cRZAutoRefCount<cS3DTextureBinding> gridTexture;    // +0x88, 0x00757650

	// Rows of cells in the draw frustum (0x00752E80, 0x007535A0): all, those with terrain to draw, those with water. The last row is the end less one.
	int32_t firstDrawRow, endDrawRow, lastDrawRow;      // +0x8c
	int32_t firstTerrainDrawRow, endTerrainDrawRow, lastTerrainDrawRow;   // +0x98
	int32_t firstWaterDrawRow, endWaterDrawRow, lastWaterDrawRow;   // +0xa4
	int32_t firstDrawColumn, endDrawColumn;             // +0xb0, over all these rows
	bool isViewFrustumDirty;                            // +0xb8, 0x0075BEE0
	// The same for the view frustum (0x00753210, 0x007539D0).
	int32_t firstViewRow, endViewRow, lastViewRow;      // +0xbc
	int32_t firstTerrainViewRow, endTerrainViewRow, lastTerrainViewRow;   // +0xc8
	int32_t firstWaterViewRow, endWaterViewRow, lastWaterViewRow;   // +0xd4
	int32_t firstViewColumn, endViewColumn;             // +0xe0

private:
	struct CheckLayout;
};

struct cSTETerrainView3D::CheckLayout
{
	typedef char AtIsInitialized[offsetof(cSTETerrainView3D, isInitialized) == 0x18 ? 1 : -1];
	typedef char AtTerrain[offsetof(cSTETerrainView3D, terrain) == 0x20 ? 1 : -1];
	typedef char AtIsCellCursorUpdated[offsetof(cSTETerrainView3D, isCellCursorUpdated) == 0x30 ? 1 : -1];
	typedef char AtLightingUpdateRect[offsetof(cSTETerrainView3D, lightingUpdateRect) == 0x34 ? 1 : -1];
	typedef char AtWaterColorBlend[offsetof(cSTETerrainView3D, waterColorBlend) == 0x44 ? 1 : -1];
	typedef char AtWaterColorUpdateRect[offsetof(cSTETerrainView3D, waterColorUpdateRect) == 0x4c ? 1 : -1];
	typedef char AtVisibleEdges[offsetof(cSTETerrainView3D, visibleEdges) == 0x5c ? 1 : -1];
	typedef char AtSelectedArea[offsetof(cSTETerrainView3D, selectedArea) == 0x6c ? 1 : -1];
	typedef char AtOverlayManagers[offsetof(cSTETerrainView3D, overlayManagers) == 0x78 ? 1 : -1];
	typedef char AtFirstDrawRow[offsetof(cSTETerrainView3D, firstDrawRow) == 0x8c ? 1 : -1];
	typedef char AtIsViewFrustumDirty[offsetof(cSTETerrainView3D, isViewFrustumDirty) == 0xb8 ? 1 : -1];
	typedef char AtFirstViewRow[offsetof(cSTETerrainView3D, firstViewRow) == 0xbc ? 1 : -1];
	typedef char Size[sizeof(cSTETerrainView3D) == 0xe8 ? 1 : -1];
};

#endif
