#pragma once
#include "UIElement.h"
#include "suku_config/config_element.h"
#include "suku_foundation/input.h"
#include "interfaces/IFocusable.h"
#include <functional>

namespace suku
{
	class OptionPool;

	class ConfigOptionUIElement : public UIElement, public FocusableBase
	{
	public:
		ConfigOptionUIElement* prev = nullptr;
		ConfigOptionUIElement* next = nullptr;

		template<suku_config_var_type T> ConfigOptionUIElement(
			ConfigElement<T>& _bindedConfig, String _label, 
			real _x, real _y, real _width, real _height, 
			String _info = String(), std::function<void(T)> _onValueChanged = nullptr);
		template<suku_config_var_type T> ConfigOptionUIElement(ConfigElement<T>& _bindedConfig, String _label, std::function<void(T)> _onValueChanged = nullptr) : ConfigOptionUIElement(_bindedConfig, _label, 0, 0, 256, 32, String(), _onValueChanged) {}
		template<suku_config_var_type T> ConfigOptionUIElement(ConfigElement<T>& _bindedConfig, String _label, String _info, std::function<void(T)> _onValueChanged = nullptr) : ConfigOptionUIElement(_bindedConfig, _label, 0, 0, 256, 32, _info, _onValueChanged) {}

		Var getValue()const { return pBindedConfig_->getValueVar(); }
		void onValueChanged(std::function<void()> _onValueChanged) { onValueChanged_ = _onValueChanged; }

		// Implement IFocusable interface
		virtual void onFocus() override;
		virtual void onUnfocus() override;

		virtual void onUpdate() override;
		virtual void onPaint() override;

		void setHeight(int _height) { height_ = originalHeight_ = _height; }
	private:
		friend class OptionPool;
		std::function<void()> onValueChanged_ = nullptr;
		IConfigElement* pBindedConfig_;
		String label_;
		Text labelText_;
		Text valueText_;
		bool hasInfo_ = false;
		String info_;
		Text infoText_;
		real originalHeight_;
	};

	template<suku_config_var_type T>
	inline ConfigOptionUIElement::ConfigOptionUIElement(ConfigElement<T>& _bindedConfig, String _label, 
		real _x, real _y, real _width, real _height, 
		String _info, std::function<void(T)> _onValueChanged)
		: UIElement(_x, _y, _width, _height), label_(_label), originalHeight_(_height),
		labelText_({ "Consolas", _height / 2.0f, TextStyle::Align::MiddleLeft }), valueText_({ "Consolas", _height / 2.0f, TextStyle::Align::MiddleRight }), infoText_({ "Consolas", 16, TextStyle::Align::TopLeft, TextStyle::WrapOption::WrapWord }),
		pBindedConfig_(&_bindedConfig)
	{
		if (!_info.isEmpty())
		{
			hasInfo_ = true;
			info_ = _info;
			infoText_.content = _info;
		}
		if (_onValueChanged)
		{
			onValueChanged_ = [_bindedConfig, _onValueChanged]() { _onValueChanged(_bindedConfig.getValue()); };
		}
	}
}