// cSC4EffectsManager::UpdateVisualEffect: drops the components of a visual effect that do not belong to the current level of
// detail and creates the ones that have come into it. __forceinline: without these marks cl leaves calls that the original expands.
#include "cSC4EffectsManager.h"

// The pointer is not 0. The other kinds of component go through 0x0058D8D0, which tests it.
inline void SetNewEffect(cRZAutoRefCount<cISC4ComponentEffect> &reference, cISC4ComponentEffect *effect)
{
	cISC4ComponentEffect *old = reference.p;
	if (effect != old)
	{
		effect->AddRef();
		reference.p = effect;
		if (old)
			old->Release();
	}
}
inline void ClearEffect(cRZAutoRefCount<cISC4ComponentEffect> &reference)
{
	cISC4ComponentEffect *old = reference.p;
	if (old)
	{
		reference.p = 0;
		old->Release();
	}
}
template <> cRZAutoRefCount<cISC4ComponentEffect> &cRZAutoRefCount<cISC4ComponentEffect>::operator=(cISC4ComponentEffect *effect);   // 0x0058D8D0

// The source keeps its own types for the product of two transforms: with the shared ones cl puts the float instructions of it in another order.
inline float Dot_00591730(const cS3DVector3 &a, const cS3DVector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

struct cS3DMatrix3_00591730
{
	cS3DVector3 rows[3];

	__forceinline cS3DMatrix3_00591730() {}
	__forceinline cS3DMatrix3_00591730(const cS3DMatrix3_00591730 &o) { rows[0] = o.rows[0]; rows[1] = o.rows[1]; rows[2] = o.rows[2]; }
	cS3DMatrix3_00591730 &operator=(const cS3DMatrix3_00591730 &o) { rows[0] = o.rows[0]; rows[1] = o.rows[1]; rows[2] = o.rows[2]; return *this; }
	__forceinline cS3DMatrix3_00591730(const cS3DVector3 &row0, const cS3DVector3 &row1, const cS3DVector3 &row2) { rows[0] = row0; rows[1] = row1; rows[2] = row2; }
};
__forceinline cS3DVector3 operator*(const cS3DMatrix3_00591730 &a, const cS3DVector3 &v)
{
	return cS3DVector3(Dot_00591730(a.rows[0], v),
		Dot_00591730(a.rows[1], v),
		Dot_00591730(a.rows[2], v));
}
__forceinline cS3DMatrix3_00591730 operator*(const cS3DMatrix3_00591730 &a, const cS3DMatrix3_00591730 &b)
{
	return cS3DMatrix3_00591730(
		cS3DVector3((a.rows[0].x * b.rows[0][0] + a.rows[0].y * b.rows[1][0] + a.rows[0].z * b.rows[2][0]),
			(a.rows[0].x * b.rows[0][1] + a.rows[0].y * b.rows[1][1] + a.rows[0].z * b.rows[2][1]),
			(a.rows[0].x * b.rows[0][2] + a.rows[0].y * b.rows[1][2] + a.rows[0].z * b.rows[2][2])),
		cS3DVector3((a.rows[1].x * b.rows[0][0] + a.rows[1].y * b.rows[1][0] + a.rows[1].z * b.rows[2][0]),
			(a.rows[1].x * b.rows[0][1] + a.rows[1].y * b.rows[1][1] + a.rows[1].z * b.rows[2][1]),
			(a.rows[1].x * b.rows[0][2] + a.rows[1].y * b.rows[1][2] + a.rows[1].z * b.rows[2][2])),
		cS3DVector3((a.rows[2].x * b.rows[0][0] + a.rows[2].y * b.rows[1][0] + a.rows[2].z * b.rows[2][0]),
			(a.rows[2].x * b.rows[0][1] + a.rows[2].y * b.rows[1][1] + a.rows[2].z * b.rows[2][1]),
			(a.rows[2].x * b.rows[0][2] + a.rows[2].y * b.rows[1][2] + a.rows[2].z * b.rows[2][2])));
}

struct cS3DTransform_00591730
{
	enum { kTranslated = 1, kScaled = 2, kRotated = 4 };

	unsigned char changeCount;
	unsigned char flags;                                        // 0 while it is the identity
	cS3DMatrix3_00591730 rotation;                                       // +0x04
	cS3DVector3 position;                                       // +0x28
	float scale;                                                // +0x34

	__forceinline cS3DTransform_00591730(const cS3DTransform_00591730 &o) { changeCount = 0; rotation = o.rotation; position = o.position; scale = o.scale; flags = o.flags; }
	__forceinline cS3DTransform_00591730 &operator=(const cS3DTransform_00591730 &o)
	{
		++changeCount;
		rotation = o.rotation;
		position = o.position;
		scale = o.scale;
		flags = o.flags;
		return *this;
	}
	__forceinline cS3DVector3 TransformPoint(const cS3DVector3 &point) const { return rotation * point * scale + position; }
	__forceinline void Multiply(const cS3DTransform_00591730 &o)
	{
		if (o.flags)
		{
			if (flags)
			{
				position = TransformPoint(o.position);
				rotation = rotation * o.rotation;
				scale *= o.scale;
				flags |= o.flags;
				++changeCount;
			}
			else
				*this = o;
		}
	}
};

__forceinline cS3DTransform_00591730 operator*(const cS3DTransform_00591730 &a, const cS3DTransform_00591730 &b)
{
	cS3DTransform_00591730 result(a);
	result.Multiply(b);
	return result;
}

// A cSC4VisualEffect::cComponentRec under the name that the @place line at the end has.
struct tComponent_00591730
{
	tComponent_00591730();                                                // 0x0058E3E0
	tComponent_00591730(const tComponent_00591730 &other);                // 0x0058E020
	tComponent_00591730 &operator=(const tComponent_00591730 &other);     // 0x0058DBA0
	operator cSC4VisualEffect::cComponentRec &() { return reinterpret_cast<cSC4VisualEffect::cComponentRec &>(*this); }
	cS3DTransform transform;
	cRZAutoRefCount<cISC4ComponentEffect> effect;                         // +0x38
	int description;                                                      // +0x3C
	uint32_t flags;                                                       // +0x40
};

inline std::vector<tComponent_00591730> &Components(cSC4VisualEffect *effect) { return reinterpret_cast<std::vector<tComponent_00591730> &>(effect->components); }

#pragma code_seg(push, ".text$00591730")
extern float DAT_00a81054_00591730;                               // 0.0f

// Visible here because the original clears chain only after it has read the component list: cl does that when it knows that the function does
// not keep the address of chain.
void cSC4EffectsManager::CreateComponentFromDescription(const cSC4EffectDescription::cDescriptionRec &description, cSC4VisualEffect::cComponentRec *component,
	cSC4ModelBasedParticlesEffect **chain)
{
	int type = description.type;
	if (type == 0)
	{
		cSC4ParticlesDescription *particlesDescription = particles[description.index];
		for (int i = 0; i < description.count; i++)
		{
			cSC4ModelBasedParticlesEffect *linked = 0;
			cSC4ParticlesEffect *created;
			if (particlesDescription->usesModel)
			{
				if (particlesDescription->field_0x1d8 == DAT_00a81054_00591730)
					created = linked = NewModelBasedParticlesEffect();
				else
					created = NewGeometrySourcedParticlesEffect();
			}
			else
				created = NewParticlesEffect();
			created->SetDescription(particlesDescription);
			if (i > 0)
			{
				float offset = (float)(int)(description.delay * i);
				created->SetFloatParams(0x101, &offset, 1);
			}
			if (linked && description.IsChained())
			{
				if (*chain)
				{
					(*chain)->SetChainSystem(linked);
					linked->SuppressEmission();
				}
				*chain = linked;
			}
			else
				*chain = 0;
			SetNewEffect(component->effect, created);
		}
	}
	else if (type == 0x10)
	{
		cSC4DynamicParticleDescription *dynamicDescription = dynamicParticles[description.index];
		cSC4DynamicParticleEffect *created = NewDynamicParticleEffect();
		created->SetDescription(dynamicDescription);
		SetNewEffect(component->effect, created);
	}
	else if (type == 1)
	{
		cSC4DecalDescription *decal = decals.begin() + description.index;
		cSC4DecalEffect *created = NewDecalEffect();
		created->SetDescription(*decal);
		component->effect = created;
	}
	else if (type == 2)
	{
		cSC4VisualEffect *created = NewVisualEffect();
		created->name = description.name;
		int index = FindEffectDesc(description.name);
		created->description = index;
		if (index >= 0)
			created->SetDescription(effects[index]);
		component->effect = created;
	}
	else if (type >= 3 && type <= 15)
	{
		int group = type - 3;
		if (description.index < 0)
			return;
		if ((unsigned int)description.index >= componentGroups[group].descriptions.size())
			return;
		component->effect = static_cast<cISC4ComponentEffect *>(componentGroups[group].descriptions[description.index]->Clone());
		component->flags |= cSC4VisualEffect::cComponentRec::kCreatedByDescription;
	}
	if (description.ignoreAtEnd)
		component->flags |= cSC4VisualEffect::cComponentRec::kIgnoreAtEnd;
	else
		component->flags &= ~cSC4VisualEffect::cComponentRec::kIgnoreAtEnd;
}
#pragma code_seg(pop)

#pragma code_seg(".text$005919D0")
void cSC4EffectsManager::UpdateVisualEffect(cSC4VisualEffect *effect, bool isNew)
{
	typedef cSC4EffectDescription::cDescriptionRec cDescriptionRec;
	if (!Components(effect).empty())
	{
		cSC4EffectDescription &description = effects[effect->description];
		unsigned int kept = 0;
		for (unsigned int i = 0; i < Components(effect).size(); ++i)
		{
			tComponent_00591730 &component = Components(effect)[i];
			if (component.description == -1)
			{
				if (i != kept)
					Components(effect)[kept] = component;
				++kept;
				continue;
			}
			cDescriptionRec &part = description.components[component.description];
			if (!reloading && part.ContainsLOD(lod))
			{
				if (lod != previousLOD)
					UpdateLODScale(part, &static_cast<cSC4VisualEffect::cComponentRec &>(component));
				if (i != kept)
					Components(effect)[kept] = component;
				++kept;
			}
			else
			{
				component.effect->Stop(1);
				ClearEffect(component.effect);
			}
		}
		Components(effect).erase(Components(effect).begin() + kept, Components(effect).end());
	}
	if (reloading)
	{
		if (!effect->name.empty())
			effect->description = FindEffectDesc(effect->name);
		else
			effect->description = FindEffectDesc(cEffectKey(effect->group, effect->instance));
	}
	if (effect->description >= 0)
	{
		cSC4EffectDescription &description = effects[effect->description];
		unsigned int lastGroup = 0;
		cSC4ModelBasedParticlesEffect *chain = 0;
		unsigned int roll;
		unsigned int sum;
		for (unsigned int i = 0; i < description.components.size(); ++i)
		{
			cDescriptionRec &part = description.components[i];
			bool visible = part.ContainsLOD(lod);
			bool wasVisible = part.ContainsLOD(previousLOD);
			if (part.index < 0)
				continue;
			if (!((!wasVisible && visible) || isNew || reloading))
				continue;
			if (part.group > 0)
			{
				if (part.group != lastGroup)
				{
					roll = random.RandomUint32Uniform(0x10000);
					sum = 0;
				}
				lastGroup = part.group;
				sum += part.probability;
				if (sum < roll)
					continue;
				roll = 0x10000;
			}
			else
				lastGroup = part.group;
			if (!visible)
				continue;
			Components(effect).push_back(tComponent_00591730());
			tComponent_00591730 &component = Components(effect).back();
			component.description = i;
			CreateComponentFromDescription(part, &static_cast<cSC4VisualEffect::cComponentRec &>(component), &chain);
			UpdateLODScale(part, &static_cast<cSC4VisualEffect::cComponentRec &>(component));
			component.transform = part.transform;
			component.effect->SetTransforms(reinterpret_cast<const cS3DTransform &>(reinterpret_cast<const cS3DTransform_00591730 &>(effect->transform_0xdc) * reinterpret_cast<const cS3DTransform_00591730 &>(part.transform)),
				effect->transform_0xa4);
			if (effect->started && !effect->stopping)
			{
				if (isNew)
					component.effect->Start(0);
				else
					component.effect->Start(1);
			}
		}
		if (!effect->params.empty())
			effect->ApplyParams();
	}
}
#pragma code_seg()
// @place 005905C0 ?_M_insert_overflow@?$vector@UtComponent_00591730@@V?$allocator@UtComponent_00591730@@@_STL@@@_STL@@IAEXPAUtComponent_00591730@@ABU3@ABU__false_type@2@I_N@Z
