#include "cRZRect.h"
#include "cS3DTransform.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
extern float g_zero_b228e4_00546F30;         // 0x00B228E4
extern const float g_one_b0a028_00546F30;    // 0x00B0A028 (1.0f)
__forceinline void ClearPosition(cS3DTransform &transform)
{
	transform.position.x = transform.position.y = transform.position.z = 0.0f;
	transform.changeFlags &= ~cS3DTransform::kTranslated;
	transform.changeCount++;
}

__forceinline cS3DVector3 TransformDirection(const cS3DTransform &transform, const cS3DVector3 &v)
{
	return transform.rotation * v * transform.scale;
}
struct cISC4Occupant_00546F30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void GetBoundingCityCells(cRZRect *cells); };                     // +0x2c
struct cISC4Lot_00546F30 { V16 V16 V16 virtual cISC4Occupant_00546F30 *GetBuilding(); };                                          // +0xc0
struct cISC4Automaton_00546F30
{
	V4 V1 V1 V1
	virtual void GetPosition(cS3DVector3 *position);      // +0x1c
	V4
	virtual void GetTransform(cS3DTransform *transform);  // +0x30
	V1 V1
	virtual void GetOrientation(cS3DVector3 *direction);    // +0x3c
	V4 V4 V1 V1
	virtual int GetState();                               // +0x68
	V64 V16 V16 V4 V4 V4 V1 V1
	virtual cISC4Lot_00546F30 *GetLot();                           // +0x224
	V4 V1
	virtual const cS3DVector3 *GetTarget();               // +0x23c
};
struct cISTETerrain_00546F30 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual float GetAltitude(float x, float z); };   // +0x48
struct cISC4City_00546F30
{
	V16 V16 V4 V4
	virtual cISTETerrain_00546F30 *GetTerrain();                                     // +0xa0
	V16 V16 V16 V4 V1 V1
	virtual void PositionToCell(float x, float z, int &cellX, int &cellZ);  // +0x17c
};
struct cViewer_00546F30 { char pad_0x0[0x54]; cS3DVector3 direction; 	cViewer_00546F30() : direction(g_zero_b228e4_00546F30) {}
};
extern cISC4City_00546F30 *g_b43cec_00546F30;
extern cViewer_00546F30 *g_b43dd8_00546F30;
extern unsigned int g_a9ae80_00546F30[];
struct cSC4RiotPolice_00546F30
{
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void Remove_00546F30(int arg);                                                      // +0x34
	virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void MoveTo_00546F30(const cS3DVector3 *position, const cS3DVector3 *direction);  // +0x40
	virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
	virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
	virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
	virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
	virtual void SetOpacity_00546F30(float speed, float animSpeed);                             // +0x84
	char pad_0x4[0x270 - 4];
	cISC4Automaton_00546F30 *leader;     // +0x270
	int field_0x274;
	unsigned char kind;         // +0x278
	void AdjustPosition_00546F30(cS3DVector3 *position);                                      // 0x00547930
	void PostSound_00546F30(unsigned int id, void *source, unsigned int sound, int a, int b, int c);   // 0x00546D20
	void SetupRiotPolice();
};
#pragma code_seg(".text$00546F30")
void cSC4RiotPolice_00546F30::SetupRiotPolice()
{
	cISTETerrain_00546F30 *terrain = g_b43cec_00546F30->GetTerrain();
	if (terrain)
		terrain->AddRef();
	switch (leader->GetState())
	{
	case 5:
	{
		cS3DVector3 position(g_zero_b228e4_00546F30);
		cS3DVector3 direction(g_zero_b228e4_00546F30);
		cS3DVector3 target(g_zero_b228e4_00546F30);
		leader->GetPosition(&position);
		direction = cS3DVector3(*leader->GetTarget()) - position;
		float length = direction.Length();
		if (length < 1e-05f)
			direction *= g_one_b0a028_00546F30 / length;
		else
			leader->GetOrientation(&direction);
		target = position + direction * 8.0f;
		AdjustPosition_00546F30(&target);
		target.y = terrain->GetAltitude(target.x, target.z);
		MoveTo_00546F30(&target, &direction);
		PostSound_00546F30(0xaa0f3f75, leader ? (char *)leader + 4 : 0, g_a9ae80_00546F30[kind], 0, 0, 0);
		break;
	}
	case 1:
	{
		cS3DVector3 position(g_zero_b228e4_00546F30);
		cS3DVector3 target(g_zero_b228e4_00546F30);
		cS3DTransform transform;
		leader->GetPosition(&position);
		leader->GetTransform(&transform);
		ClearPosition(transform);
		transform.RotateY(1.5707964f);
		cS3DVector3 forward = TransformDirection(transform, cS3DVector3(0.0f, 0.0f, -1.0f));
		target = position + forward * 6.0f;
		cISC4Lot_00546F30 *lot = leader->GetLot();
		if (lot)
		{
			cRZRect cells;
			lot->GetBuilding()->GetBoundingCityCells(&cells);
			int cellX, cellZ;
			g_b43cec_00546F30->PositionToCell(target.x, target.z, cellX, cellZ);
			if (cellX < cells.left || cellX > cells.right || cellZ < cells.top || cellZ > cells.bottom)
				target = position + -forward * 6.0f;
			AdjustPosition_00546F30(&target);
			target.y = terrain->GetAltitude(target.x, target.z);
			cS3DVector3 facing = -g_b43dd8_00546F30->direction;
			MoveTo_00546F30(&target, &facing);
		}
		else
			Remove_00546F30(1);
		break;
	}
	}
	SetOpacity_00546F30(0.0f, 0.0f);
	SetOpacity_00546F30(1.0f, 1.0f);
	if (terrain)
		terrain->Release();
}
#pragma code_seg()
