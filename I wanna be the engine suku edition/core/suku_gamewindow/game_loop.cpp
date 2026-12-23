#include "game_loop.h"
#include "game_window.h"
#include <suku_foundation/includes.h>
#include <suku_core/includes.h>
#include <suku_draw/includes.h>
#include <suku_config/includes.h>
#include <suku_preset_objects/basic/player.h>
#include <suku_foundation/input_mouse.h>
#include <format>
#include <atomic>
#include <mutex>

// Private functions declaration
// ----------------------------------------------------------------------------
namespace
{
	suku::GameLoopMode gameLoopMode;
	bool debugMessage = false;
	bool gameEndFlag = false;
	std::mutex roomStateMutex;
	std::atomic<bool> isUpdatePending = true;
	std::atomic<bool> isPaintPending = false;
	void updateWork();
	void paintWork();
	void paintWork(double _additionalFrameRate);

	constexpr double updateFPS = 50.0;
	double renderFPS = 240.0;

	std::atomic<std::chrono::steady_clock::time_point> lastUpdateTime;

	void updateSender(std::stop_token _stopToken);
	void renderSender(std::stop_token _stopToken);
	void vsyncLoopSender(std::stop_token _stopToken);
	void vsyncLoopSenderExtraFrames(std::stop_token _stopToken, int _frameRate);
	void displayDebugMessage();
	double getMonitoredFPS(bool _isUpdate);
}
// ----------------------------------------------------------------------------
// End of private functions declaration

namespace suku
{
	double getUpdateFPS()
	{
		return ::updateFPS;
	}

	void endGame() { gameEndFlag = true; }

	void GameLoopSender::start()
	{
		::gameLoopMode = GameLoopMode::Normal;
		pThreadUpdateLoop_ = std::make_unique<std::jthread>(updateSender);
		pThreadUpdateLoop_->detach();
		pThreadRenderLoop_ = std::make_unique<std::jthread>(renderSender);
		pThreadRenderLoop_->detach();
	}

	void GameLoopSender::stop()
	{
		pThreadUpdateLoop_->request_stop();
		pThreadRenderLoop_->request_stop();
	}

	void GameLoopSender::stopAndWait()
	{
		pThreadUpdateLoop_->request_stop();
		pThreadRenderLoop_->request_stop();
		if (pThreadUpdateLoop_->joinable())
			pThreadUpdateLoop_->join();
		if (pThreadRenderLoop_->joinable())
			pThreadRenderLoop_->join();
	}

	void GameLoopVsyncSender::start(int _frameRate)
	{
		::gameLoopMode = GameLoopMode::Vsync;
		frameRate_ = _frameRate;
		if (_frameRate <= 1)
		{
			pThreadUpdateRenderLoop_ = std::make_unique<std::jthread>(vsyncLoopSender);
		}
		else
		{
			pThreadUpdateRenderLoop_ = std::make_unique<std::jthread>(vsyncLoopSenderExtraFrames, _frameRate);
		}
		pThreadUpdateRenderLoop_->detach();
	}

	void GameLoopVsyncSender::stop()
	{
		pThreadUpdateRenderLoop_->request_stop();
	}

	void GameLoopVsyncSender::stopAndWait()
	{
		pThreadUpdateRenderLoop_->request_stop();
		if (pThreadUpdateRenderLoop_->joinable())
			pThreadUpdateRenderLoop_->join();
	}

	GameLoopMode GeneralGameLoopController::getMode()
	{
		return ::gameLoopMode;
	}

	void GeneralGameLoopController::start()
	{
		if (config::GameLoopConfig::isVSyncOn.value())
		{
			GameLoopVsyncSender::getInstance().start(config::GameLoopConfig::vsyncFrameRate.value());
		}
		else
		{
			GameLoopSender::getInstance().start();
		}
	}

	void GeneralGameLoopController::requestRestart()
	{
		PostMessage(GameWindow::hWnd, WM_REFRESH_GAMELOOP, 0, 0);
	}

	void GeneralGameLoopController::stop()
	{
		if (getMode() == GameLoopMode::Normal)
		{
			GameLoopSender::getInstance().stop();
		}
		else // GameLoopMode::Vsync
		{
			GameLoopVsyncSender::getInstance().stop();
		}
	}

