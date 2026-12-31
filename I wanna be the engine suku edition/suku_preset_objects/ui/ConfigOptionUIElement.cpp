#include "ConfigOptionUIElement.h"

namespace suku
{
	void ConfigOptionUIElement::onFocus()
	{
		if (hasInfo_)
		{
			height_ = originalHeight_ + 8 + infoTextBlock_.getHeight();
			UIElement::onResized();
		}
	}

	void ConfigOptionUIElement::onUnfocus()
	{
		height_ = originalHeight_; 
		UIElement::onResized();
	}

	void ConfigOptionUIElement::onUpdate()
	{
		if (!isFocused())
			return;

		if (input::isKeyDown(input::key_code::LEFT_ARROW))
		{
			pBindedConfig_->selectPrev();
			if (onValueChanged_)
			{
				onValueChanged_();
			}
		}
		else if (input::isKeyDown(input::key_code::RIGHT_ARROW))
		{
			pBindedConfig_->selectNext();
			if (onValueChanged_)
			{
				onValueChanged_();
			}
		}
	}

	void ConfigOptionUIElement::onPaint()
	{
		areaShape_.setFill(isFocused() ? Color(128, 128, 128, 0.5f) : Color(64, 64, 64, 0.5f));
		areaShape_.paint(x, y, getTransform());

		// label text
		labelText_.content = label_;
		labelText_.paint(x + 16, y + 8, getWidth() - 32, originalHeight_ - 16);

		// value text
		String rawValueString = pBindedConfig_->getValueString();
		auto iter = displayMapping_.find(rawValueString);
		if (iter != displayMapping_.end())
		{
			valueText_.content = iter->second;
		}
		else
		{
			valueText_.content = rawValueString;
		}

		valueText_.paint(x + 16, y + 8, getWidth() - 32, originalHeight_ - 16);

		if (hasInfo_ && isFocused())
		{
			float height = infoTextBlock_.getHeight();
			infoTextBlock_.paint(x + 8, y + originalHeight_ + 4);
		}

		if (isLocked())
		{
			areaShape_.setFill(Color(0, 0, 0, 0.4f));
			areaShape_.paint(x, y, getTransform());
		}
	}

	void ConfigOptionUIElement::onResized()
	{
		UIElement::onResized();
		originalHeight_ = height_;
		infoTextBlock_.setMaxWidth(width_ - 16);
	}
}