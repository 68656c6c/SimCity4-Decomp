#ifndef SC4_CSC4POWERPOLEOCCUPANT_H
#define SC4_CSC4POWERPOLEOCCUPANT_H
// cSC4PowerPoleOccupant (0x124 bytes): a pole of a power line, with the wires to the poles it is connected to. cSC4PowerLineOccupant (0x58 bytes): the
// part of a power line in one cell between two poles. SC4000/SC4Networks/source/SC4PowerLineOccupant.cpp in the Mac builds holds both classes.
// Order of the virtual functions: class tables 0x00AA9EB0 (19 slots: 15 of cISC4PowerPoleOccupant and 4 of its own), 0x00AA9EA0 (cIGZMessageTarget2),
// 0x00AA9E18 (cSC4Occupant), 0x00AA9DFC (cIGZSerializable), 0x00AA9D98 and 0x00AA9D80 (cSCExemplarPropertyHolder), 0x00AA9D7C (cS3DModelInstanceBasic)
// and 0x00AA9D30 (cIS3DModelInstance).
// The names of the functions and of the types sVF_V3F_C4UB_T2F, tConnection and tLineInfo are those of the Mac builds and the interface headers. The names
// of the fields are ours. They are shown by the constructor 0x0064DB30, by Read() 0x0064EA00, and by the functions named beside them.
#include <stddef.h>
#include <list>
#include <vector>
#include "cIGZMessageTarget2.h"
#include "cISC4PowerLineOccupant.h"
#include "cISC4PowerPoleOccupant.h"
#include "cISC4VisualEffect.h"
#include "cRZAutoRefCount.h"
#include "cS3DModelInstanceBasic.h"
#include "cS3DTransform.h"
#include "cS3DVector3.h"
#include "cSC4Occupant.h"

class cISCResExemplar;
class SC4DrawContext;

// A vertex of the floor and the walls under the pole: position, four color bytes and texture coordinates (0x18 bytes). DrawPrims(6, 10, ...) in Draw().
struct sVF_V3F_C4UB_T2F
{
	float x, y, z;
	uint8_t blue, green, red, alpha;
	float u, v;
};

class cSC4PowerLineOccupant : public cISC4PowerLineOccupant, public cSC4Occupant
{
public:
	// 0x10 bytes, built by 0x00650840 and 0x00651560. 0x0064F5D0 copies one member by member.
	struct tLineInfo
	{
		uint32_t x, z;
		cSC4PowerLineOccupant *line;   // +0x08
		bool isPrimary;                // +0x0c
	};

	cSC4PowerLineOccupant();   // 0x0064A270

	static void *operator new(size_t size);   // 0x0064A2E0

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x00649350
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	// cISC4PowerLineOccupant
	virtual void GetConnectedPoles(cISC4PowerPoleOccupant *&first, cISC4PowerPoleOccupant *&second, bool &isPrimary);   // 0x00649290
	virtual void SetConnectedPoles(cISC4PowerPoleOccupant *first, cISC4PowerPoleOccupant *second, bool isPrimary);      // 0x006492D0
	virtual void GetCell(uint32_t &x, uint32_t &z);   // 0x00649330
	virtual bool IsPreview();                         // 0x00649390
	virtual void SetPreview(bool preview);            // 0x006493A0

	// cSC4Occupant
	virtual bool Shutdown();                                                        // 0x00649270
	virtual void SetPosition(const cS3DVector3 *position);                          // 0x0064A460
	virtual void GetBoundingBox(cS3DVector3 *minCorner, cS3DVector3 *maxCorner);    // 0x0064A4A0
	virtual bool Write(cIGZOStream &stream);                                        // 0x0064A310
	virtual bool Read(cIGZIStream &stream);                                         // 0x0064A3A0
	virtual uint32_t GetGZCLSID();                                                  // 0x00649260

	virtual ~cSC4PowerLineOccupant();

	cS3DVector3 position;                  // +0x38, SetPosition()
	uint32_t cellX, cellZ;                 // +0x44, GetCell()
	cISC4PowerPoleOccupant *poles[2];      // +0x4c, SetConnectedPoles(); each holds a reference
	bool isPrimary;                        // +0x54, SetConnectedPoles()
	bool preview;                          // +0x55, IsPreview()

private:
	struct CheckLayout;
};

struct cSC4PowerLineOccupant::CheckLayout
{
	typedef char AtPosition[offsetof(cSC4PowerLineOccupant, position) == 0x38 ? 1 : -1];
	typedef char AtPoles[offsetof(cSC4PowerLineOccupant, poles) == 0x4c ? 1 : -1];
	typedef char AtPreview[offsetof(cSC4PowerLineOccupant, preview) == 0x55 ? 1 : -1];
	typedef char Size[sizeof(cSC4PowerLineOccupant) == 0x58 ? 1 : -1];
	typedef char LineInfoSize[sizeof(tLineInfo) == 0x10 ? 1 : -1];
};

