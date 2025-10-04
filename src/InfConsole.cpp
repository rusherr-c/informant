#include "Source.hpp"
#include "Valve.hpp"
#include "imgui.h"
#include "InfConsole.h"
#include <algorithm>

struct ParsedCall
{
    std::string object;              
    std::string func;                
    std::vector<std::string> argv;   
    std::string args;
};

struct ParsedFunction
{
    std::string name;                
    std::vector<std::string> argv;    
    std::string args;
};

ParsedCall ParseObjectCall(const std::string& input)
{
    ParsedCall result;

    std::string str = input;
    str.erase(remove(str.begin(), str.end(), ' '), str.end());

    size_t arrow = str.find("->");
    if (arrow == std::string::npos)
        return result;

    result.object = str.substr(0, arrow);

    std::string funcPart = str.substr(arrow + 2);

    size_t open = funcPart.find('(');
    size_t close = funcPart.rfind(')');
    if (open == std::string::npos || close == std::string::npos || close <= open)
        return result;

    result.func = funcPart.substr(0, open); // "echo"
    std::string inside = funcPart.substr(open + 1, close - open - 1);


    size_t start = 0;
    while (true)
    {
        size_t pos = inside.find(',', start);
        std::string arg = (pos == std::string::npos) ? inside.substr(start) : inside.substr(start, pos - start);

        if (!arg.empty() && arg.front() == '"' && arg.back() == '"')
            arg = arg.substr(1, arg.size() - 2);

        if (!arg.empty())
            result.argv.push_back(arg);

        if (pos == std::string::npos) break;
        start = pos + 1;
    }

    std::string Args;
    for (auto& a : result.argv) Args += a + " ";
    result.args = Args;

    return result;
}

ParsedFunction ParseFunction(const std::string& input)
{
    ParsedFunction result;

    std::string str = input;
    str.erase(remove(str.begin(), str.end(), ' '), str.end());

    size_t open = str.find('(');
    size_t close = str.rfind(')');

    if (open == std::string::npos || close == std::string::npos || close <= open)
        return result;

    result.name = str.substr(0, open); 

    std::string inside = str.substr(open + 1, close - open - 1); 


    size_t start = 0;
    while (true)
    {
        size_t pos = inside.find(',', start);
        std::string arg = (pos == std::string::npos) ? inside.substr(start) : inside.substr(start, pos - start);

 
        if (!arg.empty() && arg.front() == '"' && arg.back() == '"')
            arg = arg.substr(1, arg.size() - 2);

        if (!arg.empty())
            result.argv.push_back(arg);

        if (pos == std::string::npos) break;
        start = pos + 1;
    }

    std::string Args;
    for (auto& a : result.argv) Args += a + " ";
    result.args = Args;

    return result;
}

CInfConsole::CInfConsole()
{
    ClearLog();
    InputBuf[0] = 0;
}


void CInfConsole::ClearLog()
{
    Items.clear();
}

void CInfConsole::AddLog(const char* fmt, ...)
{
    char buf[1024];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, IM_ARRAYSIZE(buf), fmt, args);
    buf[IM_ARRAYSIZE(buf) - 1] = 0;
    va_end(args);
    Items.push_back(std::string(buf));
}

void CInfConsole::Draw(const char* title, bool* p_open)
{
    ImGui::SetNextWindowPos(ImVec2(1000, 100), ImGuiCond_Appearing);
    ImGui::Begin(title, p_open);

    if (ImGui::SmallButton("Clear")) { ClearLog(); }
    ImGui::SameLine();

    ImGui::BeginChild("ScrollingRegion", ImVec2(0, -ImGui::GetFrameHeightWithSpacing()), false, ImGuiWindowFlags_HorizontalScrollbar);
    for (auto& item : Items)
        ImGui::TextUnformatted(item.c_str());
    if (AutoScroll && ImGui::GetScrollY() >= ImGui::GetScrollMaxY())
        ImGui::SetScrollHereY(1.0f);
    ImGui::EndChild();

    ImGui::Separator();

    if (ImGui::InputText("Input", InputBuf, IM_ARRAYSIZE(InputBuf),
        ImGuiInputTextFlags_EnterReturnsTrue))
    {
        char* s = InputBuf;
        if (s[0])
            ExecCommand(s);
        strcpy(InputBuf, "");
    }

    ImGui::End();
}

void CInfConsole::ExecCommand(const char* command_line)
{
    AddLog("");
    AddLog("# %s", command_line);

    ParsedCall call = ParseObjectCall(command_line);
    ParsedFunction function = ParseFunction(command_line);

    if (function.name == "clear")
    {
        ClearLog();
        return;
    }
    if (call.object == "engine") {
        if (call.func == "clientCmd")
            Source::m_pEngine->ExecuteClientCmd(call.args.c_str());

        if (call.func == "setViewAngles") {
            auto x = atoi(call.argv[1].c_str());
            auto y = atoi(call.argv[2].c_str());
            auto z = 0;
            Source::m_pEngine->SetViewAngles(Vector3(x, y, z));
        }
            
    }
    return;
}