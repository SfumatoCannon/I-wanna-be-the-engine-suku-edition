#pragma once

#include <suku_preset_objects/ui/UILayout.h>
#include <suku_preset_objects/ui/ConfigOptionUIElement.h>
#include <suku_preset_objects/ui/interfaces/IFocusable.h>
#include <suku_core/action.h>

namespace suku
{
	class ConfigPage : public UILayoutVerticalSelectable<ConfigOptionUIElement>
	{
	public:
		ConfigPage(Room* _inRoom);

		virtual void onFocus() override;
		virtual void onUnfocus() override;

		void refreshSubElementLockState();
		virtual void onUpdate() override;
	};
	OBJ_PAINT_ORDER(Object, ConfigPage);
	OBJ_PAINT_ORDER(ConfigPage, ConfigOptionUIElement);

	// Used in rTitle & rSelectSave, which has no PausePage, to call out config settings directly
	class ConfigPageCaller : public Object
	{
	public:
		ConfigPageCaller() : Object() { visible = false; }
		virtual void onUpdate() override
		{
			if (!inRoom_)
				return;

			ConfigPage* pConfigPage = inRoom_->getObject<ConfigPage>();
			if (!pConfigPage)
				return;

			if (input::isKeyDown(input::key_code::BACKSPACE))
			{
				if (pConfigPage->isFocused())
				{
					pConfigPage->unfocus();
				}
				else
				{
					pConfigPage->focus();
				}
			}
		}
	};
}