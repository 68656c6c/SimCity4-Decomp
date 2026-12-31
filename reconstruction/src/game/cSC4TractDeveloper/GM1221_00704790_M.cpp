#pragma code_seg(".text$00704790")
typedef bool (*Cmp_704790)(unsigned int, unsigned int);
const unsigned int &Med_704790(const unsigned int &__a, const unsigned int &__b, const unsigned int &__c, Cmp_704790 __comp)
{
    if (__comp(__a, __b))
        if (__comp(__b, __c))
            return __b;
        else if (__comp(__a, __c))
            return __c;
        else
            return __a;
    else if (__comp(__a, __c))
        return __a;
    else if (__comp(__b, __c))
        return __c;
    else
        return __b;
}
#pragma code_seg()





