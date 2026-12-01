#include "ConfigPage.h"
#include <suku_gamewindow/includes.h>

namespace suku
{
	ConfigPage::ConfigPage(Room* _inRoom) : UILayoutVerticalSelectable<ConfigOptionUIElement>(0, 0, GameWindow::getLogicalWidth(), GameWindow::getLogicalHeight(), _inRoom)
	{
		float configElementWidth = width_;
		float configElementHeight = 48;
		setDefaultSubElementSize(configElementWidth, configElementHeight);

		make({ GameLoopConfig::renderFPS, "Max Render FPS" })
			->onValueChanged([]() { GeneralGameLoopController::requestRestart(); });

		make({ GameLoopConfig::isVSyncOn, "Vsync", "abcdddffffffffffffffffffffff\nddddddddddddddddddddd" })
			->onValueChanged([]() { GeneralGameLoopController::requestRestart(); });

		make({ GameLoopConfig::vsyncFrameRate, "Vsync Frame Rate" })
			->onValueChanged([]() { GeneralGameLoopController::requestRestart(); });

		make({ GameWindowConfig::isFullScreen, "Fullscreen" });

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

	void ConfigPage::onUpdate()
	{
		UILayoutVerticalSelectable<ConfigOptionUIElement>::onUpdate();
		if (!isFocused())
			return;
		if (input::isKeyUp(VK_Z))
		{
			unfocus();
		}
	}
}