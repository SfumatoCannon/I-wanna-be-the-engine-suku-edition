#include "UILayout.h"
#include "../../suku_foundation/input.h"

namespace suku
{
	template<typename T>
		requires std::is_base_of_v<UIElement, T>
	void UILayoutVertical<T>::addElement(std::shared_ptr<T> _element)
	{
		if (_element->getWidth() > width_)
			width_ = _element->getWidth();
		height_ += _element->getHeight();
		subElements_.push_back(_element);
	}

	template<typename T>
		requires std::is_base_of_v<UIElement, T>
	inline T* UILayoutVertical<T>::make(const T& _element, real _elementWidth, real _elementHeight)
	{
		if (inRoom_ == nullptr)
		{
			ERRORWINDOW("Failed to create sub element because inRoom is NULL");
			return nullptr;
		}
		auto newElement = inRoom_->create<T>(_element);
		if (newElement == nullptr)
		{
			WARNINGWINDOW("Failed to create sub element");
			return nullptr;
		}
		newElement->setPaintId(paintId_);
		newElement->x = x;
		newElement->y = y + subElements_.size() * _elementHeight;
		newElement->setWidth(_elementWidth);
		newElement->setHeight(_elementHeight);
		addElement(newElement);
		return newElement.get();
	}

	template<typename T>
		requires std::is_base_of_v<UIElement, T>
	void UILayoutVertical<T>::makeList(std::initializer_list<T> _elements, real _elementWidth, real _elementHeight)
	{
		int subElementCountBefore = static_cast<int>(subElements_.size());
		int i = 0;
		if (inRoom_ == nullptr)
		{
			ERRORWINDOW("Failed to create sub element because inRoom is NULL");
			return;
		}
		for (auto& element : _elements)
		{
			auto newElement = inRoom_->create<T>(element);
			if (newElement == nullptr)
			{
				WARNINGWINDOW("Failed to create sub element");
				continue;
			}
			newElement->setPaintId(paintId_);
			newElement->x = x;
			newElement->y = y + (subElementCountBefore + i) * _elementHeight;
			newElement->setWidth(_elementWidth);
			newElement->setHeight(_elementHeight);
			addElement(newElement);
			i++;
		}
	}

	template<typename T>
		requires std::is_base_of_v<UIElement, T>
	void UILayoutVertical<T>::clear()
	{
		for (auto& element : subElements_)
		{
			if (element)
				element->remove();
		}
		subElements_.clear();
		width_ = 0;
		height_ = 0;
	}

	template<typename T>
		requires std::is_base_of_v<UIElement, T>
	inline void UILayoutVertical<T>::setLayoutVisible(bool _visible)
	{
		for (auto& element : subElements_)
		{
			if (element)
				element->visible = _visible;
		}
		visible = _visible;
	}

	template<typename T>
		requires std::is_base_of_v<UIElement, T>
	void UILayoutVertical<T>::onRemove()
	{
		clear();
	}

	template<typename T>
		requires std::is_base_of_v<UIElement, T>
	void UILayoutVertical<T>::onUpdateEnd()
	{
		bool isFirstElement = true;
		int totalY = this->y;
		for (auto& element : subElements_)
		{
			if (isFirstElement)
			{
				isFirstElement = false;
			}
			else
			{
				element->y = { totalY, Transition(0) };
			}
			totalY += element->getHeight();
		}
		setHeight(totalY - y);
	}

	template<typename T>
		requires std::is_base_of_v<UIElement, T>&& std::is_base_of_v<IFocusable, T>
	void UILayoutVerticalSelectable<T>::focus()
	{
		isFocused_ = true;
		if (this->subElements_.size() == 0)
			return;

		this->subElements_[selectedElementIndex]->focus();
	}

	template<typename T>
		requires std::is_base_of_v<UIElement, T>&& std::is_base_of_v<IFocusable, T>
	inline void UILayoutVerticalSelectable<T>::unfocus()
	{
		if (!isFocused())
			return;

		this->subElements_[selectedElementIndex]->unfocus();
		isFocused_ = false;
	}

	template<typename T>
		requires std::is_base_of_v<UIElement, T>&& std::is_base_of_v<IFocusable, T>
	inline void UILayoutVerticalSelectable<T>::onUpdateEnd()
	{
		if (isFocused())
		{
			if (input::isKeyDown(VK_DOWN))
			{
				if (selectedElementIndex < this->subElements_.size() - 1)
				{
					this->subElements_[selectedElementIndex]->unfocus();
					selectedElementIndex++;
					this->subElements_[selectedElementIndex]->focus();
				}

			}
			else if (input::isKeyDown(VK_UP))
			{
				if (selectedElementIndex > 0)
				{
					this->subElements_[selectedElementIndex]->unfocus();
					selectedElementIndex--;
					this->subElements_[selectedElementIndex]->focus();
				}
			}
		}
		UILayoutVertical<T>::onUpdateEnd();
	}
}