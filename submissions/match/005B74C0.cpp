class cTexture_005B74C0
{
public:
	void Cleanup();

	int *id;
};

class cITextureLoader_005B74C0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual bool Load(int name, cTexture_005B74C0 **texture);   // +0x14
};

class cIServiceManager_005B74C0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual int Create(unsigned int classId, unsigned int interfaceId, void **object);   // +0x14
};

cIServiceManager_005B74C0 *GetServiceManager_005B74C0();   // 0x008793EC

class cLoaderPtr_005B74C0
{
public:
	cLoaderPtr_005B74C0() : object(0) {}
	~cLoaderPtr_005B74C0();

	void **AsOut() { return (void **)&object; }
	operator bool() const { return object != 0; }
	cITextureLoader_005B74C0 *operator->() const { return object; }

private:
	cITextureLoader_005B74C0 *object;
};

class cTexturePtr_005B74C0
{
public:
	cTexture_005B74C0 **AsOut()
	{
		cTexture_005B74C0 *old = object;
		if (old)
		{
			object = 0;
			old->Cleanup();
		}
		return &object;
	}

	cTexture_005B74C0 *operator->() const { return object; }

private:
	cTexture_005B74C0 *object;
};

class cSC4ParticlesEffect_005B74C0
{
public:
	void SetTexture(int name);

private:
	char pad_0x00[0x68];
	int textureId;            // +0x68
	cTexturePtr_005B74C0 texture;    // +0x6c
};

#pragma code_seg(".text$005B74C0")
void cSC4ParticlesEffect_005B74C0::SetTexture(int name)
{
	textureId = 0;
	cLoaderPtr_005B74C0 loader;
	cIServiceManager_005B74C0 *manager = GetServiceManager_005B74C0();
	if (manager)
		manager->Create(0x1ac0e11a, 0xfac0e219, loader.AsOut());
	if (loader)
	{
		if (loader->Load(name, texture.AsOut()))
			textureId = *texture->id;
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4ParticlesEffect/PRM_005B74C0_M.cpp
// replaces-volatile: smart pointer locals
