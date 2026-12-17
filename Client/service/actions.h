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

#pragma once

#include <string>

namespace Actions
{
    void execute(const std::string& buttonCode);
}

enum ActionType 
{
    CMD_NONE,
    CMD_MEDIA_PREV,
    CMD_MEDIA_PLAY_PAUSE,
    CMD_MEDIA_NEXT,
    CMD_VOLUME_UP,
    CMD_VOLUME_DOWN,
    CMD_VOLUME_MUTE,
    CMD_OPEN_URL,
    CMD_RUN_APP,
    CMD_PRESS_KEYS
};

struct Action
{
    ActionType type;
    std::string payload;
};