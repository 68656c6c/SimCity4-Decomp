#include <vector>
#include "cRZString.h"
typedef unsigned int uint32_t;

struct tRuleFlag_007D10B0
{
	int id;
	bool value;
};

struct tRuleNumber_007D10B0
{
	uint32_t id;
	int value;
};

struct tRuleString_007D10B0
{
	int id;
	cRZString value;
};

class cIGZPropertyNames_007D10B0
{
public:
	virtual void vfn_0x00_007D10B0(); virtual void vfn_0x04_007D10B0(); virtual void vfn_0x08_007D10B0(); virtual void vfn_0x0C_007D10B0();
	virtual void vfn_0x10_007D10B0(); virtual void vfn_0x14_007D10B0();
	virtual bool vfn_0x18(int options);   // +0x18
};

// The settings a rule makes when it applies.
struct tRuleSettings_007D10B0
{
	void Apply(cIGZPropertyNames_007D10B0 *properties);   // 0x007CE1F0

	std::vector<tRuleFlag_007D10B0> flags;
	std::vector<tRuleNumber_007D10B0> field_0x0c;
	std::vector<tRuleNumber_007D10B0> field_0x18;
};

// A rule of the configuration file, as in 0x007D13C0.
struct tConfigRule_007D10B0
{
	std::string name;                         // +0x00
	int level;                                // +0x0c
	bool field_0x10;
	bool matchAny;                            // +0x11
	uint32_t field_0x14;
	uint32_t field_0x18;
	std::vector<tRuleString_007D10B0> field_0x1c;
	std::vector<tRuleString_007D10B0> field_0x28;
	std::vector<tRuleNumber_007D10B0> conditions;      // +0x34
	std::vector<tRuleNumber_007D10B0> field_0x40;
	tRuleSettings_007D10B0 settings;                   // +0x4c
	std::vector<tRuleNumber_007D10B0> options;         // +0x70
};

struct tOptionChoice_007D10B0
{
	std::vector<long> field_0x00;
	std::vector<unsigned long> field_0x0c;
	std::vector<uint32_t> field_0x18;
};

struct tOption_007D10B0
{
	tOption_007D10B0() : choice(0) {}

	int choice;
	std::vector<tOptionChoice_007D10B0> choices;
};

// The game's vector takes the fill value of resize() by reference, the build's by value.
template <class T> class cGameVector_007D10B0 : public std::vector<T>
{
public:
	void resize(size_t count, const T &value)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), value);
	}
};

class cRZTextFile_007D10B0
{
public:
	virtual void vfn_0x00_007D10B0(); virtual void vfn_0x04_007D10B0(); virtual void vfn_0x08_007D10B0(); virtual void vfn_0x0C_007D10B0();
	virtual bool IsOpen();                                    // +0x10
	bool WriteLine(const void *data, uint32_t byteCount);     // 0x009306DE
};

class cSC4ConfigRuleManager_007D10B0
{
public:
	virtual void vfn_0x00_007D10B0();
	void ApplyRules();
	bool MatchesAny_007D10B0(const tConfigRule_007D10B0 &rule);   // 0x007CEA80
	bool MatchesAll_007D10B0(const tConfigRule_007D10B0 &rule);   // 0x007CE900

	char pad_0x04[8];
	std::vector<tConfigRule_007D10B0> rules;        // +0x0c
	cGameVector_007D10B0<tOption_007D10B0> options;          // +0x18
	uint32_t flags;                        // +0x24
	char pad_0x28[0x18];
	cIGZPropertyNames_007D10B0 *properties;         // +0x40
	char pad_0x44[0x14];
	cRZString logLine;                     // +0x58
	cRZTextFile_007D10B0 logFile;                   // +0x6c
};

#pragma code_seg(".text$007D10B0")
void cSC4ConfigRuleManager_007D10B0::ApplyRules()
{
	std::vector<uint32_t> levels;
	if (logFile.IsOpen())
	{
		logLine.Sprintf("Rules");
		logFile.WriteLine(logLine.data(), logLine.size());
	}
	if (logFile.IsOpen())
	{
		logLine.Sprintf("-----");
		logFile.WriteLine(logLine.data(), logLine.size());
	}

	std::vector<tConfigRule_007D10B0>::iterator rule = rules.begin();
	std::vector<tConfigRule_007D10B0>::iterator last = rules.end();
	while (rule != last)
	{
		if (!levels.empty() && rule->level <= levels.back())
		{
			// skip the rules nested in the one that applied
			while (rule != last && rule->level >= levels.back())
				++rule;
			levels.pop_back();
		}
		else if (rule->matchAny ? MatchesAny_007D10B0(*rule) : MatchesAll_007D10B0(*rule))
		{
			if (logFile.IsOpen())
			{
				logLine.Sprintf("applying %s", rule->name.c_str());
				logFile.WriteLine(logLine.data(), logLine.size());
			}
			rule->settings.Apply(properties);
			for (uint32_t i = 0; i < rule->options.size(); ++i)
			{
				if (rule->options[i].id >= options.size())
					options.resize(rule->options[i].id + 1, tOption_007D10B0());
				options[rule->options[i].id].choice = rule->options[i].value;
				if (logFile.IsOpen())
				{
					logLine.Sprintf("  option %d = %d", rule->options[i].id, rule->options[i].value);
					logFile.WriteLine(logLine.data(), logLine.size());
				}
			}
			if (properties->vfn_0x18(0))
				flags &= ~1;
			if (!rule->field_0x10)
				levels.push_back(rule->level);
			++rule;
		}
		else
		{
			uint32_t level = rule->level;
			++rule;
			last = rules.end();
			while (rule != last && rule->level > level)
				++rule;
		}
		last = rules.end();
	}

	if (logFile.IsOpen())
	{
		logLine.Sprintf("");
		logFile.WriteLine(logLine.data(), logLine.size());
	}
}
#pragma code_seg()
// @place 007D07A0 ??$__destroy_aux@PAUtOption_007D10B0@@@_STL@@YAXPAUtOption_007D10B0@@0ABU__false_type@0@@Z
