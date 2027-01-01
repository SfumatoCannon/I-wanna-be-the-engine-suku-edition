#include "UILayout.h"
#include <suku_foundation/input.h>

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
	inline T* UILayoutVertical<T>::make(const T& _element, const std::string& _name, real _elementWidth, real _elementHeight)
	{
		if (subElementsNameMap_.find(_name) != subElementsNameMap_.end())
		{
			WARNINGWINDOW("Failed to create sub element because name already exists: " + _name);
			return nullptr;
		}
		subElementsNameMap_[_name] = subElements_.size();
		return make(_element, _elementWidth, _elementHeight);
	}

	template<typename T>
		requires std::is_base_of_v<UIElement, T>
	inline T* UILayoutVertical<T>::make(const T& _element, const std::string& _name)
	{
		if (subElementsNameMap_.find(_name) != subElementsNameMap_.end())
		{
			WARNINGWINDOW("Failed to create sub element because name already exists: " + _name);
			return nullptr;
		}
		subElementsNameMap_[_name] = subElements_.size();
		return make(_element);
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
		subElementsNameMap_.clear();
		width_ = 0;
		height_ = 0;
	}

	template<typename T>
		requires std::is_base_of_v<UIElement, T>
	inline T* UILayoutVertical<T>::getElement(const std::string& _name) const
	{
		auto iter = subElementsNameMap_.find(_name);
		if (iter != subElementsNameMap_.end())
		{
			size_t index = iter->second;
			if (index < subElements_.size())
				return subElements_[index].get();
		}
		return nullptr;
	}

	template<typename T>
		requires std::is_base_of_v<UIElement, T>
	inline int UILayoutVertical<T>::getElementIndex(const std::string& _name) const
	{
		auto iter = subElementsNameMap_.find(_name);
		if (iter != subElementsNameMap_.end())
		{
			size_t index = iter->second;
			if (index < subElements_.size())
				return static_cast<int>(index);
		}
		return -1;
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
	inline void UILayoutVerticalSelectable<T>::lockElement(size_t _index)
	{
		size_t size = this->subElements_.size();
		if (_index >= size)
		{
			WARNINGWINDOW(std::format("Failed to lock element #{} because index is out of range", _index));
			return;
		}
		bool flag = false;
		if (selectedElementIndex_ == _index)
		{
			for (int i = 1; ; i++)
			{
				if (selectedElementIndex_ + i < size && this->subElements_[selectedElementIndex_ + i]->isLocked() == false)
				{
					selectedElementIndex_ = static_cast<int>(selectedElementIndex_) + i;
					flag = true;
					break;
				}
				if (selectedElementIndex_ - i >= 0 && this->subElements_[selectedElementIndex_ - i]->isLocked() == false)
				{
					selectedElementIndex_ = static_cast<int>(selectedElementIndex_) - i;
					flag = true;
					break;
				}

				if (selectedElementIndex_ + i >= size && selectedElementIndex_ - i < 0)
				{
					break;
				}
			}
			if (flag == false) // all elements locked
			{
				selectedElementIndex_ = -1;
			}
		}
		this->subElements_[_index]->lock();
	}

	template<typename T>
		requires std::is_base_of_v<UIElement, T>&& std::is_base_of_v<IFocusable, T>
	inline void UILayoutVerticalSelectable<T>::unlockElement(size_t _index)
	{
		size_t size = this->subElements_.size();
		if (_index >= size)
		{
			WARNINGWINDOW(std::format("Failed to unlock element #{} because index is out of range", _index));
			return;
		}
		this->subElements_[_index]->unlock();
		if (selectedElementIndex_ == -1)
		{
			selectedElementIndex_ = static_cast<int>(_index);
		}
	}

	template<typename T>
		requires std::is_base_of_v<UIElement, T>&& std::is_base_of_v<IFocusable, T>
	void UILayoutVerticalSelectable<T>::onFocus()
	{
		if (this->subElements_.size() == 0)
			return;
		if (selectedElementIndex_ == -1)
			return;
		if (this->subElements_[selectedElementIndex_]->isLocked())
		{
			selectedElementIndex_ = -1;
			for (int i = 0; i < this->subElements_.size(); i++)
			{
				if (!this->subElements_[i]->isLocked())
				{
					selectedElementIndex_ = i;
					break;
				}
			}
			if (selectedElementIndex_ == -1)
				return;
		}
		this->subElements_[selectedElementIndex_]->focus();
	}

	template<typename T>
		requires std::is_base_of_v<UIElement, T>&& std::is_base_of_v<IFocusable, T>
	inline void UILayoutVerticalSelectable<T>::onUnfocus()
	{
		if (selectedElementIndex_ == -1)
			return;
		this->subElements_[selectedElementIndex_]->unfocus();
	}

	template<typename T>
		requires std::is_base_of_v<UIElement, T>&& std::is_base_of_v<IFocusable, T>
	inline void UILayoutVerticalSelectable<T>::onUpdateEnd()
	{
		if (selectedElementIndex_ == -1)
			return;
		if (isFocused() && this->subElements_.size() > 0)
		{
			if (input::isKeyDown(input::key_code::DOWN_ARROW))
			{
				if (selectedElementIndex_ < this->subElements_.size() - 1)
				{
					int targetIndex = selectedElementIndex_ + 1;
					while (targetIndex < this->subElements_.size() && this->subElements_[targetIndex]->isLocked())
					{
						targetIndex++;
					}
					if (targetIndex < this->subElements_.size())
					{
						this->subElements_[selectedElementIndex_]->unfocus();
						selectedElementIndex_ = targetIndex;
						this->subElements_[selectedElementIndex_]->focus();
					}
				}

			}
			else if (input::isKeyDown(input::key_code::UP_ARROW))
			{
				if (selectedElementIndex_ > 0)
				{
					int targetIndex = selectedElementIndex_ - 1;
					while (targetIndex >= 0 && this->subElements_[targetIndex]->isLocked())
					{
						targetIndex--;
					}
					if (targetIndex >= 0)
					{
						this->subElements_[selectedElementIndex_]->unfocus();
						selectedElementIndex_ = targetIndex;
						this->subElements_[selectedElementIndex_]->focus();
					}
				}
			}
		}
		UILayoutVertical<T>::onUpdateEnd();
	}
}