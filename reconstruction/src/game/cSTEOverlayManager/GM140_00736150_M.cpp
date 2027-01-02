#include "cIS3DTextureBindingFactory.h"
#include "cSTEOverlayManager.h"

#pragma code_seg(".text$00736150")
uint32_t cSTEOverlayManager::AddDecal(const cGZPersistResourceKey &textureKey, const cS3DVector2 &position, float size, float turns)
{
	cS3DTextureBinding *texture = 0;
	textures->GetBinding(textureKey, &texture);
	uint32_t id = AddDecal(texture, position, size, turns);
	if (texture)
		texture->Release();
	return id;
}
#pragma code_seg()
