#include "cS3DMatrix3.h"
#include "cS3DTransform.h"

// The transform of 005080C0 (integrated): a change counter and flags, rotation, position, scale.
void __stdcall ResetTransform_00801DC0(cS3DTransform *transform);

#pragma code_seg(".text$00801DC0")
void __stdcall ResetTransform_00801DC0(cS3DTransform *transform)
{
	transform->Reset();
}
#pragma code_seg()
