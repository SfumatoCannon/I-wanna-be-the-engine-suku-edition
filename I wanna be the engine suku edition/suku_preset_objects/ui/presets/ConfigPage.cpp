#include "ConfigPage.h"
#include <suku_gamewindow/includes.h>
#include <suku_core/room.h>
#include <suku_core/room_pool.h>

namespace suku
{
	ConfigPage::ConfigPage(Room* _inRoom) : UILayoutVerticalSelectable<ConfigOptionUIElement>(0, 0, GameWindow::getLogicalWidth(), GameWindow::getLogicalHeight(), _inRoom)
	{
		float configElementWidth = width_;
		float configElementHeight = 48;
		setDefaultSubElementSize(configElementWidth, configElementHeight);

		using namespace suku::config;

		make({ GameLoopConfig::isVSyncOn, "Vsync" }, "vsync")
			->onValueChanged([]() { GeneralGameLoopController::requestRestart(); })
			->addMapping("true", "On")
			->addMapping("false", "Off");

		make({ GameLoopConfig::vsyncFrameRate, "Vsync Frame Rate",
			"When Vsync is enabled, this sets how many times rendering runs between two logic frames. For example, if set to 2, the game performs two draw calls per frame interval, resulting in an actual frame rate of 50 * 2 = 100 fps. Setting it to 1 uses standard rendering behavior."
			}, "vsync-frame-rate")
			->onValueChanged([]() { GeneralGameLoopController::requestRestart(); })
			->addMapping("1", "1x")
			->addMapping("2", "2x (recommended)")
			->addMapping("3", "3x");

		make({ GameLoopConfig::renderFPS, "Max Render FPS",
			"Sets the maximum frames per second for rendering. (Needs Vsync off)"
			}, "render-fps")
			->onValueChanged([]() { GeneralGameLoopController::requestRestart(); });

		make({ GameWindowConfig::fullscreen, "Fullscreen" }, "fullscreen")
			->onValueChanged([]()
				{
					if (GameWindowConfig::fullscreen.get() == "None") GameWindow::setFullscreen(GameWindow::FullscreenMode::None);
					else if (GameWindowConfig::fullscreen.get() == "Borderless") GameWindow::setFullscreen(GameWindow::FullscreenMode::Borderless);
					else if (GameWindowConfig::fullscreen.get() == "Exclusive") GameWindow::setFullscreen(GameWindow::FullscreenMode::Exclusive);
				}
			);

		make({ config::PaintLayerConfig::layerScaler, "Layer Scaler",
			"Sets the scaling factor for the internal rendering layer. Increasing this value can improve rendering quality at the cost of memory usage."
			}, "layer-scaler")
			->onValueChanged([]() { Room* r = RoomPool::getNowRoom(); if (r) r->getDisplayLayer().refreshScaler(); })
			->addMapping("1", "1x")
			->addMapping("2", "2x (recommended)")
			->addMapping("3", "3x")
			->addMapping("4", "4x");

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
		if (input::isKeyUp(input::key_code::Z))
		{
			unfocus();
		}
	}
}