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
#include "StandaloneWindow.h"

#include "StandaloneDevicesComponent.h"
#include "StandaloneDevicesComponent.h"
#include "MainLayoutComponent.h"
#include "MidiDeviceComponent.h"
#include "SidebarComponent.h"
#include "ShowMidiApplication.h"

namespace showmidi
{
    struct StandaloneWindow::Pimpl
    {
        Pimpl(StandaloneWindow* owner) : owner_(owner)
        {
            main_ = std::make_unique<StandaloneDevicesComponent>();
            layout_ = std::make_unique<MainLayoutComponent>(&SMApp, main_.get(), MainLayoutType::layoutStandalone, main_.get());
            owner_->setUsingNativeTitleBar(true);
            
#if JUCE_IOS
            // the window stays full screen, so that JUCE keeps it covering the
            // screen as it rotates, and the content sits inside the safe area
            owner_->setContentNonOwned(layout_.get(), false);
            owner_->setBackgroundColour(Colours::black);
            owner_->setFullScreen(true);
#else
            owner_->setContentNonOwned(layout_.get(), true);
            owner_->setResizable(true, true);
            owner_->centreWithSize(owner_->getWidth(), owner_->getHeight());
#endif
        }
        
        ~Pimpl()
        {
            owner_->clearContentComponent();
        }
        
        void closeButtonPressed()
        {
            JUCEApplication::getInstance()->systemRequestedQuit();
        }
        
        StandaloneWindow* const owner_;
        std::unique_ptr<StandaloneDevicesComponent> main_;
        std::unique_ptr<MainLayoutComponent> layout_;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Pimpl)
    };
    
    StandaloneWindow::StandaloneWindow(String name) :
        DocumentWindow(name, SMApp.getSettings().getTheme().colorBackground, DocumentWindow::allButtons),
        pimpl_(new Pimpl(this))
    {
        updatePosition();
        setVisible(true);
    }
    
    StandaloneWindow::~StandaloneWindow() = default;
    
    void StandaloneWindow::updatePosition()
    {
#if JUCE_IOS
        if (!isFullScreen())
        {
            setFullScreen(true);
        }
        layoutContent();
        if (auto content = getContentComponent())
        {
            content->resized();
        }
#endif
    }
    
    // JUCE calls this through resized() and moved() while the window is still
    // being built, before pimpl_ exists, so it only uses the content component
    void StandaloneWindow::layoutContent()
    {
        auto content = getContentComponent();
        if (content == nullptr)
        {
            return;
        }
        
        auto area = getLocalBounds();
#if JUCE_IOS
        area = Desktop::getInstance().getDisplays().getPrimaryDisplay()->safeAreaInsets.subtractedFrom(area);
#endif
        content->setBounds(area);
    }

    void StandaloneWindow::moved()
    {
        DocumentWindow::moved();
        
        updatePosition();
    };
    
    // the displays changed, as they do when an iPhone or iPad rotates, which
    // moves the safe area
    void StandaloneWindow::parentSizeChanged()
    {
        DocumentWindow::parentSizeChanged();
        
        layoutContent();
    };
    
    void StandaloneWindow::resized()
    {
        DocumentWindow::resized();
        
        layoutContent();
    };
    
    void StandaloneWindow::closeButtonPressed() { pimpl_->closeButtonPressed(); }
    int StandaloneWindow::getDevicesX()         { return pimpl_->layout_->getDevicesX(); }
}
