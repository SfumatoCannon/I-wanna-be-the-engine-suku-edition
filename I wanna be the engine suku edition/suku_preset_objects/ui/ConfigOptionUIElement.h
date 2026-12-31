#pragma once
#include "UIElement.h"
#include "suku_config/config_element.h"
#include "suku_foundation/input.h"
#include "interfaces/IFocusable.h"
#include <functional>
#include <suku_foundation/suku_string.h>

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
		template<suku_config_var_type T> ConfigOptionUIElement(ConfigElement<T>& _bindedConfig, const String& _label, std::function<void(T)> _onValueChanged = nullptr) : ConfigOptionUIElement(_bindedConfig, _label, 0, 0, 256, 32, String(), _onValueChanged) {}
		template<suku_config_var_type T> ConfigOptionUIElement(ConfigElement<T>& _bindedConfig, const String& _label, const String& _info, std::function<void(T)> _onValueChanged = nullptr) : ConfigOptionUIElement(_bindedConfig, _label, 0, 0, 256, 32, _info, _onValueChanged) {}

		auto addMapping(this auto& _self, const String& _value, const String& _display) { _self.displayMapping_[_value] = _display; return &_self; }

		Var getValue()const { return pBindedConfig_->getValueVar(); }
		auto onValueChanged(this auto& _self, std::function<void()> _onValueChanged) { _self.onValueChanged_ = _onValueChanged; return &_self; }

		// Implement IFocusable interface
		virtual void onFocus() override;
		virtual void onUnfocus() override;

		virtual void onUpdate() override;
		virtual void onPaint() override;

		virtual void onResized() override;
	private:
		friend class OptionPool;
		std::function<void()> onValueChanged_ = nullptr;
		IConfigElement* pBindedConfig_;
		std::unordered_map<String, String> displayMapping_;
		String label_;
		Text labelText_;
		Text valueText_;
		bool hasInfo_ = false;
		String info_;
		TextBlock infoTextBlock_;
		real originalHeight_;
	};

	template<suku_config_var_type T>
	inline ConfigOptionUIElement::ConfigOptionUIElement(ConfigElement<T>& _bindedConfig, String _label, 
		real _x, real _y, real _width, real _height, 
		String _info, std::function<void(T)> _onValueChanged)
		: UIElement(_x, _y, _width, _height), label_(_label), originalHeight_(_height),
		labelText_({ "Consolas", _height / 2.0f, TextStyle::Align::MiddleLeft }), valueText_({ "Consolas", _height / 2.0f, TextStyle::Align::MiddleRight }), 
		infoTextBlock_(_info, { "Consolas", 16, TextStyle::Align::TopLeft, TextStyle::WrapOption::WrapWord }, _width - 16),
		pBindedConfig_(&_bindedConfig)
	{
		if (!_info.isEmpty())
		{
			hasInfo_ = true;
			info_ = _info;
		}
		if (_onValueChanged)
		{
			onValueChanged_ = [_bindedConfig, _onValueChanged]() { _onValueChanged(_bindedConfig.getValue()); };
		}
		labelText_.style.setBrush(Color(255, 255, 255));
		valueText_.style.setBrush(Color(255, 255, 255));
	}
}