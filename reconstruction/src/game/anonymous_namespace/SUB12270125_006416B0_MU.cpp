// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include <hash_map>
#include "cRZString.h"

unsigned long __cdecl RZHexToULong_0090FCEF_006416B0(const char *text);   // 0x0090FCEF

struct IntersectionRule_006416B0
{
	uint32_t id;
	char pad_0x4[0xe8];
	uint32_t previousId;     // +0xec
	uint32_t nextId;         // +0xf0
	uint32_t addPreviousId;  // +0xf4
	uint32_t addNextId;      // +0xf8
	IntersectionRule_006416B0();
	IntersectionRule_006416B0(const IntersectionRule_006416B0 &);
	~IntersectionRule_006416B0();
};

class RuleMap_006416B0 : public std::hash_map<unsigned long, IntersectionRule_006416B0>
{
public:
	IntersectionRule_006416B0 &Get(const unsigned long &id);   // 0x0062C2F0 (operator[])
};

struct OrderingContext_006416B0
{
	int field_0x0;
	RuleMap_006416B0 *rules;          // +0x4
	char pad_0x8[0x10];
	int firstId;             // +0x18
};

// The strings are function-local statics in the original. Their atexit destructors are already
// integrated on their own, so the objects, their guard word and the destructors are named here
// instead of letting cl emit other _$E copies (as in 00640320).
extern "C" int __cdecl atexit(void (__cdecl *function)());
extern uint32_t staticGuard_006416B0_006416B0;       // 0x00B466C8
extern cRZString rotationRing_006416B0_006416B0;     // 0x00B466B4
void __cdecl Destroy_00A7C290_006416B0();
extern cRZString addTypes_006416B0_006416B0;         // 0x00B466A0
void __cdecl Destroy_00A7C270_006416B0();
#define INIT_STATIC_STRING_006416B0(bit, string, text, destroy) \
	if (!(staticGuard_006416B0_006416B0 & bit)) \
	{ \
		staticGuard_006416B0_006416B0 |= bit; \
		string.cRZString::cRZString(text); \
		atexit(destroy); \
	}

#pragma code_seg(".text$006416B0")
// Handles one "key = value" entry of the "Ordering" section of the intersection rules.
void ReadIntersectionOrderingEntries_006416B0(const cRZString *key, const cRZString *value, void *data)
{
    OrderingContext_006416B0 *context = static_cast<OrderingContext_006416B0 *>(data);   // the callback's untyped argument
    INIT_STATIC_STRING_006416B0(0x1, rotationRing_006416B0_006416B0, "RotationRing", Destroy_00A7C290_006416B0)
    INIT_STATIC_STRING_006416B0(0x2, addTypes_006416B0_006416B0, "AddTypes", Destroy_00A7C270_006416B0)
    cRZString line(*value);
    if (key->IsEqual(&rotationRing_006416B0_006416B0, false))
    {
        IntersectionRule_006416B0 *first = 0;
        IntersectionRule_006416B0 *previous = 0;
        context->firstId = -1;
        for (;;)
        {
            cRZString token;
            bool more = line.SplitTokenDelimited(',', token);
            unsigned long id = RZHexToULong_0090FCEF_006416B0(token.c_str());
            if (context->firstId < 0)
            {
                context->firstId = id;
            }
            RuleMap_006416B0::iterator it = context->rules->find(id);
            if (it != context->rules->end())
            {
                IntersectionRule_006416B0 *rule = &it->second;
                if (previous)
                {
                    rule->previousId = previous->id;
                    rule->nextId = first->id;
                    previous->nextId = rule->id;
                    first->previousId = rule->id;
                }
                previous = rule;
                if (first == 0)
                {
                    first = rule;
                }
            }
            if (!more)
            {
                break;
            }
        }
    }
    else
    {
        if (key->IsEqual(&addTypes_006416B0_006416B0, false))
        {
            IntersectionRule_006416B0 *first = 0;
            IntersectionRule_006416B0 *previous = 0;
            int current = context->firstId;
            for (;;)
            {
                cRZString token;
                bool more = line.SplitTokenDelimited(',', token);
                unsigned long id = RZHexToULong_0090FCEF_006416B0(token.c_str());
                if (!first)
                {
                    context->firstId = id;
                }
                RuleMap_006416B0::iterator it = context->rules->find(id);
                if (it != context->rules->end())
                {
                    IntersectionRule_006416B0 *rule = &it->second;
                    if (previous)
                    {
                        rule->previousId = previous->id;
                        rule->nextId = first->id;
                        previous->nextId = rule->id;
                        first->previousId = rule->id;
                    }
                    if (!first)
                    {
                        first = rule;
                    }
                    previous = rule;
                    RuleMap_006416B0::iterator at = context->rules->find(current);
                    if (at != context->rules->end())
                    {
                        current = at->second.addNextId;
                        IntersectionRule_006416B0 &following = context->rules->Get(current);
                        rule->addPreviousId = at->second.id;
                        rule->addNextId = following.id;
                        at->second.addNextId = rule->id;
                        following.addPreviousId = rule->id;
                        current = at->second.nextId;
                    }
                }
                if (!more)
                {
                    break;
                }
            }
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
