#include "ConfigOptionUIElement.h"

namespace suku
{
	void ConfigOptionUIElement::onFocus()
	{
		if (hasInfo_)
			height_ = originalHeight_ + 8 + infoText_.getContentHeight(getWidth() - 16);
	}

	void ConfigOptionUIElement::onUnfocus()
	{
		height_ = originalHeight_;
	}

	void ConfigOptionUIElement::onUpdate()
	{
		if (!isFocused())
			return;

		if (input::isKeyDown(input::key_code::LEFT_ARROW))
		{
			pBindedConfig_->selectPrev();
			onValueChanged_();
		}
		else if (input::isKeyDown(input::key_code::RIGHT_ARROW))
		{
			pBindedConfig_->selectNext();
			onValueChanged_();
		}
	}

	void ConfigOptionUIElement::onPaint()
	{
		RectangleShape area(getWidth(), getHeight());
		area.setFill(isFocused() ? Color(128, 128, 128, 0.5f) : Color(64, 64, 64, 0.5f));
		area.paint(x, y, getTransform());

		// label text
		labelText_.style.setBrush(Color(255, 255, 255));
		labelText_.content = label_;
		labelText_.paint(x + 16, y + 8, getWidth() - 32, originalHeight_ - 16);

		// value text
		valueText_.style.setBrush(Color(255, 255, 255));
		valueText_.content = pBindedConfig_->getValueString();
		valueText_.paint(x + 16, y + 8, getWidth() - 32, originalHeight_ - 16);

		if (hasInfo_ && isFocused())
		{
			float height = infoText_.getContentHeight(getWidth() - 16);
			infoText_.paint(x + 16, y + originalHeight_ + 4, getWidth() - 32, height);
		}

		if (isLocked())
		{
			area.setFill(Color(0, 0, 0, 0.4f));
			area.paint(x, y, getTransform());
		}
	}
}