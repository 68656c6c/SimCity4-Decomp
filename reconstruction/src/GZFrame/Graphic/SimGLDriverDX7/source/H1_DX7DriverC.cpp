#include "DX7Driver.h"

namespace nSGLDX7
{

#pragma code_seg(".text$00884EF0")
void cGDriver::Enable(uint32_t gdDriverState)
{
	switch (gdDriverState)
	{
	case 5:
		stagesDirty = true;
		stages[curStage].enabled = true;
		stages[curStage].dirty = true;
		return;
	case 3:
		devState->Prepare();
		dev->SetRenderState(kEnable[gdDriverState], 2);
		break;
	case 6:
		if (deviceCaps.vertexProcessingCaps & 4)
		{
			devState->Prepare();
			dev->SetRenderState(0x1C, 1);
		}
		break;
	default:
		devState->Prepare();
		dev->SetRenderState(kEnable[gdDriverState], 1);
	case 7:
		break;
	}
}

#pragma code_seg(".text$008850A0")
bool cGDriver::IsEnabled(uint32_t gdDriverState)
{
	if (notReady)
		return false;
	switch (gdDriverState)
	{
	case 3:
		dev->GetRenderState(0x16, &gdDriverState);
		return gdDriverState != 1 ? true : false;
	case 5:
		return (bool)stages[curStage].enabled;
	case 7:
		return true;
	}
	dev->GetRenderState(kEnable[gdDriverState], &gdDriverState);
	return gdDriverState == 1 ? true : false;
}

#pragma code_seg(".text$00885130")
void cGDriver::TexStageCombine(eGDTextureStageCombineParamType type, eGDTextureStageCombineModeParam param)
{
	if (!mode.supportsTextureEnvCombine)
	{
		lastError = 2;
		return;
	}
	sStage &s = stages[curStage];
	stagesDirty = true;
	s.dirty = 1;
	s.combineChanged = (uint32_t)-1;
	switch ((int)type)
	{
	case 0:
		s.rgbMode = (int)param;
		break;
	case 1:
		s.alphaMode = (int)param;
	}
}

#pragma code_seg(".text$00885190")
void cGDriver::TexStageCombine(eGDTextureStageCombineSourceParamType type, eGDTextureStageCombineSourceParam param)
{
	sStage &s = stages[curStage];
	stagesDirty = true;
	s.dirty = 1;
	s.combineChanged = (uint32_t)-1;
	switch ((int)type)
	{
	case 0:
		s.rgbSource[0] = (int)param;
		break;
	case 1:
		s.rgbSource[1] = (int)param;
		break;
	case 2:
		s.rgbSource[2] = (int)param;
		break;
	case 4:
		s.alphaSource[0] = (int)param;
		break;
	case 5:
		s.alphaSource[1] = (int)param;
		break;
	case 6:
		s.alphaSource[2] = (int)param;
	}
}

#pragma code_seg(".text$00885220")
void cGDriver::TexStageCombine(eGDTextureStageCombineOperandParamType type, eGDBlend param)
{
	if (!mode.supportsTextureEnvCombine)
	{
		lastError = 2;
		return;
	}
	sStage &s = stages[curStage];
	stagesDirty = true;
	s.dirty = 1;
	s.combineChanged = (uint32_t)-1;
	switch ((int)type)
	{
	case 0:
		s.rgbOperand[0] = (int)param;
		break;
	case 1:
		s.rgbOperand[1] = (int)param;
		break;
	case 2:
		s.rgbOperand[2] = (int)param;
		break;
	case 4:
		s.alphaOperand[0] = (int)param;
		break;
	case 5:
		s.alphaOperand[1] = (int)param;
		break;
	case 6:
		s.alphaOperand[2] = (int)param;
	}
}

#pragma code_seg(".text$008852D0")
void cGDriver::TexStageCombine(eGDTextureStageCombineScaleParamType type, eGDTextureStageCombineScaleParam param)
{
	if (!mode.supportsTextureEnvCombine)
	{
		lastError = 2;
		return;
	}
	sStage &s = stages[curStage];
	stagesDirty = true;
	s.dirty = 1;
	s.combineChanged = (uint32_t)-1;
	if ((int)type == 0)
		s.rgbScale = (int)param;
	else if ((int)type == 1)
		s.alphaScale = (int)param;
}

#pragma code_seg(".text$00884A70")
void cGDriver::SetCombiner(const cGDCombiner &combiner, uint32_t stage)
{
	uint32_t map[8] = { 2, 3, 4, 5, 4, 5, 4, 5 };
	devState->Prepare();
	sStage &s = stages[stage];
	s.texEnvParam = 4;
	s.dirty = 1;
	stagesDirty = true;
	if (combiner.rgbMode != 0xFF)
	{
		s.rgbMode = combiner.rgbMode;
		s.alphaMode = combiner.alphaMode;
		s.rgbSource[0] = combiner.rgbArgs[0].source;
		s.rgbSource[1] = combiner.rgbArgs[1].source;
		s.rgbSource[2] = combiner.rgbArgs[2].source;
		s.alphaSource[0] = combiner.alphaArgs[0].source;
		s.alphaSource[1] = combiner.alphaArgs[1].source;
		s.alphaSource[2] = combiner.alphaArgs[2].source;
		s.rgbOperand[0] = map[combiner.rgbArgs[0].operand];
		s.rgbOperand[1] = map[combiner.rgbArgs[1].operand];
		s.rgbOperand[2] = map[combiner.rgbArgs[2].operand];
		s.alphaOperand[0] = map[4 + combiner.alphaArgs[0].operand];
		s.alphaOperand[1] = map[4 + combiner.alphaArgs[1].operand];
		s.alphaOperand[2] = map[4 + combiner.alphaArgs[2].operand];
		s.rgbScale = combiner.rgbScale;
		s.alphaScale = combiner.alphaScale;
	}
}

#pragma code_seg(".text$00884990")
void cGDriver::TexParameter(uint32_t target, uint32_t paramType, int32_t param)
{
	uint32_t texture = stages[curStage].texture;
	if (flag130 && !texMgr->SetParameter(texture, paramType, param))
	{
		lastError = 1;
		return;
	}
	sStage &s = stages[curStage];
	switch (paramType)
	{
	case 0:
		if (s.wrapS == (uint32_t)param)
			return;
		s.wrapS = param;
		break;
	case 1:
		if (s.wrapT == (uint32_t)param)
			return;
		s.wrapT = param;
		break;
	case 2:
		if (s.minFilter == (uint32_t)param)
			return;
		s.minFilter = param;
		break;
	case 3:
		if (s.magFilter == (uint32_t)param)
			return;
		s.magFilter = param;
		break;
	}
	stagesDirty = true;
	s.dirty = 1;
}


}  // namespace nSGLDX7
#pragma code_seg()
