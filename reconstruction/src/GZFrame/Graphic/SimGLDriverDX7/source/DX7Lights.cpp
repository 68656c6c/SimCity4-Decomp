#include "DX7Driver.h"

namespace nSGLDX7
{

extern const float kViewMatrix[16];   // 0x00AC4618
int IsIdentityMatrix(const float *m);   // 0x00881970

#pragma function(memset)

#pragma code_seg(".text$00883EC0")
sLight7::sLight7()
{
	type = 1;
	diffuse[0] = 0.0f; diffuse[1] = 0.0f; diffuse[2] = 0.0f; diffuse[3] = 0.0f;
	specular[0] = 0.0f; specular[1] = 0.0f; specular[2] = 0.0f; specular[3] = 0.0f;
	ambient[0] = 0.0f; ambient[1] = 0.0f; ambient[2] = 0.0f; ambient[3] = 0.0f;
	position[0] = 0.0f; position[1] = 0.0f; position[2] = 0.0f;
	direction[0] = 0.0f;
	direction[1] = 0.0f;
	direction[2] = 10.0f;
	range = (float)sqrt(3.4028234663852886e38);
	falloff = 1.0f;
	attenuation[0] = 0.0f; attenuation[1] = 0.0f; attenuation[2] = 0.0f;
	theta = 0.78f;
	phi = 1.57f;
}

#pragma code_seg(".text$00886B90")
void cGDriver::LightColor(uint32_t light, uint32_t gdLightParam, const float *params)
{
	if (lights.size() <= light)
		lights.resize(light + 1, sLight7());
	sLight7 &l = lights[light];
	switch (gdLightParam)
	{
	case 0:
		l.ambient[0] = params[0]; l.ambient[1] = params[1]; l.ambient[2] = params[2]; l.ambient[3] = params[3];
		break;
	case 1:
		l.diffuse[0] = params[0]; l.diffuse[1] = params[1]; l.diffuse[2] = params[2]; l.diffuse[3] = params[3];
		break;
	case 2:
		l.specular[0] = params[0]; l.specular[1] = params[1]; l.specular[2] = params[2]; l.specular[3] = params[3];
		break;
	}
	CHECK(devState->Prepare());
	CHECK(dev->SetLight(light, &l));
}

#pragma code_seg(".text$00886CA0")
void cGDriver::LightColor(uint32_t light, const float *ambient, const float *diffuse, const float *specular)
{
	if (lights.size() <= light)
		lights.resize(light + 1, sLight7());
	sLight7 &l = lights[light];
	if (ambient)
	{
		l.ambient[0] = ambient[0]; l.ambient[1] = ambient[1]; l.ambient[2] = ambient[2]; l.ambient[3] = ambient[3];
	}
	if (diffuse)
	{
		l.diffuse[0] = diffuse[0]; l.diffuse[1] = diffuse[1]; l.diffuse[2] = diffuse[2]; l.diffuse[3] = diffuse[3];
	}
	if (specular)
	{
		l.specular[0] = specular[0]; l.specular[1] = specular[1]; l.specular[2] = specular[2]; l.specular[3] = specular[3];
	}
	CHECK(devState->Prepare());
	CHECK(dev->SetLight(light, &l));
}

#pragma code_seg(".text$00882AC0")
void cGDriver::LoadMatrix(const float *m)
{
	devState->Prepare();
	if (matrixMode == 0)
	{
		dev->SetTransform(1, m);
		dev->SetTransform(2, kViewMatrix);
	}
	else if (matrixMode == 1)
	{
		memcpy(matrix, m, sizeof(matrix));
		float p[16];
		memcpy(p, m, sizeof(p));
		D3DVIEWPORT7 vp;
		dev->GetViewport(&vp);
		float a = -0.5f / ((float)vp.width * 0.5f);
		float b = 0.5f / ((float)vp.height * 0.5f);
		p[0] += a * p[3];
		p[1] += b * p[3];
		p[2] = (p[2] + p[3]) * 0.5f;
		p[4] += a * p[7];
		p[5] += b * p[7];
		p[6] = (p[6] + p[7]) * 0.5f;
		p[8] += a * p[11];
		p[9] += b * p[11];
		p[10] = (p[10] + p[11]) * 0.5f;
		p[12] += a * p[15];
		p[13] += b * p[15];
		p[14] = (p[14] + p[15]) * 0.5f;
		p[8] = -p[8];
		p[9] = -p[9];
		p[10] = -p[10];
		p[11] = -p[11];
		dev->SetTransform(3, p);
	}
}

#pragma code_seg(".text$00883600")
void cGDriver::TexStageMatrix(const float *m, uint32_t a, uint32_t b, uint32_t gdTexMatFlags)
{
	CHECK(devState->Prepare());
	if (m && !IsIdentityMatrix(m))
	{
		uint8_t flags = (uint8_t)gdTexMatFlags;
		float t[16];
		memcpy(t, m, sizeof(t));
		if ((a == 3 && !(flags & 1)) || (a == 4 && (flags & 1)))
		{
			t[8] = -t[8]; t[9] = -t[9]; t[10] = -t[10]; t[11] = -t[11];
		}
		uint32_t value = b;
		if (flags & 2)
			value |= 0x100;
		dev->SetTextureStageState(curStage, 0x18, value);
		dev->SetTransform(curStage + 0x10, t);
	}
	else
		dev->SetTextureStageState(curStage, 0x18, 0);
}

}  // namespace nSGLDX7
#pragma code_seg()
