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

#include "actions.h"
#include "config.h"
#include "sv_utils.h"

#include <iostream>

namespace Actions
{
    void execute(const std::string& buttonCode)
    {
        if (Config::keyBindings.find(buttonCode) == Config::keyBindings.end())
        {
            std::cout << "[Status][Actions::execute()] Unbound button: " << buttonCode << std::endl;
            return;
        }

        Action action = Config::keyBindings[buttonCode];

        switch (action.type)
        {
            case CMD_NONE:
                break;
            case CMD_MEDIA_PREV:
                SystemUtils::mediaPrevious();
                std::cout << "[Status][Actions::execute()] Executed SystemUtils::mediaPrevious();" << std::endl;
                break;
            case CMD_MEDIA_PLAY_PAUSE:
                SystemUtils::mediaPlayPause();
                std::cout << "[Status][Actions::execute()] Executed SystemUtils::mediaPlayPause();" << std::endl;
                break;
            case CMD_MEDIA_NEXT:
                SystemUtils::mediaNext();
                std::cout << "[Status][Actions::execute()] Executed SystemUtils::mediaNext();" << std::endl;
                break;
            case CMD_VOLUME_UP:
                SystemUtils::volumeUp();
                std::cout << "[Status][Actions::execute()] Executed SystemUtils::volumeUp();" << std::endl;
                break;
            case CMD_VOLUME_DOWN:
                SystemUtils::volumeDown();
                std::cout << "[Status][Actions::execute()] Executed SystemUtils::volumeDown();" << std::endl;
                break;
            case CMD_VOLUME_MUTE:
                SystemUtils::volumeMute();
                std::cout << "[Status][Actions::execute()] Executed SystemUtils::volumeMute();" << std::endl;
                break;
            case CMD_OPEN_URL:
                SystemUtils::openUrl(action.payload);
                std::cout << "[Status][Actions::execute()] Executed SystemUtils::openUrl(action.payload);" << "Payload: " << action.payload << std::endl;
                break;
            case CMD_RUN_APP:
                SystemUtils::runApplication(action.payload);
                std::cout << "[Status][Actions::execute()] Executed SystemUtils::runAppllicaton(action.payload);" << "Payload: " << action.payload << std::endl;
                break;
            case CMD_PRESS_KEYS:
                SystemUtils::simulateKeystrokes(action.payload);
                std::cout << "[Status][Actions::execute()] Executed SystemUtils::simulateKeystrokes(action.payload);" << "Payload: " << action.payload << std::endl;
                break;
        }
    }
}