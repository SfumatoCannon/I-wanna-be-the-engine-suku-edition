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
		T* make(const T& _element, const std::string& _name, real _elementWidth, real _elementHeight);
		T* make(const T& _element, const std::string& _name);
		T* make(const T& _element, real _elementWidth, real _elementHeight);
		T* make(const T& _element) { return make(_element, defaultSubElementWidth_, defaultSubElementHeight_); }
		void makeList(std::initializer_list<T> _elements, real _elementWidth, real _elementHeight);
		void makeList(std::initializer_list<T> _elements) { makeList(_elements, defaultSubElementWidth_, defaultSubElementHeight_); }
		void clear();

		T* getElement(size_t _index) const { return subElements_[_index].get(); }
		T* getElement(const std::string& _name) const;
		// alias
			T* getSubElement(size_t _index) const { return getElement(_index); }
			T* getSubElement(const std::string& _name) const { return getElement(_name); }
			T* operator[](size_t _index) const { return getElement(_index); }
			T* operator[](const std::string& _name) const { return getElement(_name); }
		int getElementIndex(const std::string& _name) const; // -1 -> not found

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
		std::map<std::string, size_t> subElementsNameMap_;
	};

	template<typename T>
		requires std::is_base_of_v<UIElement, T> && std::is_base_of_v<IFocusable, T>
	class UILayoutVerticalSelectable : public UILayoutVertical<T>, public FocusableBase
	{
	public:
		UILayoutVerticalSelectable<T>(real _x, real _y, real _width = 0, real _height = 0, Room* _inRoom = nullptr) : UILayoutVertical<T>(_x, _y, _width, _height, _inRoom) { this->setUpdateId(1); }
		int getSelectedElementIndex() const { return selectedElementIndex_; }

		void lockElement(size_t _index);
		void lockElement(const std::string& _name) { int elementId = this->getElementIndex(_name); if (elementId >= 0) lockElement(elementId); }
		void unlockElement(size_t _index);
		void unlockElement(const std::string& _name) { int elementId = this->getElementIndex(_name); if (elementId >= 0) unlockElement(elementId); }

		// Implement IFocusable interface
		virtual void onFocus() override;
		virtual void onUnfocus() override;

		virtual void onUpdateEnd() override;
	private:
		int selectedElementIndex_ = 0;
	};
}

#include "UILayout.inl"