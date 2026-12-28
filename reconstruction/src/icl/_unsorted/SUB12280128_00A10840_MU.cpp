// flags: icl
// Origin: Gimex, the EA image library that is linked into the game.
#include <string.h>
extern void *__stdcall gx_Alloc_00A10840(unsigned bytes);   // 0x0090CD3D

struct ShapeEntry_00A10840 { char data[0x58]; };
struct ShapeGroup_00A10840 { int count; ShapeEntry_00A10840 entries[1]; };
struct GINSTANCE_00A10840 { int signature, size, frames, framenum; void *gstream; ShapeGroup_00A10840 *gref; };

#define SHAPE_INSTANCE_SIGNATURE 0x53485049

#pragma code_seg(".text$00A10840")
// Opens a shape file for writing: allocates an empty shape group with one entry per frame and the instance that refers to it.
// Returns 1 and stores the instance, or 0 when there is no memory.
int __stdcall gx_A10840_00A10840(GINSTANCE_00A10840 **out, void *stream, int, int frames)
{
	int ok = 0;
	unsigned bytes = frames * sizeof(ShapeEntry_00A10840) + 4;
	ShapeGroup_00A10840 *group = 0;
	GINSTANCE_00A10840 *instance;

	group = (ShapeGroup_00A10840 *)gx_Alloc_00A10840(bytes);
	if (group) {
		memset(group, 0, bytes);
		group->count = frames;
		instance = (GINSTANCE_00A10840 *)gx_Alloc_00A10840(sizeof(GINSTANCE_00A10840));
		if (instance) {
			memset(instance, 0, sizeof(GINSTANCE_00A10840));
			instance->frames = frames;
			instance->signature = SHAPE_INSTANCE_SIGNATURE;
			instance->size = sizeof(GINSTANCE_00A10840);
			instance->framenum = 0;
			instance->gstream = stream;
			instance->gref = group;
			*out = instance;
			ok = 1;
		}
	}
	return ok;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
