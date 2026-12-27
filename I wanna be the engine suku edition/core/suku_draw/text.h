#pragma once
#include <suku_foundation/suku_string.h>
#include <dwrite.h>
#include <wrl/client.h>
#include "color.h"
#include "transform.h"
#include "brush.h"
#include <map>
#include <utility>

namespace suku
{
	using Microsoft::WRL::ComPtr;

	class TextStyle
	{
	public:
		enum class Align
		{
			TopLeft,
			TopCenter,
			TopRight,
			TopFill,
			MiddleLeft,
			MiddleCenter,
			MiddleRight,
			MiddleFill,
			BottomLeft,
			BottomCenter,
			BottomRight,
			BottomFill
		};

		enum class WrapOption
		{
			NoWrap = DWRITE_WORD_WRAPPING_NO_WRAP,
			Wrap = DWRITE_WORD_WRAPPING_CHARACTER,
			WrapWord = DWRITE_WORD_WRAPPING_WRAP,
		};

		enum class Weight
		{
			Thin = DWRITE_FONT_WEIGHT_THIN,
			ExtraLight = DWRITE_FONT_WEIGHT_EXTRA_LIGHT,
			Light = DWRITE_FONT_WEIGHT_LIGHT,
			SemiLight = DWRITE_FONT_WEIGHT_SEMI_LIGHT,
			Normal = DWRITE_FONT_WEIGHT_NORMAL,
			Medium = DWRITE_FONT_WEIGHT_MEDIUM,
			SemiBold = DWRITE_FONT_WEIGHT_SEMI_BOLD,
			Bold = DWRITE_FONT_WEIGHT_BOLD,
			ExtraBold = DWRITE_FONT_WEIGHT_EXTRA_BOLD,
			Black = DWRITE_FONT_WEIGHT_BLACK,
			ExtraBlack = DWRITE_FONT_WEIGHT_EXTRA_BLACK
		};

		enum class ItalicType
		{
			None = DWRITE_FONT_STYLE_NORMAL,
			Oblique = DWRITE_FONT_STYLE_OBLIQUE,
			Italic = DWRITE_FONT_STYLE_ITALIC
		};

		enum class Stretch
		{
			UltraCondensed = DWRITE_FONT_STRETCH_ULTRA_CONDENSED,
			ExtraCondensed = DWRITE_FONT_STRETCH_EXTRA_CONDENSED,
			Condensed = DWRITE_FONT_STRETCH_CONDENSED,
			SemiCondensed = DWRITE_FONT_STRETCH_SEMI_CONDENSED,
			Normal = DWRITE_FONT_STRETCH_NORMAL,
			SemiExpanded = DWRITE_FONT_STRETCH_SEMI_EXPANDED,
			Expanded = DWRITE_FONT_STRETCH_EXPANDED,
			ExtraExpanded = DWRITE_FONT_STRETCH_EXTRA_EXPANDED,
			UltraExpanded = DWRITE_FONT_STRETCH_ULTRA_EXPANDED
		};

		TextStyle(const String& _fontName,
			TextStyle::Weight _fontWeight = TextStyle::Weight::Normal,
			TextStyle::ItalicType _fontStyle = TextStyle::ItalicType::None,
			TextStyle::Stretch _fontStretch = TextStyle::Stretch::Normal);
		TextStyle(const String& _fontName, const String& _localUrl,
			TextStyle::Weight _fontWeight = TextStyle::Weight::Normal,
			TextStyle::ItalicType _fontStyle = TextStyle::ItalicType::None,
			TextStyle::Stretch _fontStretch = TextStyle::Stretch::Normal);

