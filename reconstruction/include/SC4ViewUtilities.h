#ifndef SC4_SC4VIEWUTILITIES_H
#define SC4_SC4VIEWUTILITIES_H
// SC4ViewUtilities: turns places in the world into places on the screen and back, 0x470 bytes (0x007C9B10 allocates it), no virtual functions.
// Names and arguments of the functions: the Mac build, unless the line says otherwise. Names of data members are ours.
// Ranges that are still marked unknown_ hold among others the clip planes and the volume of the drawn part; the source of 0x007F83F0 describes
// them. Layout: the constructor (0x007F6DF0), 0x007F83F0, which fills in most members from the camera control, and the
// functions named at a member.
#include <stddef.h>
#include "gzcom.h"
#include "cS3DVector2.h"
#include "cS3DVector3.h"

class cISC43DRender;

class SC4ViewUtilities
{
public:
	SC4ViewUtilities();   // 0x007F6DF0
	bool IsReady();   // 0x007F6610, the name is not certain
	float ViewportUnitsToWorldUnits(float units);   // 0x007F6690
	void GetZoomAndRotation(int32_t &zoom, int32_t &rotation);   // 0x007F66A0
	void ProjectPointToFixedViewCoordinates(float *point);   // 0x007F6710
	bool IsBoundingBoxInViewFrustum(const float *low, const float *high);   // 0x007F6770
	bool IsBoundingBoxInDrawFrustum(const float *low, const float *high);   // 0x007F6910
	static void GetRayIntersectionWithGroundPlane(const float *origin, const float *direction, float *point);   // 0x007F6AB0
	bool RayIntersectsGroundPlane(const float *origin, const float *direction, float *point);   // 0x007F6B50
	static float RoundDownToNearestBlockBoundary(float value, int32_t block);   // 0x007F6D70, the name is not certain
	static float RoundUpToNearestBlockBoundary(float value, int32_t block);   // 0x007F6DB0, the name is not certain
	void ClipWorldPositionToCityPosition(float *point);   // 0x007F7710
	void GetVisibleEdges(int32_t &first, int32_t &second);   // 0x007F7750
	void ProjectPointToViewCoordinates(float *point);   // 0x007F77D0
	void ProjectPointToViewportCoordinates(float *point);   // 0x007F7850
	void ProjectPointToViewportCoordinates2D(float *point);   // 0x007F78E0
	void UnProjectPointFromViewCoordinatesToWorldCoordinates(float *point);   // 0x007F7920
	void UnProjectPointFromViewportCoordinatesToWorldCoordinates(float *point);   // 0x007F79B0
	void ProjectBoundingBoxToViewportRectangle(const float *low, const float *high, int32_t *topLeft, int32_t *bottomRight);   // 0x007F7A40
	bool IsPointInViewFrustum(const float *point);   // 0x007F7E50
	void GetDrawFrustumGroundPlanePositions(float *a, float *b, float *c, float *d);   // 0x007F8290, the name is not certain; each gets two numbers, x and z
	bool ViewportPositionToRay(int32_t x, int32_t y, float *origin, float *direction);   // 0x007F9080
	bool GetViewportPointIntersectionWithGroundPlane(int32_t x, int32_t y, float *point);   // 0x007F9160
	void GetGroundPlaneVisibleAreaRectangle(float *, float *, float *low, float *high);   // 0x007F9B40, the first two are not known yet
	void BuildDrawFrustumDataFromViewportRect(const int32_t *topLeft, const int32_t *bottomRight);   // 0x007F9F50

