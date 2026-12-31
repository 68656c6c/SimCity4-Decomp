#include <string.h>
#include <string>
#include <vector>
#include "cIGZLua5Thread.h"
#include "cRZAutoRefCount.h"
#include "cIGZCommandParameterSet.h"
#include "cIGZCommandServer.h"
#include "cRZString.h"
#include "cRZVariant.h"

// The argument and result lists handed to the bound command.
struct sCommandEntry_008B5B70 { int commandId; cRZString name; char pad_0x18[0x14]; };
struct cGZLua5CommandGenerator_008B5B70
{
	char pad_0x00[0x10];
	cIGZLua5Thread *script;                            // +0x10
	std::vector<sCommandEntry_008B5B70> commands;       // +0x14
	char pad_0x20[0x18];
	cRZAutoRefCount<cIGZCommandParameterSet> arguments;   // +0x38
	cRZAutoRefCount<cIGZCommandParameterSet> results;     // +0x3c
	cRZAutoRefCount<cIGZCommandServer> server;          // +0x40
};
// Registered by 008B6A00, which passes the command index, this object and its script object as the three bound values.
// The script object is stored in the word in front of the interpreter state.
inline cIGZLua5Thread *GetScriptObject_008B5B70(lua_State *state) { return reinterpret_cast<cIGZLua5Thread **>(state)[-1]; }

#pragma code_seg(".text$008B5B70")
int CallBoundCommand_008B5B70(lua_State *state)
{
	cIGZLua5Thread *lua = GetScriptObject_008B5B70(state);
	cGZLua5CommandGenerator_008B5B70 *generator = static_cast<cGZLua5CommandGenerator_008B5B70 *>(lua->ToUserData(lua->GetUpValueIndex(2)));
	void *script = lua->ToUserData(lua->GetUpValueIndex(3));
	int resultCount = 0;
	if (generator && generator->server && script == generator->script)
	{
		int index = (int)lua->ToNumber(lua->GetUpValueIndex(1));
		if (index < (int)generator->commands.size() && index >= 0)
		{
			sCommandEntry_008B5B70 &command = generator->commands[index];
			generator->arguments->SetParameterCount(0);
			generator->results->SetParameterCount(0);
			int argumentCount = lua->GetTop();
			for (int i = 1; i <= argumentCount; ++i)
			{
				cRZVariant value;
				switch (lua->Type(i))
				{
				case cIGZLua5Thread::LuaTypeBoolean:
					value.SetValBool(lua->ToBoolean(i));
					break;
				case cIGZLua5Thread::LuaTypeNumber:
					value.SetValFloat64(lua->ToNumber(i));
					break;
				case cIGZLua5Thread::LuaTypeString:
					value.SetValString(cRZString(lua->ToString(i)));
					break;
				default:
					value.SetValFloat64(0.0);
					break;
				}
				generator->arguments->SetParameter(i - 1, reinterpret_cast<const cIGZVariant &>(value));
			}
			int commandResult = generator->server->ExecuteCommand(command.commandId, generator->arguments, generator->results);
			lua->PushNumber(commandResult);
			resultCount = 1;
			cRZString text;
			int key = generator->results->GetFirstParameterID();
			while (key != -1)
			{
				if (key != 0x2b999d2b)
				{
					cIGZVariant *result = generator->results->GetParameter(key);
					if (result)
					{
						switch (result->GetType())
						{
						case 1:
							lua->PushBoolean(result->GetValBool());
							++resultCount;
							break;
						case 2: case 3: case 4: case 5: case 6: case 7: case 8:
						case 9: case 10: case 11: case 12: case 13: case 14:
							lua->PushNumber(result->GetValFloat64());
							++resultCount;
							break;
						default:
							result->GetValString(text);
							lua->PushString(text.ToChar());
							++resultCount;
							break;
						}
					}
					else
					{
						lua->PushNil();
						++resultCount;
					}
				}
				key = generator->results->GetNextParameterID(key);
			}
		}
	}
	if (resultCount == 0)
	{
		lua->PushNumber(2.0);
		return 1;
	}
	return resultCount;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