		TextStyle(const String& _fontName, float _size,
			TextStyle::Align _textAlign = TextStyle::Align::TopLeft,
			TextStyle::WrapOption _wrapOption = TextStyle::WrapOption::Wrap);
		TextStyle(const String& _fontName, float _size,
			TextStyle::Weight _fontWeight, TextStyle::ItalicType _fontStyle = TextStyle::ItalicType::None, TextStyle::Stretch _fontStretch = TextStyle::Stretch::Normal,
			TextStyle::Align _textAlign = TextStyle::Align::TopLeft,
			TextStyle::WrapOption _wrapOption = TextStyle::WrapOption::Wrap);
		TextStyle(const String& _fontName, const String& _localUrl, float _size,
			TextStyle::Align _textAlign = TextStyle::Align::TopLeft,
			TextStyle::WrapOption _wrapOption = TextStyle::WrapOption::Wrap);
		TextStyle(const String& _fontName, const String& _localUrl, float _size,
			TextStyle::Weight _fontWeight, TextStyle::ItalicType _fontStyle = TextStyle::ItalicType::None, TextStyle::Stretch _fontStretch = TextStyle::Stretch::Normal,
			TextStyle::Align _textAlign = TextStyle::Align::TopLeft,
			TextStyle::WrapOption _wrapOption = TextStyle::WrapOption::Wrap);
		TextStyle(const String& _fontName, const String& _localUrl, const String& _localeName, float _size,
			TextStyle::Align _textAlign = TextStyle::Align::TopLeft,
			TextStyle::WrapOption _wrapOption = TextStyle::WrapOption::Wrap);
		TextStyle(const String& _fontName, const String& _localUrl, const String& _localeName, float _size,
			TextStyle::Weight _fontWeight, TextStyle::ItalicType _fontStyle = TextStyle::ItalicType::None, TextStyle::Stretch _fontStretch = TextStyle::Stretch::Normal,
			TextStyle::Align _textAlign = TextStyle::Align::TopLeft,
			TextStyle::WrapOption _wrapOption = TextStyle::WrapOption::Wrap);

		TextStyle(const TextStyle& _other, float _size,
			TextStyle::Align _textAlign = TextStyle::Align::TopLeft,
			TextStyle::WrapOption _wrapOption = TextStyle::WrapOption::Wrap);
		TextStyle(const TextStyle& _other, float _size,
			TextStyle::Weight _fontWeight, TextStyle::ItalicType _fontStyle = TextStyle::ItalicType::None, TextStyle::Stretch _fontStretch = TextStyle::Stretch::Normal,
			TextStyle::Align _textAlign = TextStyle::Align::TopLeft,
			TextStyle::WrapOption _wrapOption = TextStyle::WrapOption::Wrap);

		const String& getFontName()const { return fontName_; }
		const String& getSource()const { return source_; }

		static void registerLocalFont(const String& _fontName, const String& _localUrl, const String& _localeName = "en-us");

		void setTextAlign(TextStyle::Align _textAlign);
		TextStyle::Align getTextAlign() { return textAlign_; }
		void setTextWrapOption(TextStyle::WrapOption _option);
		TextStyle::WrapOption getTextWrapOption() { return textWrapOption_; }

		ComPtr<IDWriteTextFormat> getDWriteTextFormat() const { return pTextFormat_; }

		void paint(String _text, Transform _transform = Transform())const;
		void paint(String _text, float _x, float _y, Transform _transform = Transform())const;
		void paint(String _text, float _x, float _y, const Brush& _brush, Transform _transform = Transform())const;
		void paint(String _text, float _x, float _y, float _width, float _height, Transform _transform = Transform())const;
		void paint(String _text, float _x, float _y, float _width, float _height, const Brush& _brush, Transform _transform = Transform())const;
		void paint(String _text, float _x, float _y, TextStyle::Align _align, Transform _transform = Transform())const;
		void paint(String _text, float _x, float _y, TextStyle::Align _align, const Brush& _brush, Transform _transform = Transform())const;
		void paint(String _text, float _x, float _y, float _width, float _height, TextStyle::Align _align, Transform _transform = Transform())const;
		void paint(String _text, float _x, float _y, float _width, float _height, TextStyle::Align _align, const Brush& _brush, Transform _transform = Transform())const;

		void setBrush(const Brush& _brush) { brush_ = _brush; }
		const Brush& getBrush()const { return brush_; }

