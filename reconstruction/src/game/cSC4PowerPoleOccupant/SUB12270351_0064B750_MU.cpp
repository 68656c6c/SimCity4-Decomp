// The wires between two poles as flat strips, then the water wires as squares.
#include <hash_map>
#include <vector>
#include <math.h>
#pragma intrinsic(sqrt)
#include "cS3DVector3.h"
#include "cS3DVector2.h"
#include "SC4DrawContext.h"
#include "cSC4PowerPoleOccupant.h"

extern const float DAT_00b0c0ac_0064B750;       // 1.0f, numerator of the normalisation
inline float Length(const cS3DVector2 &v) { return sqrtf(v.x * v.x + v.y * v.y); }
struct sTexturedVertex { float x, y, z, u, v; };
class cS3DTextureBinding
{
public:
	int *texture;   // +0x00, the number the driver has for the texture stands first
};
typedef std::hash_map<unsigned long, cS3DTextureBinding *> tTextureMap;
extern tTextureMap DAT_00b46784;                     // sTexResIdToInfoMap in the Mac builds, the textures by their instance
extern std::vector<float> DAT_00b46798_0064B750;     // sPowerLineWidthFactors, half the width of a wire for each zoom
#pragma code_seg(".text$0064B750")
void cSC4PowerPoleOccupant::DrawPowerlines(SC4DrawContext *context)
{
	if (DAT_00b46798_0064B750[zoom] <= 0.0f)
		return;
	sTexturedVertex vertices[4];
	for (std::vector<tConnection>::iterator connection = connections.begin(), lastConnection = connections.end();
		connection != lastConnection; ++connection)
	{
		if (!connection->ownsWires)
			continue;
		tTextureMap::iterator texture = DAT_00b46784.find(0xaa9da78e);
		context->SetTexture(*texture->second->texture, 0);
		for (std::vector<std::vector<cS3DVector3> >::iterator wire = connection->wires.begin(), lastWire = connection->wires.end(); wire != lastWire; ++wire)
		{
			int count = wire->size();
			for (int i = 0; i < count - 1; ++i)
			{
				cS3DVector3 start = (*wire)[i];
				cS3DVector3 end = (*wire)[i + 1];
				const float &width = DAT_00b46798_0064B750[zoom];
				cS3DVector2 delta(end.x - start.x, end.z - start.z);
				cS3DVector2 direction = delta * (DAT_00b0c0ac_0064B750 / Length(delta));
				cS3DVector2 normal(direction.y, -direction.x);
				vertices[0].x = start.x - normal.x * width;
				vertices[0].z = start.z - normal.y * width;
				vertices[0].y = start.y;
				vertices[1].x = normal.x * width + start.x;
				vertices[1].z = normal.y * width + start.z;
				vertices[1].y = start.y;
				vertices[2].x = normal.x * width + end.x;
				vertices[2].z = normal.y * width + end.z;
				vertices[2].y = end.y;
				vertices[3].x = end.x - normal.x * width;
				vertices[3].z = end.z - normal.y * width;
				vertices[3].y = end.y;
				vertices[0].v = 0.0f;
				vertices[1].v = 1.0f;
				vertices[2].v = 1.0f;
				vertices[3].v = 0.0f;
				vertices[0].u = 0.0f;
				vertices[1].u = 0.0f;
				vertices[3].u = vertices[2].u = Length(cS3DVector2(end.x - start.x, end.z - start.z)) * 0.125f;
				context->DrawPrims(6, 2, 4, vertices);
			}
		}
		if (!connection->waterWires.empty())
		{
			texture = DAT_00b46784.find(0xc9af0fcd);
			context->SetTexture(*texture->second->texture, 0);
			for (std::vector<std::vector<cS3DVector3> >::iterator wire = connection->waterWires.begin(), lastWire = connection->waterWires.end(); wire != lastWire; ++wire)
			{
				int count = wire->size() - 1;
				for (int i = 0; i < count; ++i)
				{
					cS3DVector3 center = (*wire)[i];
					const float &width = DAT_00b46798_0064B750[zoom];
					vertices[0].x = center.x - width * 4.0f;
					vertices[0].z = center.z - width * 4.0f;
					vertices[0].y = center.y;
					vertices[1].x = center.x - width * 4.0f;
					vertices[1].z = center.z + width * 4.0f;
					vertices[1].y = center.y;
					vertices[2].x = center.x + width * 4.0f;
					vertices[2].z = center.z + width * 4.0f;
					vertices[2].y = center.y;
					vertices[3].x = center.x + width * 4.0f;
					vertices[3].z = center.z - width * 4.0f;
					vertices[3].y = center.y;
					vertices[0].v = 0.0f;
					vertices[1].v = 1.0f;
					vertices[2].v = 1.0f;
					vertices[3].v = 0.0f;
					vertices[0].u = 0.0f;
					vertices[1].u = 0.0f;
					vertices[2].u = 1.0f;
					vertices[3].u = 1.0f;
					context->DrawPrims(6, 2, 4, vertices);
				}
			}
		}
	}
}
#pragma code_seg()
