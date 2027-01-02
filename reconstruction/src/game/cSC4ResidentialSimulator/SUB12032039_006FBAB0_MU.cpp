#include <vector>
#include "cGZPersistResourceKey.h"
#include "SC4Point.h"
#include "cIGZPersistResource.h"
#include "cIGZPersistResourceManager.h"
#include "cSCPropertyHelp.h"
#include "cSC4ResidentialSimulator.h"
#include "SC4MessageIDs.h"

typedef std::vector<SC4Point<float> > tCurvePoints;
extern cIGZPersistResourceManager* gResMgr006FBAB0_006FBAB0;
#pragma code_seg(".text$006FBAB0")
void cSC4ResidentialSimulator::ReadSimulatorTunableValues()
{
    cIGZPersistResourceManager* manager = gResMgr006FBAB0_006FBAB0;
    cGZPersistResourceKey key;
    key.type = 0x6534284a;
    key.group = 0xe7e2c2db;
    key.instance = 0x69189c84;
    tCurvePoints efficiencyPoints;
    efficiencyPoints.push_back(SC4Point<float>(0.0f, 0.0f));
    efficiencyPoints.push_back(SC4Point<float>(100.0f, 100.0f));
    efficiencyPoints.push_back(SC4Point<float>(120.0f, 110.0f));
    tCurvePoints strikePoints;
    strikePoints.push_back(SC4Point<float>(0.0f, 20.0f));
    strikePoints.push_back(SC4Point<float>(100.0f, 100.0f));
    health.staffEfficiency.SetResponseCurveData(efficiencyPoints);
    health.strikeChance.SetResponseCurveData(strikePoints);
    health.equipmentEfficiency.SetResponseCurveData(strikePoints);
    health.strikeEfficiency.value = 0.2f;
    health.strikeLength = 10;
    health.minimumStaffGrade.value = 0.9f;
    health.defaultFunding.value = 0.6f;
    health.messageType = kSC4MessageHealthStrike;
    health.minimumFunding.value = 0.25f;
    health.maximumFunding.value = 1.2f;
    health.isOnStrike = false;
    health.strikeStart = 0;
    health.field_0x58 = 100.0f;
    education.staffEfficiency.SetResponseCurveData(efficiencyPoints);
    education.strikeChance.SetResponseCurveData(strikePoints);
    education.equipmentEfficiency.SetResponseCurveData(strikePoints);
    education.maximumFunding.value = 1.2f;
    education.strikeEfficiency.value = 0.2f;
    education.strikeLength = 10;
    education.minimumStaffGrade.value = 0.9f;
    education.defaultFunding.value = 0.6f;
    education.messageType = kSC4MessageSchoolStrike;
    education.minimumFunding.value = 0.25f;
    education.isOnStrike = false;
    education.strikeStart = 0;
    education.field_0x58 = 100.0f;
    for (int i = 0; i < 9; i++)
        curves[i].SetResponseCurveData(efficiencyPoints);
    cIGZPersistResource* exemplar;
    if (manager->GetResource(key, 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0))
    {
        cISCPropertyHolder* holder = reinterpret_cast<cISCPropertyHolder *>(exemplar->GetInstance());
        float f;
        if (cSCPropertyHelp::GetPropertyValue(holder, 0xe918946f, f))
            health.defaultFunding = f * 0.01f;
        health.staffEfficiency.SetResponseCurveData(key, 0x2918949e);
        health.equipmentEfficiency.SetResponseCurveData(key, 0xa53b2f9);
        std::vector<float> healthRange;
        if (cSCPropertyHelp::GetPropertyValue(holder, 0xa9189479, healthRange))
        {
            health.minimumFunding = healthRange[0] * 0.01f;
            health.maximumFunding = healthRange[1] * 0.01f;
        }
        if (cSCPropertyHelp::GetPropertyValue(holder, 0x89189482, f))
            health.strikeEfficiency = f * 0.01f;
        cSCPropertyHelp::GetPropertyValue(holder, 0x8918948b, health.strikeLength);
        cSCPropertyHelp::GetPropertyValue(holder, 0x89189495, health.minimumStaffGrade);
        health.strikeChance.SetResponseCurveData(key, 0x691894a4);
        if (cSCPropertyHelp::GetPropertyValue(holder, 0xc91894a8, f))
            education.defaultFunding = f * 0.01f;
        education.staffEfficiency.SetResponseCurveData(key, 0x691894c6);
        education.equipmentEfficiency.SetResponseCurveData(key, 0xea53b30f);
        std::vector<float> educationRange;
        if (cSCPropertyHelp::GetPropertyValue(holder, 0x891894ad, educationRange))
        {
            education.minimumFunding = educationRange[0] * 0.01f;
            education.maximumFunding = educationRange[1] * 0.01f;
        }
        if (cSCPropertyHelp::GetPropertyValue(holder, 0xe91894b3, f))
            education.strikeEfficiency = f * 0.01f;
        cSCPropertyHelp::GetPropertyValue(holder, 0xa91894bc, education.strikeLength);
        cSCPropertyHelp::GetPropertyValue(holder, 0x691894c0, education.minimumStaffGrade);
        education.strikeChance.SetResponseCurveData(key, 0xc91894cb);
        for (int j = 0; j < 9; j++)
            curves[j].SetResponseCurveData(key, 0xea540621 + j);
        studentsPerTeacher = 30;
        patientsPerDoctor = 30;
        cSCPropertyHelp::GetPropertyValue(holder, 0x8a891421, studentsPerTeacher);
        cSCPropertyHelp::GetPropertyValue(holder, 0x8a89142a, patientsPerDoctor);
        radiusScale = 1.1f;
        cSCPropertyHelp::GetPropertyValue(holder, 0x6a9f6edd, radiusScale);
        exemplar->Release();
        field_0x31c = 10.0f;
        field_0x320 = 10.0f;
        cSCPropertyHelp::GetPropertyValue(holder, 0x4aa84161, field_0x31c);
        cSCPropertyHelp::GetPropertyValue(holder, 0x2aa84164, field_0x320);
        cSCPropertyHelp::GetPropertyValue(holder, 0xec43826b, schoolTractCounts);
        cSCPropertyHelp::GetPropertyValue(holder, 0xac43826d, hospitalTractCounts);
    }
}
#pragma code_seg()
