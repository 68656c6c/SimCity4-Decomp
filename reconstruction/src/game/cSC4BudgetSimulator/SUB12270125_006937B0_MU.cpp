#include "cSC4BudgetSimulator.h"
#include "cSCPropertyHelp.h"

// the element of a property array, or a default when the array is too short
template <class T> inline T ElementOr_006937B0(const std::vector<T> &values, unsigned int i, T defaultValue)
{
    return i < values.size() ? values[i] : defaultValue;
}

#pragma code_seg(".text$006937B0")
bool cSC4BudgetSimulator::GetBudgetItemInfo(cISCPropertyHolder *holder, std::vector<BudgetItem> &items)
{
    std::vector<uint32_t> departments;
    std::vector<uint32_t> lineItems;
    std::vector<uint32_t> purposes;
    std::vector<int64_t> costs;
    std::vector<float> percentages;
    if (!cSCPropertyHelp::GetPropertyValue(holder, 0xea54d283, departments))
        return false;
    cSCPropertyHelp::GetPropertyValue(holder, 0xea54d284, lineItems);
    cSCPropertyHelp::GetPropertyValue(holder, 0xea54d285, purposes);
    cSCPropertyHelp::GetPropertyValue(holder, 0xea54d286, costs);
    cSCPropertyHelp::GetPropertyValue(holder, 0xea54d287, percentages);
    int count = departments.size();
    if (count == 0)
        return false;
    items.clear();
    items.resize(count);
    for (int i = 0; i < count; ++i) {
        items[i].department = departments[i];
        items[i].lineItem = ElementOr_006937B0(lineItems, i, 0u);
        items[i].purpose = ElementOr_006937B0(purposes, i, 0u);
        items[i].cost = ElementOr_006937B0(costs, i, (int64_t)0);
        items[i].index = i;
        items[i].funding.SetPercent(ElementOr_006937B0(percentages, i, 100.0f));
    }
    return true;
}
#pragma code_seg()
