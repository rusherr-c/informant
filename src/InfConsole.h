#include <vector>
#include <string>
#include <unordered_map>

// Console class
class CInfConsole {
public:
    CInfConsole();
    void Draw(const char* title, bool* p_open = nullptr);

private:
    void ClearLog();
    void AddLog(const char* fmt, ...);
    void ExecCommand(const char* command_line);

private:
    char InputBuf[256];
    std::vector<std::string> Items;
    bool AutoScroll = true;
};