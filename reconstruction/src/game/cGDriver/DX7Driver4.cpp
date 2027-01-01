#include "DX7Driver.h"

namespace nSGLDX7
{

uint32_t PackColor(float r, float g, float b, float a);                  // 0x00881AB0

// No result is set on purpose on either path: InitViewport returns none, and the other path leaves the 0 of lastError in eax.
#pragma warning(disable : 4716)
#pragma code_seg(".text$00881DF0")
bool cGDriver::Init()
{
	lastError = 0;
	if (!initialised)
	{
		initialised = true;
		curStage = 0;
		stageCount = 0;
		unknown12C = 7;
		mode.index = (uint32_t)-1;
		InitViewport();
	}
}

// The original returns no value on either path (ShutdownDriver returns none itself).
#pragma code_seg(".text$00881E40")
bool cGDriver::Shutdown()
{
	if (initialised)
	{
		initialised = false;
		ShutdownDriver();
	}
}

#pragma code_seg(".text$00881E80")
uint32_t cGDriver::Destroy()
{
	Shutdown();
	delete this;
	return 0;
}

#pragma code_seg(".text$008830A0")
void cGDriver::TexEnv(uint32_t target, uint32_t paramType, const float *params)
{
	devState->Prepare();
	IDirect3DDevice7 *d = dev;
	CHECK(d->SetRenderState(0x3C, PackColor(params[0], params[1], params[2], params[3])));
}

#pragma code_seg(".text$00883240")
void cGDriver::ColorMultiplier(float r, float g, float b)
{
	devState->Prepare();
	if (!lightingOn)
	{
		lightingOn = true;
		CHECK(dev->SetRenderState(0x89, 1));
	}
	material.ambient[0] = 1.0f;
	material.ambient[1] = 1.0f;
	material.ambient[2] = 1.0f;
	dev->SetMaterial(&material.diffuse[0]);
	IDirect3DDevice7 *d = dev;
	CHECK(d->SetRenderState(0x8B, PackColor(r, g, b, 1.0f)));
}

#pragma code_seg(".text$00883310")
void cGDriver::AlphaMultiplier(float a)
{
	devState->Prepare();
	if (!lightingOn)
	{
		lightingOn = true;
		CHECK(dev->SetRenderState(0x89, 1));
	}
	material.diffuse[3] = a;
	CHECK(dev->SetMaterial(&material.diffuse[0]));
	if (a < 1.0)
		dev->SetRenderState(0x91, 0);
	else if (vertexColorDiffuse)
		dev->SetRenderState(0x91, 1);
}

#pragma code_seg(".text$008833E0")
void cGDriver::EnableVertexColors(bool ambient, bool diffuse)
{
	devState->Prepare();
	vertexColorAmbient = ambient;
	vertexColorDiffuse = diffuse;
	dev->SetRenderState(0x8D, 1);
	dev->SetRenderState(0x93, ambient ? 1 : 0);
	dev->SetRenderState(0x91, diffuse ? 1 : 0);
}

#pragma code_seg(".text$00883F30")
void cGDriver::EnableLighting(bool enable)
{
	if (lightingOn != enable)
	{
		lightingOn = enable;
		CHECK(devState->Prepare());
		CHECK(dev->SetRenderState(0x89, enable));
	}
}

#pragma code_seg(".text$00883FA0")
void cGDriver::EnableLight(uint32_t light, bool enable)
{
	CHECK(devState->Prepare());
	CHECK(dev->LightEnable(light, enable));
}

#pragma code_seg(".text$008840D0")
void cGDriver::MaterialColor(uint32_t gdMaterialParam, const float *params)
{
	switch (gdMaterialParam)
	{
	case 0:
		material.ambient[0] = params[0];
		material.ambient[1] = params[1];
		material.ambient[2] = params[2];
		material.ambient[3] = params[3];
		break;
	case 1:
		material.diffuse[0] = params[0];
		material.diffuse[1] = params[1];
		material.diffuse[2] = params[2];
		material.diffuse[3] = params[3];
		break;
	case 2:
		material.specular[0] = params[0];
		material.specular[1] = params[1];
		material.specular[2] = params[2];
		material.specular[3] = params[3];
		break;
	case 3:
		material.emissive[0] = params[0];
		material.emissive[1] = params[1];
		material.emissive[2] = params[2];
		material.emissive[3] = params[3];
		break;
	case 4:
		material.power = params[0];
	}
	CHECK(devState->Prepare());
	CHECK(dev->SetMaterial(&material.diffuse[0]));
}

#pragma code_seg(".text$00884200")
void cGDriver::MaterialColor(const float *ambient, const float *diffuse, const float *specular, const float *emission, float shininess)
{
	if (ambient)
	{
		material.ambient[0] = ambient[0];
		material.ambient[1] = ambient[1];
		material.ambient[2] = ambient[2];
		material.ambient[3] = ambient[3];
	}
	if (diffuse)
	{
		material.diffuse[0] = diffuse[0];
		material.diffuse[1] = diffuse[1];
		material.diffuse[2] = diffuse[2];
		material.diffuse[3] = diffuse[3];
	}
	if (specular)
	{
		material.specular[0] = specular[0];
		material.specular[1] = specular[1];
		material.specular[2] = specular[2];
		material.specular[3] = specular[3];
	}
	if (emission)
	{
		material.emissive[0] = emission[0];
		material.emissive[1] = emission[1];
		material.emissive[2] = emission[2];
		material.emissive[3] = emission[3];
	}
	if (shininess >= 0.0f)
		material.power = shininess;
	CHECK(devState->Prepare());
	CHECK(dev->SetMaterial(&material.diffuse[0]));
}


}  // namespace nSGLDX7
#pragma code_seg()
