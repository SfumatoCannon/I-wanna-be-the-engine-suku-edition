#pragma once
#include <suku_preset_objects/ui/UIElement.h>
#include <suku_preset_objects/ui/UILayout.h>

namespace suku
{
	class PausePage : public UIElement
	{
	public:
		PausePage();
		virtual void onUpdate() override;
		virtual void onPaint() override;
	private:
		bool isPaused_ = false;
	};
}