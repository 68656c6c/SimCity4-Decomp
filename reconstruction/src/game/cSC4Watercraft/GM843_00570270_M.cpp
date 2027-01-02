#include "cISC4VisualEffect.h"
#include "cS3DTransform.h"
#include "cSC4Watercraft.h"

// GetBehavior() is declared with a pointer, but gives the number of the state.
#pragma code_seg(".text$00570270")
void cSC4Watercraft::DoCrashSequenceTick(float elapsed)
{
	if (OutOfBounds()) {
		PushState(kStateRemove, 0, -1.0f, false, 0, 0, 0);
		return;
	}
	cS3DTransform transform;
	switch (reinterpret_cast<int32_t>(GetBehavior())) {
	case kStateSinking: {
		crashTime = elapsed + crashTime;
		StopRegularEffects();
		cTimedValue *baseSpeed = &this->cSC4Automaton::speed;
		if (0.0f != baseSpeed->target) {
			baseSpeed->start = baseSpeed->GetCurrent();
			baseSpeed->target = 0;
			baseSpeed->duration = 0;
			baseSpeed->elapsed = 0;
		}
		if (showsCloud) {
			GetTransform(transform);
			if (cloudEffect && !cloudEffect->IsStarted()) {
				cloudEffect->SetSourceTransform(transform);
				cloudEffect->Start(0);
			}
			else
				cloudEffect->SetSourceTransform(transform);
		}
		GetTransform(transform);
		if (splashEffect && !splashEffect->IsStarted()) {
			splashEffect->SetSourceTransform(transform);
			splashEffect->Start(0);
		}
		Crash_SequenceSink();
		return;
	}
	case kStateRunAground: {
		crashTime = elapsed + crashTime;
		StopRegularEffects();
		cTimedValue *baseSpeed = &this->cSC4Automaton::speed;
		if (0.0f != baseSpeed->target) {
			baseSpeed->start = baseSpeed->GetCurrent();
			baseSpeed->target = 0;
			baseSpeed->duration = 0;
			baseSpeed->elapsed = 0;
		}
		GetTransform(transform);
		if (groundingEffect && !groundingEffect->IsStarted()) {
			groundingEffect->SetSourceTransform(transform);
			groundingEffect->Start(0);
			Crash_SequenceRunAground(elapsed);
			return;
		}
		groundingEffect->SetSourceTransform(transform);
		Crash_SequenceRunAground(elapsed);
	}
	}
}
#pragma code_seg()
