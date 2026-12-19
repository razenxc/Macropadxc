/*
 * Macropadxc
 * Copyright (C) 2026 Macropadxc contributors
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "sv_utils.h"

#include <unistd.h>
#include <limits.h>
#include <cstdlib>
#include <algorithm>
#include <iostream>
#include <map>
#include <optional>
#include <spawn.h>
#include <sys/wait.h>
#include <cerrno>
#include <cctype>
#include <cstring>
#include <vector>
#include <linux/input-event-codes.h>

extern char** environ;

namespace SystemUtils
{
    void run(std::string cmd)
    {
        std::string finalCmd = cmd + " > /dev/null 2>&1 &";
        system(finalCmd.c_str());
    }
    
    void mediaPrevious()
    {
        run("playerctl previous");
    }

    void mediaPlayPause()
    {
        run("playerctl play-pause");
    }

    void mediaNext()
    {
        run("playerctl next");
    }

    void volumeUp()
    {
        run("pactl set-sink-volume @DEFAULT_SINK@ +5%");
    }

    void volumeDown()
    {
        run("pactl set-sink-volume @DEFAULT_SINK@ -5%");
    }

    void volumeMute()
    {
        run("pactl set-sink-mute @DEFAULT_SINK@ toggle");
    }

    void openUrl(const std::string& url)
    {
        std::string cmd = "xdg-open " + url;
        run(cmd.c_str());
    }

    void runApplication(const std::string& path)
    {
        if (path.empty()) return;
        std::string cmd = "\"" + path + "\" &";
        int ret = system(cmd.c_str());
        (void)ret;
    }

    struct KeyCode
    {
        unsigned int code;
        bool requiresShift = false;
    };

    std::optional<KeyCode> mapKeyToLinuxCode(std::string key)
    {
        key.erase(std::remove(key.begin(), key.end(), ' '), key.end());
        std::transform(key.begin(), key.end(), key.begin(), [](unsigned char c)
        {
            return static_cast<char>(std::toupper(c));
        });

        static const std::map<std::string, KeyCode> keyDictionary = {
            // System and modifiers
            {"ESC", {KEY_ESC}}, {"ESCAPE", {KEY_ESC}},
            {"CONTROL", {KEY_LEFTCTRL}}, {"CTRL", {KEY_LEFTCTRL}},
            {"LCTRL", {KEY_LEFTCTRL}}, {"RCTRL", {KEY_RIGHTCTRL}},
            {"SHIFT", {KEY_LEFTSHIFT}}, {"LSHIFT", {KEY_LEFTSHIFT}}, {"RSHIFT", {KEY_RIGHTSHIFT}},
            {"ALT", {KEY_LEFTALT}}, {"LALT", {KEY_LEFTALT}}, {"RALT", {KEY_RIGHTALT}},
            {"WIN", {KEY_LEFTMETA}}, {"SUPER", {KEY_LEFTMETA}}, {"META", {KEY_LEFTMETA}},
            {"RWIN", {KEY_RIGHTMETA}},
            {"ENTER", {KEY_ENTER}}, {"RETURN", {KEY_ENTER}}, {"TAB", {KEY_TAB}},
            {"SPACE", {KEY_SPACE}}, {"BACKSPACE", {KEY_BACKSPACE}},
            {"CAPSLOCK", {KEY_CAPSLOCK}}, {"APPS", {KEY_MENU}},

            // Navigation
            {"UP", {KEY_UP}}, {"DOWN", {KEY_DOWN}}, {"LEFT", {KEY_LEFT}}, {"RIGHT", {KEY_RIGHT}},
            {"INSERT", {KEY_INSERT}}, {"DELETE", {KEY_DELETE}}, {"DEL", {KEY_DELETE}},
            {"HOME", {KEY_HOME}}, {"END", {KEY_END}}, {"PAGEUP", {KEY_PAGEUP}}, {"PAGEDOWN", {KEY_PAGEDOWN}},
            {"PRINTSCREEN", {KEY_SYSRQ}}, {"PRTSC", {KEY_SYSRQ}},
            {"SCROLLLOCK", {KEY_SCROLLLOCK}}, {"PAUSE", {KEY_PAUSE}},

            // Function keys
            {"F1", {KEY_F1}}, {"F2", {KEY_F2}}, {"F3", {KEY_F3}}, {"F4", {KEY_F4}},
            {"F5", {KEY_F5}}, {"F6", {KEY_F6}}, {"F7", {KEY_F7}}, {"F8", {KEY_F8}},
            {"F9", {KEY_F9}}, {"F10", {KEY_F10}}, {"F11", {KEY_F11}}, {"F12", {KEY_F12}},
            {"F13", {KEY_F13}}, {"F14", {KEY_F14}}, {"F15", {KEY_F15}}, {"F16", {KEY_F16}},
            {"F17", {KEY_F17}}, {"F18", {KEY_F18}}, {"F19", {KEY_F19}}, {"F20", {KEY_F20}},
            {"F21", {KEY_F21}}, {"F22", {KEY_F22}}, {"F23", {KEY_F23}}, {"F24", {KEY_F24}},

            // Numpad
            {"NUM0", {KEY_KP0}}, {"NUM1", {KEY_KP1}}, {"NUM2", {KEY_KP2}}, {"NUM3", {KEY_KP3}},
            {"NUM4", {KEY_KP4}}, {"NUM5", {KEY_KP5}}, {"NUM6", {KEY_KP6}}, {"NUM7", {KEY_KP7}},
            {"NUM8", {KEY_KP8}}, {"NUM9", {KEY_KP9}},
            {"NUMMULTIPLY", {KEY_KPASTERISK}}, {"NUMADD", {KEY_KPPLUS}},
            {"NUMSUBTRACT", {KEY_KPMINUS}}, {"NUMDECIMAL", {KEY_KPDOT}},
            {"NUMDIVIDE", {KEY_KPSLASH}}, {"NUMLOCK", {KEY_NUMLOCK}},

            // Media keys
            {"VOLUP", {KEY_VOLUMEUP}}, {"VOLDOWN", {KEY_VOLUMEDOWN}}, {"MUTE", {KEY_MUTE}},
            {"PLAYPAUSE", {KEY_PLAYPAUSE}}, {"NEXTTRACK", {KEY_NEXTSONG}},
            {"PREVTRACK", {KEY_PREVIOUSSONG}},

            // Alphanumeric keys
            {"A", {KEY_A}}, {"B", {KEY_B}}, {"C", {KEY_C}}, {"D", {KEY_D}}, {"E", {KEY_E}},
            {"F", {KEY_F}}, {"G", {KEY_G}}, {"H", {KEY_H}}, {"I", {KEY_I}}, {"J", {KEY_J}},
            {"K", {KEY_K}}, {"L", {KEY_L}}, {"M", {KEY_M}}, {"N", {KEY_N}}, {"O", {KEY_O}},
            {"P", {KEY_P}}, {"Q", {KEY_Q}}, {"R", {KEY_R}}, {"S", {KEY_S}}, {"T", {KEY_T}},
            {"U", {KEY_U}}, {"V", {KEY_V}}, {"W", {KEY_W}}, {"X", {KEY_X}}, {"Y", {KEY_Y}},
            {"Z", {KEY_Z}},
            {"0", {KEY_0}}, {"1", {KEY_1}}, {"2", {KEY_2}}, {"3", {KEY_3}}, {"4", {KEY_4}},
            {"5", {KEY_5}}, {"6", {KEY_6}}, {"7", {KEY_7}}, {"8", {KEY_8}}, {"9", {KEY_9}},

            // Punctuation marks
            {";", {KEY_SEMICOLON}}, {":", {KEY_SEMICOLON, true}},
            {"+", {KEY_EQUAL, true}}, {"PLUS", {KEY_EQUAL, true}}, {"=", {KEY_EQUAL}},
            {",", {KEY_COMMA}}, {"<", {KEY_COMMA, true}},
            {"-", {KEY_MINUS}}, {"_", {KEY_MINUS, true}},
            {".", {KEY_DOT}}, {">", {KEY_DOT, true}},
            {"/", {KEY_SLASH}}, {"?", {KEY_SLASH, true}},
            {"~", {KEY_GRAVE, true}}, {"`", {KEY_GRAVE}},
            {"[", {KEY_LEFTBRACE}}, {"{", {KEY_LEFTBRACE, true}},
            {"\\", {KEY_BACKSLASH}}, {"|", {KEY_BACKSLASH, true}},
            {"]", {KEY_RIGHTBRACE}}, {"}", {KEY_RIGHTBRACE, true}},
            {"'", {KEY_APOSTROPHE}}, {"\"", {KEY_APOSTROPHE, true}}
        };

        auto it = keyDictionary.find(key);
        if (it != keyDictionary.end())
        {
            return it->second;
        }

        return std::nullopt;
    }

    std::vector<std::string> splitKeyCombo(const std::string& keysCombo)
    {
        if (keysCombo == "+") return {"+"};

        std::vector<std::string> tokens;
        std::string token;

        for (size_t i = 0; i < keysCombo.size(); ++i)
        {
            if (keysCombo[i] != '+')
            {
                token += keysCombo[i];
                continue;
            }

            if (i + 1 < keysCombo.size() && keysCombo[i + 1] == '+')
            {
                if (!token.empty()) tokens.push_back(token);
                token.clear();
                tokens.emplace_back("+");
                ++i;
            }
            else if (!token.empty())
            {
                tokens.push_back(token);
                token.clear();
            }
        }

        if (!token.empty()) tokens.push_back(token);
        return tokens;
    }

    bool isModifierKey(unsigned int code)
    {
        return code == KEY_LEFTCTRL || code == KEY_RIGHTCTRL ||
               code == KEY_LEFTSHIFT || code == KEY_RIGHTSHIFT ||
               code == KEY_LEFTALT || code == KEY_RIGHTALT ||
               code == KEY_LEFTMETA || code == KEY_RIGHTMETA;
    }

    void simulateKeystrokes(const std::string& keysCombo) 
    {
        if (keysCombo.empty()) return;

        const std::vector<std::string> tokens = splitKeyCombo(keysCombo);
        if (tokens.empty()) return;

        std::vector<KeyCode> keys;
        bool requiresShift = false;
        bool hasShift = false;

        for (const std::string& token : tokens)
        {
            const std::optional<KeyCode> key = mapKeyToLinuxCode(token);
            if (!key)
            {
                std::cerr << "[Error][SystemUtils::simulateKeystrokes()] Unsupported key: " << token << std::endl;
                return;
            }

            keys.push_back(*key);
            requiresShift = requiresShift || key->requiresShift;
            hasShift = hasShift || key->code == KEY_LEFTSHIFT || key->code == KEY_RIGHTSHIFT;
        }

        if (requiresShift && !hasShift)
        {
            keys.insert(keys.begin(), KeyCode{KEY_LEFTSHIFT});
        }
        std::stable_partition(keys.begin(), keys.end(), [](const KeyCode& key)
        {
            return isModifierKey(key.code);
        });

        std::vector<std::string> arguments = {"ydotool", "key"};
        for (const KeyCode& key : keys)
            arguments.push_back(std::to_string(key.code) + ":1");
        for (auto key = keys.rbegin(); key != keys.rend(); ++key)
            arguments.push_back(std::to_string(key->code) + ":0");

        std::vector<char*> argv;
        argv.reserve(arguments.size() + 1);
        for (std::string& argument : arguments) argv.push_back(argument.data());
        argv.push_back(nullptr);

        pid_t pid = 0;
        const int spawnError = posix_spawnp(&pid, argv[0], nullptr, nullptr, argv.data(), environ);
        if (spawnError != 0)
        {
            std::cerr << "[Error][SystemUtils::simulateKeystrokes()] Failed to start ydotool: "
                      << std::strerror(spawnError) << std::endl;
            return;
        }

        int status = 0;
        while (waitpid(pid, &status, 0) == -1)
        {
            if (errno == EINTR) continue;
            std::cerr << "[Error][SystemUtils::simulateKeystrokes()] Failed waiting for ydotool: "
                      << std::strerror(errno) << std::endl;
            return;
        }

        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
            std::cerr << "[Error][SystemUtils::simulateKeystrokes()] ydotool exited unsuccessfully" << std::endl;
    }

    // Misc
    std::string getExecutableDir()
    {
        char result[PATH_MAX];

        size_t count = readlink("/proc/self/exe", result, PATH_MAX);
        
        if (count != -1) 
        {
            std::string path(result, count);
            size_t lastSlash = path.find_last_of('/');
            if (lastSlash != std::string::npos) 
            {
                return path.substr(0, lastSlash);
            }
        }
        return "";
    }
}
