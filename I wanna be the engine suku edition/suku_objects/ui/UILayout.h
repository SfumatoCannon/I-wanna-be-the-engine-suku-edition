#pragma once

#include "UIElement.h"
#include "interfaces/IFocusable.h"
#include <vector>

namespace suku
{

	template<typename T>
		requires std::is_base_of_v<UIElement, T>
	class UILayoutVertical : public UIElement
	{
	public:
		UILayoutVertical<T>(real _x, real _y, real _width = 0, real _height = 0, Room* _inRoom = nullptr) : UIElement(_x, _y, _width, _height, _inRoom), defaultSubElementWidth_(_width), defaultSubElementHeight_(_height / 4) { setUpdateId(-1); }
		
		void setDefaultSubElementSize(real _width, real _height) { defaultSubElementWidth_ = _width; defaultSubElementHeight_ = _height; }
		Vector getDefaultSubElementSize() const { return { defaultSubElementWidth_, defaultSubElementHeight_ }; }
		
		void addElement(std::shared_ptr<T> _element);
		T* make(const T& _element, real _elementWidth, real _elementHeight);
		T* make(const T& _element) { return make(_element, defaultSubElementWidth_, defaultSubElementHeight_); }
		void makeList(std::initializer_list<T> _elements, real _elementWidth, real _elementHeight);
		void makeList(std::initializer_list<T> _elements) { makeList(_elements, defaultSubElementWidth_, defaultSubElementHeight_); }
		void clear();

		void setLayoutVisible(bool _visible);

		size_t size()const { return subElements_.size(); }
		// alias
			size_t getSize()const { return size(); }
			size_t getElementCount()const { return size(); }

		virtual void onRemove() override;
		virtual void onUpdateEnd() override;
		virtual void onPaint() override { }
	protected:
		real defaultSubElementWidth_ = 0;
		real defaultSubElementHeight_ = 0;
		std::vector<std::shared_ptr<T>> subElements_;
	};

	template<typename T>
		requires std::is_base_of_v<UIElement, T> && std::is_base_of_v<IFocusable, T>
	class UILayoutVerticalSelectable : public UILayoutVertical<T>, IFocusable
	{
	public:
		UILayoutVerticalSelectable<T>(real _x, real _y, real _width = 0, real _height = 0, Room* _inRoom = nullptr) : UILayoutVertical<T>(_x, _y, _width, _height, _inRoom) { this->setUpdateId(1); }
		int getSelectedElementIndex() const { return selectedElementIndex; }

		// Implement IFocusable interface
		virtual void focus() override;
		virtual void unfocus() override;
		virtual bool isFocused() const override { return isFocused_; }

		virtual void onUpdateEnd() override;
	private:
		bool isFocused_ = false;
		int selectedElementIndex = 0;
	};
}

#include "UILayout.inl"