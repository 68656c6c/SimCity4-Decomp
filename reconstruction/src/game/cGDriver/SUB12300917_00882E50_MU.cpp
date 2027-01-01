#include "DX7Driver.h"

namespace nSGLDX7
{
extern const uint32_t kStencilOp[];      // 0x00AC450C

// codegen-only: GetStencilOp; without it cl gives the values other registers
inline uint32_t GetStencilOp(uint32_t gdStencilOp) { return kStencilOp[gdStencilOp]; }

#pragma code_seg(".text$00882E50")
void cGDriver::StencilOp(uint32_t fail, uint32_t zfail, uint32_t zpass)
{
	if (mode.supportsStencilBuffer)
	{
		devState->Prepare();
		CHECK(dev->SetRenderState(0x35, GetStencilOp(fail)));     // D3DRENDERSTATE_STENCILFAIL
		CHECK(dev->SetRenderState(0x36, GetStencilOp(zfail)));    // D3DRENDERSTATE_STENCILZFAIL
		CHECK(dev->SetRenderState(0x37, GetStencilOp(zpass)));    // D3DRENDERSTATE_STENCILPASS
	}
	else
		lastError = 3;
}
#pragma code_seg()
}  // namespace nSGLDX7
