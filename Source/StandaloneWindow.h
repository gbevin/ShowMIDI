/*
 * This file is part of ShowMIDI.
 * Copyright (c) 2023 Uwyn LLC.  https://www.uwyn.com
 *
 * ShowMIDI is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * ShowMIDI is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#pragma once

#include <JuceHeader.h>

namespace showmidi
{
    class StandaloneWindow : public DocumentWindow
    {
    public:
        StandaloneWindow(String name);
        ~StandaloneWindow();

        void updatePosition();
        void moved() override;
        void parentSizeChanged() override;
        void resized() override;
        void closeButtonPressed() override;
        
        int getDevicesX();
        
        struct Pimpl;
    private:
        void layoutContent();
        
        std::unique_ptr<Pimpl> pimpl_;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StandaloneWindow)
    };
}
