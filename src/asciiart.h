#pragma once
#include "Source.hpp"
#include "Valve.hpp"
#include <string>

namespace informant_ascii {
    std::string a1 = "  _____        __                                 _    __          _________ ______\n";
    std::string a2 = " |_   _|      / _|                               | |   \\ \\        / /__   __|  ____|\n";
    std::string a3 = "   | |  _ __ | |_ ___  _ __ _ __ ___   __ _ _ __ | |_   \\ \\  /\\  / /   | |  | |__   \n";
    std::string a4 = "   | | | '_ \\|  _/ _ \\| '__| '_ ` _ \\ / _` | '_ \\| __|   \\ \\/  \\/ /    | |  |  __|  \n";
    std::string a5 = "  _| |_| | | | || (_) | |  | | | | | | (_| | | | | |_   _ \\  /\\  /     | |  | |     \n";
    std::string a6 = " |_____|_| |_|_| \\___/|_|  |_| |_| |_|\\__,_|_| |_|\\__| (_) \\/  \\/      |_|  |_|     \n";
}

namespace informant_ascii {
    Color clr1 = Color(115, 0, 255, 255);
    Color clr2 = Color(166, 0, 255, 255);
}

namespace informant_ascii {
    inline void PrintArt() {
        Source::m_pGameConsole->ColorPrintf(clr1, a1.c_str());
        Source::m_pGameConsole->ColorPrintf(clr2, a2.c_str());
        Source::m_pGameConsole->ColorPrintf(clr1, a3.c_str());
        Source::m_pGameConsole->ColorPrintf(clr2, a4.c_str());
        Source::m_pGameConsole->ColorPrintf(clr1, a5.c_str());
        Source::m_pGameConsole->ColorPrintf(clr2, a6.c_str());
    }
}