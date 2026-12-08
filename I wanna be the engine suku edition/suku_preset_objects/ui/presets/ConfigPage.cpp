#include "ConfigPage.h"
#include <suku_gamewindow/includes.h>

namespace suku
{
	ConfigPage::ConfigPage(Room* _inRoom) : UILayoutVerticalSelectable<ConfigOptionUIElement>(0, 0, GameWindow::getLogicalWidth(), GameWindow::getLogicalHeight(), _inRoom)
	{
		float configElementWidth = width_;
		float configElementHeight = 48;
		setDefaultSubElementSize(configElementWidth, configElementHeight);

		make({ GameLoopConfig::renderFPS, "Max Render FPS" }, "render-fps")
			->onValueChanged([]() { GeneralGameLoopController::requestRestart(); });

		make({ GameLoopConfig::isVSyncOn, "Vsync", "abcdddffffffffffffffffffffff\nddddddddddddddddddddd" }, "vsync")
			->onValueChanged([]() { GeneralGameLoopController::requestRestart(); });

		make({ GameLoopConfig::vsyncFrameRate, "Vsync Frame Rate" }, "vsync-frame-rate")
			->onValueChanged([]() { GeneralGameLoopController::requestRestart(); });

		make({ GameWindowConfig::isFullScreen, "Fullscreen" }, "fullscreen");

		unfocus();
	}

	void ConfigPage::onFocus()
	{
		UILayoutVerticalSelectable<ConfigOptionUIElement>::onFocus();
		setLayoutVisible(true);
	}

	void ConfigPage::onUnfocus()
	{
		UILayoutVerticalSelectable<ConfigOptionUIElement>::onUnfocus();
		setLayoutVisible(false);
	}

	void ConfigPage::refreshSubElementLockState()
	{
		if (getElement("vsync")->getValue().get<bool>() == true)
		{
			lockElement("render-fps");
			unlockElement("vsync-frame-rate");
		}
		else
		{
			unlockElement("render-fps");
			lockElement("vsync-frame-rate");
		}
	}

	void ConfigPage::onUpdate()
	{
		refreshSubElementLockState();
		UILayoutVerticalSelectable<ConfigOptionUIElement>::onUpdate();
		if (!isFocused())
			return;
		if (input::isKeyUp(VK_Z))
		{
			unfocus();
		}
	}
}