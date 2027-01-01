// cSTETerrain: applies every component of a terrain brush at one point of a stroke and extends the touched rectangle.
#include <math.h>
#include "sc4_asm.h"
#include "cRZRandom.h"
#include "cSTETerrain.h"
#include "cSTESurfaceWater.h"

#pragma intrinsic(atan2)

class cBrushImage_0074D730;
class cISTEBrushImage_0074D730
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual cBrushImage_0074D730 *GetImage();                    // +0x0c
};
// the functions of cSTESurfaceWater that are called here
class cSTEWater_0074D730
{
public:
	cSTETerrain::tBrushFunction Rain(int32_t cell, cSTETerrain::tBrushContext *context, SC4Rect<int32_t> *area, float strength);   // 0x0073EAB0
	void CreateSpring(int32_t cell);                                                              // 0x0073D4D0
};

struct tResourceKey_0074D730
{
	uint32_t type, group;
	int instance;
};
class cIGZPersistResourceManager_0074D730
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual bool GetResource(const tResourceKey_0074D730 *key, uint32_t interfaceID, void *object, uint32_t, void *);   // +0x0c
};
extern cIGZPersistResourceManager_0074D730 *gResourceManager_0074D730;    // 0x00B4BC40
extern cRZRandom gBrushRandom_0074D730;
extern float gInverseCellSize_0074D730;                          // 0x00B0D688, 1/16

enum { kWaterErosion = 6, kRain = 9, kSpring = 10 };      // the types of a brush component with a known meaning

#pragma code_seg(".text$0074D730")
void cSTETerrain::ApplyBrushComponents(tBrushDescription &brush, tBrushParameters &parameters)
{
	uint32_t x = (uint32_t)(gInverseCellSize_0074D730 * parameters.x);
	uint32_t z = (uint32_t)(gInverseCellSize_0074D730 * parameters.z);
	if (x >= vertexCountX || z >= vertexCountZ)
		return;

	SC4Rect<int32_t> area;
	tBrushContext context;
	area.left = x;
	area.top = z;
	area.right = x;
	area.bottom = z;
	context.x = parameters.x;
	context.z = parameters.z;
	context.previousX = parameters.previousX;
	context.previousZ = parameters.previousZ;
	context.field_0x1c = parameters.field_0x34;
	if (parameters.level >= 0)
		context.level = parameters.level;
	else
		context.level = zoom;

	if (brush.rotates)
	{
		if (gBrushRandom_0074D730.RandomUint32Uniform(5))
		{
			brush.angle += brush.angleStep;
			if (brush.angle >= 6.2831855f)
				brush.angle -= 6.2831855f;
		}
		else
		{
			brush.angle -= brush.angleStep;
			if (brush.angle < 0.0f)
				brush.angle += 6.2831855f;
		}
	}
	else
		brush.angle = 0;
	if (parameters.x != parameters.previousX || parameters.z != parameters.previousZ)
		brush.strokeAngle = (float)atan2(parameters.z - parameters.previousZ, parameters.x - parameters.previousX) + 1.5707963f;

	float radius = 0.0f;
	for (std::vector<tBrushComponent>::iterator component = brush.components.begin(), end = brush.components.end(); component != end; ++component)
	{
		context.component = component;
		if (component->imageID != 0 && component->image == 0)
		{
			tResourceKey_0074D730 key;
			key.type = 0x7ab50e44;
			key.group = 0x891b0e1a;
			key.instance = component->imageID;
			if (!gResourceManager_0074D730->GetResource(&key, 0x1ab50c3f, &component->image, 0, 0))
				return;
		}
		cBrushImage_0074D730 *image = context.component->image ? static_cast<cISTEBrushImage_0074D730 *>(context.component->image)->GetImage() : 0;
		float angle;
		if (context.component->followsStroke)
			angle = brush.strokeAngle;
		else
			angle = brush.angle;
		context.strength = context.component->strengths[context.level] * parameters.strength;
		radius = context.component->radii[context.level] * parameters.radius;
		context.parameters = &parameters;
		context.brush = &brush;
		switch (context.component->type)
		{
		case 2:
			if (context.strength > 1.0f)
				context.strength = 1.0f;
			break;
		case 1:
			InitFloraBrushInfo();
			break;
		}

		tBrushFunction function = 0;
		switch (context.component->type)
		{
		case 0:
			function = &cSTETerrain::BrushFnRaiseLower;
			break;
		case 1:
			if (floraCount > 0)
				function = &cSTETerrain::BrushFnFlora;
			break;
		case 2:
			function = &cSTETerrain::BrushFnSmoothen;
			break;
		case 3:
			function = &cSTETerrain::BrushFnPaint;
			break;
		case 4:
			function = &cSTETerrain::BrushFnPlaceEffect;
			break;
		case 5:
			function = &cSTETerrain::BrushFnLevel;
			break;
		case kWaterErosion:
			ApplyWaterErosionBrush(context, RoundToInt(gInverseCellSize_0074D730 * radius), area);
			break;
		case 7:
			function = &cSTETerrain::BrushFnVolcanoAsh;
			break;
		case 8:
			function = &cSTETerrain::BrushFnLakeBed;
			break;
		case kRain:
		{
			int32_t cell = GetVertIndex(x, z);
			function = reinterpret_cast<cSTEWater_0074D730 *>(surfaceWater)->Rain(cell, &context, &area, context.strength);
			break;
		}
		case kSpring:
			reinterpret_cast<cSTEWater_0074D730 *>(surfaceWater)->CreateSpring(GetVertIndex(x, z));
			break;
		}
		if (function)
		{
			if (image != 0)
				ApplyBrushAtLocation(reinterpret_cast<cS3DTextureBufferInfo *>(image), x, z, radius, angle, function, context, area);
			else
				ApplySquareBrush(x, z, radius, angle, function, 1, context, area);
		}

		switch (context.component->type)
		{
		case 7:
			AddAshZone(area);
			break;
		case 2:
			--area.top;
			--area.left;
			++area.right;
			++area.bottom;
			if (area.top < 0)
				area.top = 0;
			if (area.left < 0)
				area.left = 0;
			if (area.right > static_cast<int32_t>(cellCountX))
				area.right = cellCountX;
			if (area.bottom > static_cast<int32_t>(cellCountZ))
				area.bottom = cellCountZ;
			break;
		case 4:
			break;
		}
		parameters.touchedArea.left = parameters.touchedArea.left < area.left ? parameters.touchedArea.left : area.left;
		parameters.touchedArea.top = parameters.touchedArea.top < area.top ? parameters.touchedArea.top : area.top;
		parameters.touchedArea.right = parameters.touchedArea.right > area.right ? parameters.touchedArea.right : area.right;
		parameters.touchedArea.bottom = parameters.touchedArea.bottom > area.bottom ? parameters.touchedArea.bottom : area.bottom;
	}
}
#pragma code_seg()