class cSC4PowerPoleOccupant : public cISC4PowerPoleOccupant, public cIGZMessageTarget2, public cSC4Occupant, public cS3DModelInstanceBasic
{
public:
	// What a pole knows of another one it is connected to (0x2c bytes). Both poles have one.
	struct tConnection
	{
		cSC4PowerPoleOccupant *pole;                          // +0x00, holds a reference: AddConnection(), RemoveConnection()
		std::list<cSC4PowerLineOccupant *> lineOccupants;     // +0x04, UpdateLineOccupants(); each holds a reference
		bool lineOccupantsInserted;                           // +0x08, InsertAllPowerLineOccupants() has put them into the occupant manager
		bool ownsWires;                                       // +0x09, this pole draws the wires; only one of the two does, see AddConnection()
		uint32_t cellX, cellZ;                                // +0x0c, of the other pole
		std::vector<std::vector<cS3DVector3> > wires;         // +0x14, the points of each wire
		std::vector<std::vector<cS3DVector3> > waterWires;    // +0x20, three points for each wire, only when a pole stands at water
	};

	cSC4PowerPoleOccupant();   // 0x0064DB30

	static void *operator new(size_t size);            // 0x006499D0
	static bool StaticInit();                          // 0x0064CC20
	static bool StaticShutdown(void *);                // 0x0064BD80, registered by StaticInit()
	static void InitPowerLineControlVariables();       // 0x0064A170

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x0064A030
	virtual uint32_t AddRef();    // 0x006491C0
	virtual uint32_t Release();   // 0x006491D0

	// cISC4PowerPoleOccupant
	virtual cISC4Occupant *AsOccupant();                                                            // 0x006C2040
	virtual int32_t GetNumberOfConnections();                                                       // 0x00649D80
	virtual bool GetWireCells(int32_t index, std::vector<SC4Point<uint32_t> > &cells);              // 0x0064BE50
	virtual void BreakAllConnectionsAtDestination(bool silent);                                     // 0x0064DAE0
	virtual cISC4PowerPoleOccupant *GetConnectionOccupant(int32_t index);                           // 0x006499B0
	virtual void GetCell(int32_t &x, int32_t &z) const;                                             // 0x00649210
	virtual void InsertAllPowerLineOccupants();                                                     // 0x0064A650
	virtual int64_t GetCostOfDemolition() const;                                                    // 0x0064DD60
	virtual bool GetDistressed();                                                                   // 0x00649230
	virtual void SetDistressed(bool distressed);                                                    // 0x0064AA40
	virtual bool IsPreview();                                                                       // 0x00649240
	virtual void SetPreview(bool preview);                                                          // 0x00649250

	// cIGZMessageTarget2
	virtual bool DoMessage(cIGZMessage2 *message);   // 0x0064A140

	// cSC4Occupant
	virtual bool Init();                                                             // 0x00649FA0
	virtual bool Shutdown();                                                         // 0x0064BC80
	virtual void GetPosition(cS3DVector3 *position);                                 // 0x00649DA0
	virtual void SetPosition(const cS3DVector3 *position);                           // 0x0064C540
	virtual void GetBoundingBox(cS3DVector3 *minCorner, cS3DVector3 *maxCorner);     // 0x00649A00
	virtual bool SetHighlight(uint32_t highlight, bool sendMessage);                 // 0x006491E0, leaves no result in the program
	virtual bool Write(cIGZOStream &stream);                                         // 0x0064B010, not const: see cSC4Occupant.h
	virtual bool Read(cIGZIStream &stream);                                          // 0x0064EA00
	virtual uint32_t GetGZCLSID();                                                   // 0x0064DD50
	virtual void SetResExemplar(cISCResExemplar *exemplar);                          // 0x0064D910, SetDefaultExemplar() in the Mac builds

	// cIS3DModelInstance
	virtual cIGZUnknown *GetOwner();                                                 // 0x00649190
	virtual void GetBounds(cS3DBoundingBox &box);                                    // 0x00649E50
	virtual void GetWorldBounds(cS3DBoundingBox &box);                               // 0x00649E60
	virtual void GetTransform(cS3DTransform &transform);                             // 0x00649E80
	virtual void SetTransform(const cS3DTransform &transform);                       // 0x00649F10
	virtual bool Pick(cSC4PickContext *context);                                     // 0x0064A870
	virtual int32_t Draw(SC4DrawContext *context, bool highlighted);                 // 0x0064C800
	virtual void GetSortValue(uint32_t &value) const;                                // 0x00649200

	virtual ~cSC4PowerPoleOccupant();   // 0x0064DFC0

	// slots 15 to 18 of the first table
	virtual bool Init(cISCResExemplar *exemplar, int32_t directions);                                           // 0x0064CE40
	virtual bool GetWireCellsToPole(cSC4PowerPoleOccupant *pole, std::vector<SC4Point<uint32_t> > &cells);      // 0x00649DD0, also named GetWireCells() in the Mac builds
	virtual void GetModelInstances(int32_t zoom, int32_t rotation, cIS3DModelInstance **models, int32_t capacity, int32_t &count);   // 0x00649D00
	virtual void ChangeZoomLevel(SC4DrawContext *context);                                                      // 0x0064C6C0