	void GeneralGameLoopController::stopAndWait()
	{
		if (getMode() == GameLoopMode::Normal)
		{
			GameLoopSender::getInstance().stopAndWait();
		}
		else // GameLoopMode::Vsync
		{
			GameLoopVsyncSender::getInstance().stopAndWait();
		}
	}
}































// Private functions implementation
// ----------------------------------------------------------------------------
namespace
{
	void updateWork()
	{
		using namespace suku;
		std::lock_guard<std::mutex> lock(roomStateMutex);

		input::frameStateUpdate();
		input::Mouse::frameStateUpdate();

#ifdef _DEBUG
		if (input::isKeyDown(VK_F1))
			debugMessage = !debugMessage;
#endif
		if (input::isKeyDown(VK_F2))
			RoomPool::gotoTitleRoom();

		if (input::isKeyDown(VK_ESCAPE) && !gameEndFlag)
			endGame();

		Room* nowRoom = RoomPool::getNowRoom();
		if (nowRoom)
			nowRoom->update();

		RoomPool::execute();

		input::resetKeyState();
		input::Mouse::resetButtonState();
	}

	double getMonitoredFPS(bool _isUpdate = false)
	{
		static LARGE_INTEGER prevCounter = { 0 };
		static LARGE_INTEGER frequency = { 0 };
		static int frameCount = 0;
		static double accumSeconds = 0.0;
		static double lastReportedFPS = 0.0;
		static auto initializeFuction = []()->bool
			{
				QueryPerformanceFrequency(&frequency);
				QueryPerformanceCounter(&prevCounter);
				return true;
			}();

		if (_isUpdate == false)
			return lastReportedFPS;

		LARGE_INTEGER now;
		QueryPerformanceCounter(&now);
		double delta = 0.0;
		if (frequency.QuadPart != 0)
			delta = double(now.QuadPart - prevCounter.QuadPart) / double(frequency.QuadPart);
		prevCounter = now;

		frameCount++;
		accumSeconds += delta;
		if (accumSeconds >= 1.0)
		{
			lastReportedFPS = double(frameCount) / accumSeconds;
			frameCount = 0;
			accumSeconds = 0.0;
		}

		return lastReportedFPS;
	}

	void paintWork()
	{
		if (!gameEndFlag)
		{
			std::lock_guard<std::mutex> lock(roomStateMutex);

			getMonitoredFPS(true);

			suku::graphics_core::beginDrawGlobal();
			suku::Room* nowRoom = suku::RoomPool::getNowRoom();
			if (nowRoom)
				nowRoom->paint();

			if (debugMessage)
			{
				displayDebugMessage();
			}

			suku::graphics_core::endDrawGlobal();
		}
	}

	void paintWork(double _additionalFrameRate)
	{
		if (!gameEndFlag)
		{
			std::lock_guard<std::mutex> lock(roomStateMutex);

			getMonitoredFPS(true);

			suku::graphics_core::beginDrawGlobal();
			suku::Room* nowRoom = suku::RoomPool::getNowRoom();
			if (nowRoom)
				nowRoom->paint((float)_additionalFrameRate);

			if (debugMessage)
			{
				displayDebugMessage();
			}

			suku::graphics_core::endDrawGlobal();
		}
	}

	void displayDebugMessage()
	{
		double monitoredFPS = getMonitoredFPS(false);
		bool isVsyncOn = suku::config::GameLoopConfig::isVSyncOn.value();
		static suku::Text a({ "Consolas", 24 });
		a.style.setBrush(suku::Color(0, 255, 0, 1.0f));
		a.content.clear();

		// FPS
		a.content += std::format(L"FPS: {}{}", monitoredFPS, (isVsyncOn ? L" (vsync on)" : L" (vsync off)"));

		// Now Room
		auto nowRoom = suku::RoomPool::getNowRoom();
		a.content += std::format(L"\nRoom name: {}", (nowRoom ? nowRoom->getName().toWString() : L"NULL"));

		// Player
		if (!nowRoom->getObjectList<suku::Player>().empty())
		{
			suku::Player* p = nowRoom->getObjectList<suku::Player>().front();
			a.content += L"\nPlayer X: " + std::to_wstring(p->x.getValue());
			a.content += L"\nPlayer Y: " + std::to_wstring(p->y.getValue());
			a.content += std::format(L"\nMouse Position: ({}, {}) [raw: ({}, {})]",
				suku::input::Mouse::getX(), suku::input::Mouse::getY(), suku::input::Mouse::getPixelX(), suku::input::Mouse::getPixelY());
		}

		a.paint(10, 10);
	}

