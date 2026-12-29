//@@block 00524660
struct cISC4CitySituationAdvice_0052BC50 {
	virtual void v0_0052BC50(); virtual void v1_0052BC50(); virtual void v2_0052BC50(); virtual void v3_0052BC50(); virtual void v4_0052BC50(); virtual void v5_0052BC50(); virtual void v6_0052BC50();
	virtual float GetSuccessDistance();   // +0x1c
	virtual void v8_0052BC50(); virtual void v9_0052BC50();
	virtual float GetSuccessTimeout();        // +0x28
	virtual void v11_0052BC50(); virtual void v12_0052BC50(); virtual void v13_0052BC50(); virtual void v14_0052BC50(); virtual void v15_0052BC50(); virtual void v16_0052BC50(); virtual void v17_0052BC50(); virtual void v18_0052BC50(); virtual void v19_0052BC50(); virtual void v20_0052BC50(); virtual void v21_0052BC50(); virtual void v22_0052BC50(); virtual void v23_0052BC50(); virtual void v24_0052BC50(); virtual void v25_0052BC50(); virtual void v26_0052BC50(); virtual void v27_0052BC50(); virtual void v28_0052BC50(); virtual void v29_0052BC50(); virtual void v30_0052BC50(); virtual void v31_0052BC50(); virtual void v32_0052BC50(); virtual void v33_0052BC50(); virtual void v34_0052BC50(); virtual void v35_0052BC50(); virtual void v36_0052BC50(); virtual void v37_0052BC50(); virtual void v38_0052BC50(); virtual void v39_0052BC50(); virtual void v40_0052BC50(); virtual void v41_0052BC50(); virtual void v42_0052BC50(); virtual void v43_0052BC50(); virtual void v44_0052BC50(); virtual void v45_0052BC50(); virtual void v46_0052BC50(); virtual void v47_0052BC50(); virtual void v48_0052BC50(); virtual void v49_0052BC50(); virtual void v50_0052BC50(); virtual void v51_0052BC50();
	virtual float GetActiveRadius();  // +0xd0
};
struct cSC4AdviceView_0052BC50 { void FlashIndicator(int indicator, int on, float period); };
struct G84F_00524660_00524660 {
	char pad_0x000[0x9f4];
	cISC4CitySituationAdvice_0052BC50 *situation;  // +0x9f4
	char pad_0x9f8[0xa2c - 0x9f8];
	cSC4AdviceView_0052BC50 *view;      // +0xa2c
	int indicator;                      // +0xa30
	char pad_0xa34[0xa48 - 0xa34];
	int status;                         // +0xa48
	char pad_0xa4c[0xa7c - 0xa4c];
	float timeAtTarget;                 // +0xa7c, milliseconds
	float M(float x);
	float GetDistanceToTarget(bool useOccupantPosition);   // 0x526A20
	bool ChooseNextTarget();
	void HandleStatusChanged(int newStatus);
	int CheckDistanceSuccess(float elapsed);
};
#pragma code_seg(".text$00524660")
float G84F_00524660_00524660::M(float x)
{
	float v = x * 0.004f;
	v = v * 0.3f + 0.2f;
	if (v < 0.2f) return 0.2f;
	if (v > 0.5f) return 0.5f;
	return v;
}
#pragma code_seg()
#pragma code_seg(".text$0052BC50")
int G84F_00524660_00524660::CheckDistanceSuccess(float elapsed)
{
	int newStatus = status;
	float distance = GetDistanceToTarget(false) - situation->GetActiveRadius();
	if (view)
	{
		if (indicator)
			view->FlashIndicator(indicator, 1, M(distance));
	}
	if (distance < situation->GetSuccessDistance())
	{
		timeAtTarget += elapsed;
		float seconds = timeAtTarget * 0.001f;
		if (situation->GetSuccessTimeout() <= seconds)
			newStatus = 1;
	}
	else
		timeAtTarget = 0;
	if (newStatus == 1 && ChooseNextTarget())
		newStatus = 3;
	HandleStatusChanged(newStatus);
	return newStatus;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/cSC4CitySituationManager/GM1584_00524660_MU.cpp
// merge-vas: 0052BC50