	void DrawConnection(cSC4PowerPoleOccupant *pole, bool draw);                                                // 0x00649910
	void InitConnectionPoints();                                                                                // 0x00649B30
	bool GetLineConnectionPoints(uint8_t direction, cS3DVector3 (&points)[4]);                                  // 0x00649BA0
	void DoOccupantInserted(cISC4Occupant *occupant);                                                           // 0x0064A0F0
	void RemoveConnection(tConnection &connection, bool silent);                                                // 0x0064A560
	void GetControlPoints(cS3DVector3 start, cS3DVector3 end, cS3DVector3 &first, cS3DVector3 &second, int32_t &pointCount);   // 0x0064A6C0
	void SetModelPosition();                                                                                    // 0x0064AC70
	bool LoadModel();                                                                                           // 0x0064AD90
	void UpdateLineOccupants(tConnection &connection, std::vector<cSC4PowerLineOccupant::tLineInfo> *lines);    // 0x0064B6E0
	void DrawPowerlines(SC4DrawContext *context);                                                               // 0x0064B750
	void CreateFloor();                                                                                         // 0x0064BFD0
	void AddWallQuad(uint32_t first, uint32_t second, std::vector<sVF_V3F_C4UB_T2F> &wall);                     // 0x0064C2C0
	void CreateWalls();                                                                                         // 0x0064C470
	void UpdateConnection(cSC4PowerPoleOccupant *pole);                                                         // 0x0064D510
	void RemoveConnection(cSC4PowerPoleOccupant *pole, bool silent);                                            // 0x0064DA00; without silent, message 0x99EF1145 goes out when this pole owns the wires (0x0064A5EF)
	void AddConnection(cSC4PowerPoleOccupant *pole, std::vector<cSC4PowerLineOccupant::tLineInfo> *lines);      // 0x0064E3E0

	cS3DTransform transform;                                   // +0x68, GetTransform()
	cS3DVector3 position;                                      // +0xa0, SetPosition()
	std::vector<tConnection> connections;                      // +0xac, AddConnection()
	uint32_t directions;                                       // +0xb8, one bit for each direction with a line; the second argument of Init()
	cRZAutoRefCount<cIS3DModelInstance> model;                 // +0xbc, LoadModel()
	int32_t rotation;                                          // +0xc0, of the view the model is made for, ChangeZoomLevel(); -1 before Init()
	int32_t zoom;                                              // +0xc4
	uint32_t cellX, cellZ;                                     // +0xc8, GetCell()
	bool cellBoundsChanged;                                    // +0xd0, GetBoundingBox() has to compute the next four again
	uint32_t minCellX, minCellZ, maxCellX, maxCellZ;           // +0xd4, the cells of this pole and of those it has wires to
	const cS3DVector3 *connectionPoints;                       // +0xe4, where the wires hang, four points for each direction, InitConnectionPoints()
	std::vector<sVF_V3F_C4UB_T2F> floorVertices;               // +0xe8, CreateFloor()
	std::vector<sVF_V3F_C4UB_T2F> walls[2];                    // +0xf4, CreateWalls(): the two that face the camera
	float baseHeight;                                          // +0x10c, the lowest corner of the cell, SetPosition()
	bool field_0x110;                                          // Read() reads it
	bool waitsForInsertion;                                    // +0x111, registered for message 0x99EF1142: Init(), DoOccupantInserted()
	uint8_t distressed;                                        // +0x112, GetDistressed() compares it with 0, so it is no bool
	cRZAutoRefCount<cISC4VisualEffect> distressEffect;         // +0x114, "powerpolezap", SetDistressed()
	bool preview;                                              // +0x118, IsPreview()

private:
	struct CheckLayout;
};

struct cSC4PowerPoleOccupant::CheckLayout
{
	typedef char AtTransform[offsetof(cSC4PowerPoleOccupant, transform) == 0x68 ? 1 : -1];
	typedef char AtPosition[offsetof(cSC4PowerPoleOccupant, position) == 0xa0 ? 1 : -1];
	typedef char AtModel[offsetof(cSC4PowerPoleOccupant, model) == 0xbc ? 1 : -1];
	typedef char AtConnectionPoints[offsetof(cSC4PowerPoleOccupant, connectionPoints) == 0xe4 ? 1 : -1];
	typedef char AtBaseHeight[offsetof(cSC4PowerPoleOccupant, baseHeight) == 0x10c ? 1 : -1];
	typedef char AtPreview[offsetof(cSC4PowerPoleOccupant, preview) == 0x118 ? 1 : -1];
	typedef char Size[sizeof(cSC4PowerPoleOccupant) == 0x124 ? 1 : -1];
	typedef char ConnectionSize[sizeof(tConnection) == 0x2c ? 1 : -1];
	typedef char VertexSize[sizeof(sVF_V3F_C4UB_T2F) == 0x18 ? 1 : -1];
};

#endif
