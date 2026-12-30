#include <string.h>
#include <string>
#include <vector>
#include <hash_map>
#include "gzcom.h"
#include "cRZString.h"
#pragma intrinsic(strcmp)

class cIGZExceptionBase
{
public:
	cIGZExceptionBase(const cIGZExceptionBase &other);   // 0x00596740
	virtual const char *What() const;                    // 0x00517F70
};
namespace nSCRes
{
class cParseError : public cIGZExceptionBase             // vtable 0x00AA0328
{
public:
	cParseError(const char *format, ...);                // 0x0067A250
	cParseError(const cParseError &other);               // 0x0059BD70
	~cParseError();                                      // 0x005998C0
	int code;                                            // +0x04
	cRZString message;                                   // +0x08
};
}
using nSCRes::cParseError;

typedef std::vector<cRZString> tArguments;
struct NameHash { unsigned operator()(const char *s) const { unsigned h = 0; for (; *s; ++s) h = 5 * h + *s; return h; } };
struct NameEqual { bool operator()(const char *a, const char *b) const { return strcmp(a, b) == 0; } };
typedef std::hash_map<const char *, int, NameHash, NameEqual> NameMap;

struct cMacroDefinition                                             // names inferred
{
	char pad_0x00[0x14];
	tArguments parameters;                               // +0x14
	std::vector<tArguments> commands;                    // +0x20
	void SubstituteParams(cRZString &text, const tArguments &arguments);   // 0x00678000
};
class cCommandParser                                     // members up to +0x68: see 0x00679120
{
public:
	char pad_0x00[0x6c];
	NameMap definitionIds;                               // +0x6c
	std::vector<cMacroDefinition *> definitions;                    // +0x80
	void ParseCommandArguments(tArguments &arguments);   // 0x00679120
};
int SplitWords(tArguments &words, const cRZString &text);   // 0x0067B3B0
namespace nSCRes
{
class cCreateCommand                                     // vtable 0x00AAE994, slot 3
{
public:
	void Parse(tArguments &arguments, cCommandParser *parser);
};
}
#pragma code_seg(".text$00679650")
// create <name> <arguments>: runs the commands of a definition with its parameters replaced.
void nSCRes::cCreateCommand::Parse(tArguments &arguments, cCommandParser *parser)
{
	if (arguments.size() != 3)
		throw cParseError("wrong number of arguments");
	const cRZString &name = arguments[1];
	const cRZString &text = arguments[2];   // taken before the vector is set up (0x006796BF)
	tArguments values;
	SplitWords(values, text);
	if (parser->definitionIds.find(name.data()) != parser->definitionIds.end())
	{
		cMacroDefinition *macro = parser->definitions[parser->definitionIds[name.data()]];
		if (macro->parameters.size() != values.size())
			throw cParseError("Wrong number of arguments");
		unsigned i = 0;
		try
		{
			for (i = 0; i < macro->commands.size(); i++)
			{
				const tArguments &command = macro->commands[i];
				tArguments expanded(command.size());
				for (unsigned j = 0; j < command.size(); j++)
				{
					expanded[j] = command[j];
					macro->SubstituteParams(expanded[j], values);
				}
				parser->ParseCommandArguments(expanded);
			}
			return;
		}
		catch (const cParseError &error)
		{
			throw cParseError(cRZString().Sprintf("%s in definition %s:%d", error.What(), name.data(), i + 1).ToChar());
		}
	}
	throw cParseError("Unknown definition: '%s'", name.data());
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6
