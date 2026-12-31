#include <string>
#include "gzcom.h"
#include "cRZString.h"

extern "C" int __cdecl atoi(const char *s);
class cIGZIStream_0081EF00;
class cRZNetCommandGenerator_0081EF00 {
public:
    bool ReadLine_0081EF00(cIGZIStream_0081EF00 *in, cRZString &line, cRZString &buffer, uint32_t maxLength);   // 0x0081ED50
    void DecodeCommand_0081EF00(cRZString &line, cRZString *command);                                  // 0x0081EBD0
    bool ReadCommandInput(cIGZIStream_0081EF00 *in, cRZString *command, int *kind);
};
#pragma code_seg(".text$0081EF00")
bool cRZNetCommandGenerator_0081EF00::ReadCommandInput(cIGZIStream_0081EF00 *in, cRZString *command, int *kind)
{
    bool ok = false;
    command->clear();
    *kind = 0;
    cRZString line;
    cRZString buffer;
    uint32_t headerEnd = (uint32_t)-1;
    uint32_t contentLength = (uint32_t)-1;
    for (uint32_t i = 0; ReadLine_0081EF00(in, line, buffer, contentLength); i++)
    {
        if (i == 0)
        {
            if (line.find("POST") != 0 || line.find("HTTP/") == std::string::npos)
            {
                *kind = 1;
                *command = line;
                ok = true;
                break;
            }
            *kind = 2;
        }
        if (line.empty())
        {
            headerEnd = i + 1;
        }
        else if (i < headerEnd && line.Find("content-length: ", 0, false) == 0)
        {
            line.erase(0, line.find(' '));
            line.Trim();
            contentLength = atoi(line.c_str());
        }
        if (i == headerEnd)
        {
            DecodeCommand_0081EF00(line, command);
            ok = true;
            break;
        }
    }
    return ok;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