	void updateSender(std::stop_token _stopToken)
	{
		const double frameTime = 1000.0 / updateFPS;
		auto frameDuration = std::chrono::duration_cast<std::chrono::steady_clock::duration>
			(std::chrono::duration<double, std::milli>(frameTime));

		auto next = std::chrono::steady_clock::now();
		while (!gameEndFlag)
		{
			if (_stopToken.stop_requested())
			{
				break;
			}
			next += frameDuration;
			std::this_thread::sleep_until(next);
			isUpdatePending.store(true);
			if (isPaintPending.load() == false)
			{
				updateWork();
				isPaintPending.store(true);
				lastUpdateTime.store(std::chrono::steady_clock::now());
			}
			isUpdatePending.store(false);
			if (gameEndFlag)
			{
				PostMessage(suku::GameWindow::hWnd, WM_QUIT, NULL, NULL);
				break;
			}
		}
	}

	void renderSender(std::stop_token _stopToken)
	{
		const double updateFrameTime = 1000.0 / updateFPS;
		double frameTime = 1000.0 / (double)suku::config::GameLoopConfig::renderFPS.value();
		auto frameDuration = std::chrono::duration_cast<std::chrono::steady_clock::duration>
			(std::chrono::duration<double, std::milli>(frameTime));

		auto next = std::chrono::steady_clock::now();
		while (!gameEndFlag)
		{
			if (_stopToken.stop_requested())
			{
				break;
			}
			next += frameDuration;
			std::this_thread::sleep_until(next);
			auto nowTime = std::chrono::steady_clock::now();
			double additionalFrameRate
				= std::chrono::duration<double, std::milli>(nowTime - lastUpdateTime.load()).count() / updateFrameTime;
			if (isUpdatePending.load() == false)
			{
				isPaintPending.store(false);
				paintWork(additionalFrameRate);
			}
			if (gameEndFlag)
			{
				PostMessage(suku::GameWindow::hWnd, WM_QUIT, NULL, NULL);
				break;
			}
		}
	}

	void vsyncLoopSender(std::stop_token _stopToken)
	{
		const double frameTime = 1000.0 / updateFPS;
		auto frameDuration = std::chrono::duration_cast<std::chrono::steady_clock::duration>
			(std::chrono::duration<double, std::milli>(frameTime));

		auto next = std::chrono::steady_clock::now();
		while (!gameEndFlag)
		{
			if (_stopToken.stop_requested())
			{
				break;
			}
			next += frameDuration;
			std::this_thread::sleep_until(next);
			updateWork();
			paintWork();
			if (gameEndFlag)
			{
				PostMessage(suku::GameWindow::hWnd, WM_QUIT, NULL, NULL);
				break;
			}
		}
	}

	void vsyncLoopSenderExtraFrames(std::stop_token _stopToken, int _frameRate)
	{
		const double frameTime = 1000.0 / updateFPS;
		auto frameDuration = std::chrono::duration_cast<std::chrono::steady_clock::duration>
			(std::chrono::duration<double, std::milli>(frameTime) / (double)_frameRate);

		auto next = std::chrono::steady_clock::now();
		while (!gameEndFlag)
		{
			if (_stopToken.stop_requested())
			{
				break;
			}
			next += frameDuration;
			std::this_thread::sleep_until(next);
			updateWork();
			for (int i = 1; i < _frameRate; i++)
			{
				paintWork(1.0 / (double)_frameRate * i);
				next += frameDuration;
				std::this_thread::sleep_until(next);
			}
			paintWork(1.0);
			if (gameEndFlag)
			{
				PostMessage(suku::GameWindow::hWnd, WM_QUIT, NULL, NULL);
				break;
			}
		}
	}
}
// ----------------------------------------------------------------------------
// End of private functions implementation