	private:
		String fontName_;
		String source_;
		float size_;
		ComPtr<IDWriteTextFormat> pTextFormat_;
		Brush brush_;
		TextStyle::Align textAlign_;
		TextStyle::WrapOption textWrapOption_;
	};

	class Text
	{
	public:
		Text(const TextStyle& _textStyle);
		Text(String _content, const TextStyle& _textStyle);
		Text(String _content);

		TextStyle style;
		String content;

		void setStyle(const TextStyle& _textStyle) { style = _textStyle; }

		void paint(float _x, float _y, Transform _transform = Transform());
		void paint(float _x, float _y, float _width, float _height, Transform _transform = Transform());

	private:
	};

	class TextBlock
	{
	public:
		TextBlock(const Text& _text, float _maxWidth);
		TextBlock(const Text& _text, float _maxWidth, float _maxHeight);
		TextBlock(const String& _content, const TextStyle& _style, float _maxWidth) : TextBlock(Text(_content, _style), _maxWidth) {}
		TextBlock(const String& _content, const TextStyle& _style, float _maxWidth, float _maxHeight) : TextBlock(Text(_content, _style), _maxWidth, _maxHeight) {}

		float getWidth()const;
		float getHeight()const;
		int getLineCount()const;

		void setMaxWidth(float _maxWidth);
		void setMaxHeight(float _maxHeight);

		void setBrush(const Brush& _brush) { brush_ = _brush; }
		const Brush& getBrush()const { return brush_; }

		void paint(float _x, float _y, Transform _transform = Transform());
	private:
		Brush brush_;
		ComPtr<IDWriteTextLayout> pTextLayout_;
		DWRITE_TEXT_METRICS textMetrics_;
	};

	namespace graphics_core
	{
		class TextFactoryGlobal
		{
		public:
			static IDWriteFactory* getDWriteFactory()
			{
				static TextFactoryGlobal instance;
				return instance.pDWriteFactory_.Get();
			}
			TextFactoryGlobal(const TextFactoryGlobal&) = delete;
			TextFactoryGlobal& operator=(const TextFactoryGlobal&) = delete;

			static ComPtr<IDWriteTextFormat> createTextFormat(
				const String& _fontName, float _size,
				DWRITE_FONT_WEIGHT _fontWeight = DWRITE_FONT_WEIGHT_NORMAL,
				DWRITE_FONT_STYLE _fontStyle = DWRITE_FONT_STYLE_NORMAL,
				DWRITE_FONT_STRETCH _fontStretch = DWRITE_FONT_STRETCH_NORMAL
			);
			static ComPtr<IDWriteTextFormat> createTextFormat(
				const String& _fontName, const String& _localUrl, float _size,
				DWRITE_FONT_WEIGHT _fontWeight = DWRITE_FONT_WEIGHT_NORMAL,
				DWRITE_FONT_STYLE _fontStyle = DWRITE_FONT_STYLE_NORMAL,
				DWRITE_FONT_STRETCH _fontStretch = DWRITE_FONT_STRETCH_NORMAL
			);
			static ComPtr<IDWriteTextFormat> createTextFormat(
				const String& _fontName, const String& _localUrl, const String& _localeName, float _size,
				DWRITE_FONT_WEIGHT _fontWeight = DWRITE_FONT_WEIGHT_NORMAL,
				DWRITE_FONT_STYLE _fontStyle = DWRITE_FONT_STYLE_NORMAL,
				DWRITE_FONT_STRETCH _fontStretch = DWRITE_FONT_STRETCH_NORMAL
			);
			static void setTextFormatAlign(
				ComPtr<IDWriteTextFormat>& _format,
				TextStyle::Align _textAlign
			);

			static bool addLocalFontCollection(const String& _localUrl, const String& _fontName, const String& _localeName = "en-us");

		private:
			TextFactoryGlobal();
			ComPtr<IDWriteFactory> pDWriteFactory_ = nullptr;
			inline static std::map<String, std::pair<String, ComPtr<IDWriteFontCollection>>> localFontCollectionMap_;
		};
	}
}