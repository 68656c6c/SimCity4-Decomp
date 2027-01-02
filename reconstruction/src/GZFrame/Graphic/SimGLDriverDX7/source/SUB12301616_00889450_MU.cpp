// nSGLDX7::cPrimitiveManager: draw user-memory primitives, used by 0x00889E00 for vertices too large
// to queue (names inferred; probably cPrimitiveManager::DrawPrimsImmediate in the Mac build). The vertices are normally
// interleaved in the layout of the vertex format; when the caller's stride differs from the format's
// own, the same block is described to Direct3D as strided data.
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;

namespace nSGLDX7
{
// DirectX 7 SDK: D3DDP_PTRSTRIDE, D3DDRAWPRIMITIVESTRIDEDDATA
struct D3DDP_PTRSTRIDE_00889450
{
	const void *data;
	uint32_t stride;
};
struct D3DDRAWPRIMITIVESTRIDEDDATA_00889450
{
	D3DDP_PTRSTRIDE_00889450 position;
	D3DDP_PTRSTRIDE_00889450 normal;
	D3DDP_PTRSTRIDE_00889450 diffuse;
	D3DDP_PTRSTRIDE_00889450 specular;
	D3DDP_PTRSTRIDE_00889450 textureCoords[8];
};

// Eight pairs of texture coordinates, one behind the other in every vertex.
__forceinline void SetTextureCoords_00889450(D3DDRAWPRIMITIVESTRIDEDDATA_00889450 &data, const float *element, uint32_t stride)
{
	for (int i = 0; i < 8; i++)
	{
		data.textureCoords[i].data = element + i * 2;
		data.textureCoords[i].stride = stride;
	}
}

enum { D3DFVF_DIFFUSE = 0x40 };

// IDirect3DDevice7, slots 25 to 30
class ID3DDev7_00889450 { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0;
    virtual void vfn_0x60() = 0;
	virtual long __stdcall DrawPrimitive(uint32_t type, uint32_t fvf, const void *vertices, uint32_t count, uint32_t flags) = 0;
	virtual long __stdcall DrawIndexedPrimitive(uint32_t type, uint32_t fvf, const void *vertices, uint32_t count, uint16_t *indices, uint32_t indexCount, uint32_t flags) = 0;
	virtual long __stdcall SetClipStatus(void *) = 0;
	virtual long __stdcall GetClipStatus(void *) = 0;
	virtual long __stdcall DrawPrimitiveStrided(uint32_t type, uint32_t fvf, D3DDRAWPRIMITIVESTRIDEDDATA_00889450 *data, uint32_t count, uint32_t flags) = 0;
	virtual long __stdcall DrawIndexedPrimitiveStrided(uint32_t type, uint32_t fvf, D3DDRAWPRIMITIVESTRIDEDDATA_00889450 *data, uint32_t count, uint16_t *indices, uint32_t indexCount, uint32_t flags) = 0;
};

class cPrimitiveManager_00889450
{
public:
	long DrawUserPrimitive(uint32_t fvf, uint32_t formatStride, uint32_t type, int stride, uint32_t count, const void *vertices, uint32_t indexCount, uint16_t *indices);
private:
	char pad_0x00[0x14];
	ID3DDev7_00889450 *dev;            // +0x14
};

#pragma code_seg(".text$00889450")
long cPrimitiveManager_00889450::DrawUserPrimitive(uint32_t fvf, uint32_t formatStride, uint32_t type, int stride, uint32_t count, const void *vertices, uint32_t indexCount, uint16_t *indices)
{
	if (stride != formatStride)
	{
		D3DDRAWPRIMITIVESTRIDEDDATA_00889450 data;
		data.position.data = vertices;
		data.position.stride = stride;
		const float *element = static_cast<const float *>(vertices) + 3;
		// set in both arms: the original stores the eight strides before the branch (0x0088947D), which cl does only with
		// the same stores in both of them
		if (fvf & D3DFVF_DIFFUSE)
		{
			data.diffuse.data = element++;
			data.diffuse.stride = stride;
			SetTextureCoords_00889450(data, element, stride);
		}
		else
			SetTextureCoords_00889450(data, element, stride);
		return indices ? dev->DrawIndexedPrimitiveStrided(type, fvf, &data, count, indices, indexCount, 0)
			: dev->DrawPrimitiveStrided(type, fvf, &data, count, 0);
	}
	return indices ? dev->DrawIndexedPrimitive(type, fvf, vertices, count, indices, indexCount, 0)
		: dev->DrawPrimitive(type, fvf, vertices, count, 0);
}
#pragma code_seg()
}  // namespace nSGLDX7
