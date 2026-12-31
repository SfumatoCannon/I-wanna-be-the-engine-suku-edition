#pragma once
#include <windows.h>
#include <suku_foundation/suku_string.h>
#include <suku_constants.h>
#include <suku_draw/transform.h>
#include <suku_config/config_element.h>
#include <utility>

namespace suku
{
	class GameWindow
	{
	public:
		enum class FullscreenMode
		{
			None,
			Borderless,
			Exclusive
		};

		GameWindow() = delete;
		inline static HWND hWnd;
		static String GetTitle() { return title_; }
		static std::pair<int, int> getPosition();
		static int getX() { return getPosition().first; }
		static int getY() { return getPosition().second; }
		static std::pair<UINT, UINT> getSize();
		static UINT getWidth() { return getSize().first; }
		static UINT getHeight() { return getSize().second; }
		static std::pair<UINT, UINT> getLogicalSize() { return { logicalWidth_, logicalHeight_ }; }
		static UINT getLogicalWidth() { return logicalWidth_; }
		static UINT getLogicalHeight() { return logicalHeight_; }
		static FullscreenMode getFullscreenMode() { return fullscreenMode_; }
		static bool isFocused() { return isFocused_; }
		static bool isMaximized();
		static bool isMinimized();

		static void setLogicalSize(UINT _width, UINT _height);

		static void resetDisplaySizeToDefault();
		static void setFullscreen(FullscreenMode _mode);
		static void refreshSizeInfo();
		static void refreshPositionInfo();
		static void refreshPositionInfo(int _posX, int _posY);
		static void restorePlacement();

		static void onMinimize();
		static void onMaximize(bool _isMaximized);
		static void onFocusChanged(bool _isFocused);

		static Transform getPixelMappingTransform();
		static float getPixelMappingScale();
		static Transform getPixelMappingScaleTransform();
		static std::pair<float, float> getPixelMappingTranslation();
		static Transform getPixelMappingTranslationTransform();

		inline static UINT defaultDisplayWidth = constants::window::widthLogical;
		inline static UINT defaultDisplayHeight = constants::window::heightLogical;
	private:
		inline static String title_ = L"I wanna be the engine suku edition";
		inline static UINT width_ = 0;
		inline static UINT height_ = 0;
		inline static UINT x_ = 0;
		inline static UINT y_ = 0;
		inline static UINT logicalWidth_ = constants::window::widthLogical;
		inline static UINT logicalHeight_ = constants::window::heightLogical;
		inline static Transform pixelMappingTransform_;
		inline static bool sizeUpdateTag_ = true;
		inline static bool positionUpdateTag_ = true;
		inline static bool pixelMappingTransformUpdateTag_ = true;
		inline static FullscreenMode fullscreenMode_ = FullscreenMode::None;
		inline static bool isFocused_ = false;
		inline static WINDOWPLACEMENT previousWindowPlacement_ = { sizeof(WINDOWPLACEMENT) };
	};

	namespace config
	{
		class GameWindowConfig
		{
		public:
			// configs about window
			inline static ConfigElement<bool> isMaximized = { "Window", "isMaximized", false };
			inline static ConfigElement<String> fullscreen = { "Window", "fullscreen", "None", { "None", "Borderless", "Exclusive" }};
			inline static ConfigElement<int> windowWidth = { "Window", "width", -1 };
			inline static ConfigElement<int> windowHeight = { "Window", "height", -1 };
			inline static ConfigElement<int> windowPosX = { "Window", "posX", -1 };
			inline static ConfigElement<int> windowPosY = { "Window", "posY", -1 };
		};
	}
}