#pragma once
#include "suku_core/object.h"
#include <utility>

namespace suku
{
	class UIElement : public Object
	{
	public:
		UIElement(real _x = 0, real _y = 0, real _width = 32, real _height = 32, Room* _inRoom = nullptr);
		virtual void onUpdate() override;
		virtual void onPaint() override;

		real getWidth()const { return width_; }
		real getHeight()const { return height_; }
		std::pair<real, real> getSize()const { return { width_, height_ }; }

		auto setWidth(this auto& _self, real _width) { _self.width_ = _width; _self.onResized(); return &_self; }
		auto setHeight(this auto& _self, real _height) { _self.height_ = _height; _self.onResized(); return &_self; }
		auto setSize(this auto& _self, real _width, real _height) { _self.width_ = _width, _self.height_ = _height; _self.onResized(); return &_self; }

		void setTextStyle(const TextStyle& _font);
		// alias
			void setFont(const TextStyle& _font) { setTextStyle(_font); }
		
		const Shape& getArea() const { return areaShape_; }

		void setBackgroundBrush(const Brush& _brush) { backgroundBrush_ = _brush; }
		const Brush& getBackgroundBrush()const { return backgroundBrush_; }
		void setOutlineBrush(const Brush& _brush) { outlineBrush_ = _brush; }
		const Brush& getOutlineBrush()const { return outlineBrush_; }

		virtual void onResized();

		void paintArea()const;
		void paintBackground()const;
		void paintOutline()const;
	protected:
		inline static TextStyle defaultTextStyle_{ "Arial", 16, TextStyle::Weight::Bold };
		real width_, height_;
		Shape areaShape_;
		Brush backgroundBrush_ = Brush::solidColorBrush(Color(0, 0, 0, 0.3));
		Brush outlineBrush_ = Brush::emptyBrush();
		const TextStyle& textStyle_ = defaultTextStyle_;
	};
}