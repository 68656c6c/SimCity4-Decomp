// cS3DModelInstanceAnimated::SetZoomAndRotation: shows the model made for a zoom.
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cIS3DResModel.h"

extern cIGZPersistResourceManager *g_b43ca8;

class cS3DModelInstance_007FC0A0
{
public:
	void SetModelResource(cIS3DResModel *newModel);   // 0x00801C40

	char pad_0x00[0x04];
	char modelData[0x18];       // +0x04, a cS3DModelData: the parts and materials of one frame
	char pad_0x1c[0x28 - 0x1c];
	cIS3DResModel *model;       // +0x28
	char pad_0x2c[0x94 - 0x2c];
	uint16_t frame;             // +0x94
	char pad_0x96[0x98 - 0x96];
};

// Primary vtable 0x00ABD088. The callers pass what GetZoomAndRotation of the view gives them.
class cS3DModelInstanceAnimated_007FC0A0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual int SetZoomAndRotation(int zoom, int rotation);   // +0x20, 2: another model (also when it cannot be loaded), else 0

private:
	char pad_0x04[0x08 - 0x04];
	cS3DModelInstance_007FC0A0 modelInstance;   // +0x08
	char pad_0xa0[0xa8 - 0xa0];
	uint32_t *zoomInstances;                    // +0xa8, the instance ID of the model for each zoom, or null
	cGZPersistResourceKey key;                  // +0xac, the model in use
	uint8_t currentZoom;                        // +0xb8, 0xff in a new object (constructor 0x007FD870)
	uint8_t currentRotation;                    // +0xb9, the same; only stored here
};

#pragma code_seg(".text$007FC0A0")
int cS3DModelInstanceAnimated_007FC0A0::SetZoomAndRotation(int zoom, int rotation)
{
	currentRotation = static_cast<uint8_t>(rotation);
	if (zoomInstances && currentZoom != zoom)
	{
		currentZoom = static_cast<uint8_t>(zoom);
		if (key.instance != zoomInstances[zoom])
		{
			// The binary loads the manager (7FC0DE) before it stores the new instance (7FC0E6).
			cIGZPersistResourceManager *manager = g_b43ca8;
			key.instance = zoomInstances[zoom];
			cIS3DResModel *model;
			if (manager->GetResource(key, 0x9ad0e7e3, reinterpret_cast<void **>(&model), 0, 0))
			{
				model->GetModelFrame(modelInstance.frame, reinterpret_cast<cS3DModelData *>(modelInstance.modelData));
				modelInstance.SetModelResource(model);
				model->Release();
			}
			return 2;
		}
	}
	return 0;
}
#pragma code_seg()