	bool initialized;               // +0x00
	cISC43DRender *renderer;        // +0x04
	float magnification;            // +0x08, the zoom as a number that is not whole
	int32_t zoom;                   // +0x0C
	int32_t rotation;               // +0x10
	float yaw;                      // +0x14
	float pitch;                    // +0x18, 0x0046C8B0 divides heights by its cosine
	float rotationAngle;            // +0x1C
	float cityWidth;                // +0x20
	float cityDepth;                // +0x24
	int32_t viewportWidth;          // +0x28
	int32_t viewportHeight;         // +0x2C
	cS3DVector3 viewportSize;       // +0x30, width, height, 1
	cS3DVector3 position;           // +0x3C, of the camera
	cS3DVector3 target;             // +0x48, the point it looks at
	cS3DVector3 direction;          // +0x54
	cS3DVector3 right;              // +0x60
	cS3DVector3 up;                 // +0x6C
	char unknown_0x078[0x48];
	cS3DVector3 corners_0xC0[2];    // +0xC0, two of the eight corners of the visible space
	char unknown_0x0D8[0x24];
	cS3DVector3 corner_0xFC;        // +0xFC, another one
	float viewLeft;                 // +0x108
	float viewRight;
	float viewBottom;
	float viewTop;                  // +0x114
	float viewNear;                 // +0x118, added to the depth (0x007F7850)
	float viewFar;
	cS3DVector3 groundCorners[4];   // +0x120, where the edges of the view meet the ground
	float pixelSize;                // +0x150
	float pixelsPerUnit;            // +0x154, a length in the world times this is compared with a limit (0x00491230, 0x004902E0)
	char unknown_0x158[0x28];
	float lowerPlane[4];            // +0x180, lower side of the whole view: its normal, the up vector, then the distance (0x007F83F0)
	char unknown_0x190[0x98];
	bool drawsPart;                 // +0x228, only the next rectangle of the viewport is drawn
	int32_t drawLeft;               // +0x22C
	int32_t drawTop;
	int32_t drawRight;
	int32_t drawBottom;
	char unknown_0x23C[0xF8];
	float drawLowerPlane[4];        // +0x334, the same for the part that is drawn: 0x00751EE0 uses it as 0x00751FF0 the other
	char unknown_0x344[0x78];
	// +0x3BC, where the left and the right side of the view meet the ground: a place and a direction each (0x00753E00, 0x007551C0)
	cS3DVector2 leftEdgeStart, leftEdgeDelta;
	cS3DVector2 rightEdgeStart, rightEdgeDelta;
	cS3DVector3 terrainCentre;      // +0x3DC, of the terrain that the window shows (0x007C4910)
	float terrainRadius;            // +0x3E8
	float terrainMinX;              // +0x3EC
	float terrainMinZ;              // +0x3F0
	float terrainMaxX;              // +0x3F4
	float terrainMaxZ;              // +0x3F8
	char unknown_0x3FC[0x4C];
	float sinYaw;                   // +0x448, the turn about the y axis
	float cosYaw;
	float sinPitch;                 // +0x450, the turn about the x axis
	float cosPitch;
	float viewToViewportX;          // +0x458, scale of 0x007F7850
	float viewToViewportY;
	float viewToViewportZ;
	float viewportToViewX;          // +0x464, scale of 0x007F79B0
	float viewportToViewY;
	float viewportToViewZ;
};

struct SC4ViewUtilitiesLayout
{
	typedef char AtPosition[offsetof(SC4ViewUtilities, position) == 0x3C ? 1 : -1];
	typedef char AtViewLeft[offsetof(SC4ViewUtilities, viewLeft) == 0x108 ? 1 : -1];
	typedef char AtGroundCorners[offsetof(SC4ViewUtilities, groundCorners) == 0x120 ? 1 : -1];
	typedef char AtLowerPlane[offsetof(SC4ViewUtilities, lowerPlane) == 0x180 ? 1 : -1];
	typedef char AtDrawLowerPlane[offsetof(SC4ViewUtilities, drawLowerPlane) == 0x334 ? 1 : -1];
	typedef char AtDrawsPart[offsetof(SC4ViewUtilities, drawsPart) == 0x228 ? 1 : -1];
	typedef char AtLeftEdgeStart[offsetof(SC4ViewUtilities, leftEdgeStart) == 0x3BC ? 1 : -1];
	typedef char AtTerrainCentre[offsetof(SC4ViewUtilities, terrainCentre) == 0x3DC ? 1 : -1];
	typedef char AtSinYaw[offsetof(SC4ViewUtilities, sinYaw) == 0x448 ? 1 : -1];
	typedef char Size[sizeof(SC4ViewUtilities) == 0x470 ? 1 : -1];
};

#endif
