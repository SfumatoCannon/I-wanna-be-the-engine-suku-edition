#include "pch.h"
#include "text.h"
#include "draw_core.h"
#include "color.h"
#include <suku_foundation/file.h>
#include <dwrite_3.h>
#include <utility>

namespace
{
	D2D1_RECT_F getAreaFromPoint(float _x, float _y, suku::TextStyle::Align _align) noexcept
	{
		float wideLength = 4096.f;
		D2D1_RECT_F area;
		switch (_align)
		{
		case suku::TextStyle::Align::TopLeft:
			area = D2D1::RectF(_x, _y, _x + wideLength, _y + wideLength);
			break;
		case suku::TextStyle::Align::TopCenter:
			area = D2D1::RectF(_x - wideLength, _y, _x + wideLength, _y + wideLength);
			break;
		case suku::TextStyle::Align::TopRight:
			area = D2D1::RectF(_x - wideLength, _y, _x, _y + wideLength);
			break;
		case suku::TextStyle::Align::MiddleLeft:
			area = D2D1::RectF(_x, _y - wideLength, _x + wideLength, _y + wideLength);
			break;
		case suku::TextStyle::Align::MiddleCenter:
			area = D2D1::RectF(_x - wideLength, _y - wideLength, _x + wideLength, _y + wideLength);
			break;
		case suku::TextStyle::Align::MiddleRight:
			area = D2D1::RectF(_x - wideLength, _y - wideLength, _x, _y + wideLength);
			break;
		case suku::TextStyle::Align::BottomLeft:
			area = D2D1::RectF(_x, _y - wideLength, _x + wideLength, _y);
			break;
		case suku::TextStyle::Align::BottomCenter:
			area = D2D1::RectF(_x - wideLength, _y - wideLength, _x + wideLength, _y);
			break;
		case suku::TextStyle::Align::BottomRight:
			area = D2D1::RectF(_x - wideLength, _y - wideLength, _x, _y);
			break;
		default:
			area = D2D1_RECT_F();
			break;
		}
		return area;
	}
}

namespace suku
{
	TextStyle::TextStyle(const String& _fontName, TextStyle::Weight _fontWeight, TextStyle::ItalicType _fontStyle, TextStyle::Stretch _fontStretch)
		: TextStyle(_fontName, 16.0f, _fontWeight, _fontStyle, _fontStretch)
	{}

	TextStyle::TextStyle(const String & _fontName, const String & _localUrl, TextStyle::Weight _fontWeight, TextStyle::ItalicType _fontStyle, TextStyle::Stretch _fontStretch)
		: TextStyle(_fontName, _localUrl, 16.0f, _fontWeight, _fontStyle, _fontStretch)
	{}
	
	TextStyle::TextStyle(const String& _fontName, float _size,
		TextStyle::Align _textAlign, TextStyle::WrapOption _wrapOption)
		: fontName_(_fontName), size_(_size), brush_()
	{
		pTextFormat_ = graphics_core::TextFactoryGlobal::createTextFormat(_fontName, _size);
		setTextAlign(_textAlign);
		setTextWrapOption(_wrapOption);
	}

	TextStyle::TextStyle(const String& _fontName, float _size,
		TextStyle::Weight _fontWeight, TextStyle::ItalicType _fontStyle, TextStyle::Stretch _fontStretch, TextStyle::Align _textAlign, TextStyle::WrapOption _wrapOption)
		: fontName_(_fontName), size_(_size), brush_()
	{
		pTextFormat_ = graphics_core::TextFactoryGlobal::createTextFormat(_fontName, _size,
			static_cast<DWRITE_FONT_WEIGHT>(_fontWeight),
			static_cast<DWRITE_FONT_STYLE>(_fontStyle),
			static_cast<DWRITE_FONT_STRETCH>(_fontStretch));
		setTextAlign(_textAlign);
		setTextWrapOption(_wrapOption);
	}

	TextStyle::TextStyle(const String& _fontName, const String& _localUrl, float _size,
		TextStyle::Align _textAlign, TextStyle::WrapOption _wrapOption)
		: fontName_(_fontName), size_(_size), brush_()
	{
		pTextFormat_ = graphics_core::TextFactoryGlobal::createTextFormat(_fontName, _localUrl, _size);
		setTextAlign(_textAlign);
		setTextWrapOption(_wrapOption);
	}

	TextStyle::TextStyle(const String& _fontName, const String& _localUrl, float _size,
		TextStyle::Weight _fontWeight, TextStyle::ItalicType _fontStyle, TextStyle::Stretch _fontStretch, TextStyle::Align _textAlign, TextStyle::WrapOption _wrapOption)
		: fontName_(_fontName), size_(_size), brush_(), source_(_localUrl)
	{
		pTextFormat_ = graphics_core::TextFactoryGlobal::createTextFormat(_fontName, _localUrl, _size,
			static_cast<DWRITE_FONT_WEIGHT>(_fontWeight),
			static_cast<DWRITE_FONT_STYLE>(_fontStyle),
			static_cast<DWRITE_FONT_STRETCH>(_fontStretch));
		setTextAlign(_textAlign);
		setTextWrapOption(_wrapOption);
	}

	TextStyle::TextStyle(const String& _fontName, const String& _localUrl, const String& _localeName, float _size, 
		TextStyle::Align _textAlign, TextStyle::WrapOption _wrapOption)
		: fontName_(_fontName), size_(_size), brush_(), source_(_localUrl)
	{
		pTextFormat_ = graphics_core::TextFactoryGlobal::createTextFormat(_fontName, _localUrl, _localeName, _size);
		setTextAlign(_textAlign);
		setTextWrapOption(_wrapOption);
	}

	TextStyle::TextStyle(const String& _fontName, const String& _localUrl, const String& _localeName, float _size,
		TextStyle::Weight _fontWeight, TextStyle::ItalicType _fontStyle, TextStyle::Stretch _fontStretch, TextStyle::Align _textAlign, TextStyle::WrapOption _wrapOption)
		: fontName_(_fontName), size_(_size), brush_(), source_(_localUrl)
	{
		pTextFormat_ = graphics_core::TextFactoryGlobal::createTextFormat(_fontName, _localUrl, _localeName, _size,
			static_cast<DWRITE_FONT_WEIGHT>(_fontWeight),
			static_cast<DWRITE_FONT_STYLE>(_fontStyle),
			static_cast<DWRITE_FONT_STRETCH>(_fontStretch));
		setTextAlign(_textAlign);
		setTextWrapOption(_wrapOption);
	}

	TextStyle::TextStyle(const TextStyle& _other, float _size, TextStyle::Align _textAlign, TextStyle::WrapOption _wrapOption)
		: TextStyle(_other.getFontName(), _other.getSource(), _size,
			_textAlign, _wrapOption)
	{}

	TextStyle::TextStyle(const TextStyle& _other, float _size, TextStyle::Weight _fontWeight, TextStyle::ItalicType _fontStyle, TextStyle::Stretch _fontStretch, TextStyle::Align _textAlign, TextStyle::WrapOption _wrapOption)
		: TextStyle(_other.getFontName(), _other.getSource(), _size,
			_fontWeight, _fontStyle, _fontStretch, _textAlign, _wrapOption)
	{}

	void TextStyle::registerLocalFont(const String& _fontName, const String& _localUrl, const String& _localeName)
	{
		graphics_core::TextFactoryGlobal::addLocalFontCollection(_localUrl, _fontName, _localeName);
	}

	void TextStyle::setTextAlign(TextStyle::Align _textAlign)
	{
		if (!pTextFormat_)
			return;
		textAlign_ = _textAlign;
		graphics_core::TextFactoryGlobal::setTextFormatAlign(pTextFormat_, _textAlign);
	}

	void TextStyle::setTextWrapOption(TextStyle::WrapOption _option)
	{
		textWrapOption_ = _option;
		pTextFormat_->SetWordWrapping(static_cast<DWRITE_WORD_WRAPPING>(_option));
	}

	void TextStyle::paint(String _text, Transform _transform)const
	{
		paint(_text, 0, 0, _transform);
	}

	void TextStyle::paint(String _text, float _x, float _y, Transform _transform)const
	{
		if (brush_.isValid())
		{
			paint(_text, _x, _y, brush_, _transform);
		}
		else
		{
			paint(_text, _x, _y, Brush::defaultBrush(), _transform);
		}
	}

	void TextStyle::paint(String _text, float _x, float _y, const Brush& _brush, Transform _transform)const
	{
		if (textAlign_ == TextStyle::Align::TopFill || textAlign_ == TextStyle::Align::MiddleFill || textAlign_ == TextStyle::Align::BottomFill)
		{
			ERRORWINDOW("A fill property was set in the textAlign. You should assign the size of the text box.");
			return;
		}
		D2D1_RECT_F textBoxArea = getAreaFromPoint(_x, _y, textAlign_);

		graphics_core::setPaintingTransform(_transform);		
		graphics_core::drawText(_text.wstr(), pTextFormat_, textBoxArea, _brush.getD2DBrush());
	}

	void TextStyle::paint(String _text, float _x, float _y, float _width, float _height, Transform _transform)const
	{
		if (brush_.isValid())
		{
			paint(_text, _x, _y, _width, _height, brush_, _transform);
		}
		else
		{
			paint(_text, _x, _y, _width, _height, Brush::defaultBrush(), _transform);
		}
	}

	void TextStyle::paint(String _text, float _x, float _y, float _width, float _height, const Brush& _brush, Transform _transform)const
	{
		graphics_core::setPaintingTransform(_transform);
		graphics_core::drawText(_text.wstr(), pTextFormat_, D2D1::RectF(_x, _y, _x + _width, _y + _height), _brush.getD2DBrush());
	}

	void TextStyle::paint(String _text, float _x, float _y, TextStyle::Align _align, Transform _transform) const
	{
		if (brush_.isValid())
		{
			paint(_text, _x, _y, _align, brush_, _transform);
		}
		else
		{
			paint(_text, _x, _y, _align, Brush::defaultBrush(), _transform);
		}
	}

	void TextStyle::paint(String _text, float _x, float _y, TextStyle::Align _align, const Brush& _brush, Transform _transform) const
	{
		if (_align == TextStyle::Align::TopFill || _align == TextStyle::Align::MiddleFill || _align == TextStyle::Align::BottomFill)
		{
			ERRORWINDOW("A fill property was set in the textAlign. You should assign the size of the text box.");
			return;
		}
		D2D1_RECT_F textBoxArea = getAreaFromPoint(_x, _y, _align);
		ComPtr<IDWriteTextFormat> format = pTextFormat_;
		graphics_core::TextFactoryGlobal::setTextFormatAlign(format, _align);

		graphics_core::setPaintingTransform(_transform);
		graphics_core::drawText(_text.wstr(), format, textBoxArea, _brush.getD2DBrush());

		graphics_core::TextFactoryGlobal::setTextFormatAlign(format, textAlign_);
	}

	void TextStyle::paint(String _text, float _x, float _y, float _width, float _height, TextStyle::Align _align, Transform _transform) const
	{
		if (brush_.isValid())
		{
			paint(_text, _x, _y, _width, _height, _align, brush_, _transform);
		}
		else
		{
			paint(_text, _x, _y, _width, _height, _align, Brush::defaultBrush(), _transform);
		}
	}

	void TextStyle::paint(String _text, float _x, float _y, float _width, float _height, TextStyle::Align _align, const Brush& _brush, Transform _transform) const
	{
		if (_align == TextStyle::Align::TopFill || _align == TextStyle::Align::MiddleFill || _align == TextStyle::Align::BottomFill)
		{
			ERRORWINDOW("A fill property was set in the textAlign. You should assign the size of the text box.");
			return;
		}

		ComPtr<IDWriteTextFormat> format = pTextFormat_;
		graphics_core::TextFactoryGlobal::setTextFormatAlign(format, _align);

		graphics_core::setPaintingTransform(_transform);
		graphics_core::drawText(_text.wstr(), format, D2D1::RectF(_x, _y, _x + _width, _y + _height), _brush.getD2DBrush());

		graphics_core::TextFactoryGlobal::setTextFormatAlign(format, textAlign_);
	}

	namespace graphics_core
	{
		ComPtr<IDWriteTextFormat> TextFactoryGlobal::createTextFormat(const String& _fontName, float _size, DWRITE_FONT_WEIGHT _fontWeight, DWRITE_FONT_STYLE _fontStyle, DWRITE_FONT_STRETCH _fontStretch)
		{
			ComPtr<IDWriteTextFormat> pTextFormat = nullptr;
			HRESULT hr = getDWriteFactory()->CreateTextFormat(
				_fontName.wstr(),
				nullptr,
				_fontWeight,
				_fontStyle,
				_fontStretch,
				_size,
				L"",
				pTextFormat.GetAddressOf()
			);
			return pTextFormat;
		}

		ComPtr<IDWriteTextFormat> TextFactoryGlobal::createTextFormat(const String& _fontName, const String& _localUrl, float _size, DWRITE_FONT_WEIGHT _fontWeight, DWRITE_FONT_STYLE _fontStyle, DWRITE_FONT_STRETCH _fontStretch)
		{
			if (_localUrl.isEmpty())
			{
				return createTextFormat(_fontName, _size, _fontWeight, _fontStyle, _fontStretch);
			}

			String url = filesystem::absolutePath(_localUrl);
			if (localFontCollectionMap_.find(_fontName) == localFontCollectionMap_.end())
			{
				if (!addLocalFontCollection(url, _fontName))
				{
					ERRORWINDOW_GLOBAL("Failed to add local font collection: \"" + _fontName + L"\" (" + _localUrl + L")");
					return nullptr;
				}
			}

			String actualFamilyName = localFontCollectionMap_[_fontName].first;
			auto& pFontCollection = localFontCollectionMap_[_fontName].second;


			ComPtr<IDWriteTextFormat> textFormat;
			HRESULT hr = getDWriteFactory()->CreateTextFormat(
				actualFamilyName.wstr(),
				pFontCollection.Get(),
				_fontWeight,
				_fontStyle,
				_fontStretch,
				_size,
				L"",
				textFormat.GetAddressOf()
			);

			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to create text format for local font: \"" + _fontName + L"\" (" + _localUrl + L")");
				return nullptr;
			}

			return textFormat;
		}

		ComPtr<IDWriteTextFormat> TextFactoryGlobal::createTextFormat(const String& _fontName, const String& _localUrl, const String& _localeName, float _size, DWRITE_FONT_WEIGHT _fontWeight, DWRITE_FONT_STYLE _fontStyle, DWRITE_FONT_STRETCH _fontStretch)
		{
			String url = filesystem::absolutePath(_localUrl);
			if (localFontCollectionMap_.find(_fontName) == localFontCollectionMap_.end())
			{
				if (!addLocalFontCollection(url, _fontName, _localeName))
				{
					ERRORWINDOW_GLOBAL("Failed to add local font collection: \"" + _fontName + L"\" (" + _localUrl + L")");
					return nullptr;
				}
			}

			String actualFamilyName = localFontCollectionMap_[_fontName].first;
			auto& pFontCollection = localFontCollectionMap_[_fontName].second;


			ComPtr<IDWriteTextFormat> textFormat;
			HRESULT hr = getDWriteFactory()->CreateTextFormat(
				actualFamilyName.wstr(),
				pFontCollection.Get(),
				_fontWeight,
				_fontStyle,
				_fontStretch,
				_size,
				L"",
				textFormat.GetAddressOf()
			);

			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to create text format for local font: \"" + _fontName + L"\" (" + _localUrl + L")");
				return nullptr;
			}

			return textFormat;
		}

		void TextFactoryGlobal::setTextFormatAlign(ComPtr<IDWriteTextFormat>& _format, TextStyle::Align _textAlign)
		{		// Horizonal
			switch (_textAlign)
			{
			case TextStyle::Align::TopLeft: case TextStyle::Align::MiddleLeft: case TextStyle::Align::BottomLeft:
				_format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
				break;
			case TextStyle::Align::TopCenter: case TextStyle::Align::MiddleCenter: case TextStyle::Align::BottomCenter:
				_format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
				break;
			case TextStyle::Align::TopRight: case TextStyle::Align::MiddleRight: case TextStyle::Align::BottomRight:
				_format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
				break;
			case TextStyle::Align::TopFill: case TextStyle::Align::MiddleFill: case TextStyle::Align::BottomFill:
				_format->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_JUSTIFIED);
				break;
			default:
				break;
			}
			// Vertical
			switch (_textAlign)
			{
			case TextStyle::Align::TopLeft: case TextStyle::Align::TopCenter: case TextStyle::Align::TopRight: case TextStyle::Align::TopFill:
				_format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
				break;
			case TextStyle::Align::MiddleLeft: case TextStyle::Align::MiddleCenter: case TextStyle::Align::MiddleRight: case TextStyle::Align::MiddleFill:
				_format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
				break;
			case TextStyle::Align::BottomLeft: case TextStyle::Align::BottomCenter: case TextStyle::Align::BottomRight: case TextStyle::Align::BottomFill:
				_format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_FAR);
				break;
			default:
				break;
			}
		}

		bool TextFactoryGlobal::addLocalFontCollection(const String& _localUrl, const String& _fontName, const String& _localeName)
		{
			ComPtr<IDWriteFontCollection1> pFontCollection = nullptr;
			ComPtr<IDWriteFontFile> pFontFile;
			String url = filesystem::absolutePath(_localUrl);

			IDWriteFactory* pFactory = getDWriteFactory();
			ComPtr<IDWriteFactory5> pFactory5;
			HRESULT hr = pFactory->QueryInterface(__uuidof(IDWriteFactory5),
				reinterpret_cast<void**>(pFactory5.GetAddressOf()));
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to query IDWriteFactory5 interface.");
				return false;
			}

			ComPtr<IDWriteFontSetBuilder1> fontSetBuilder;
			hr = pFactory5->CreateFontSetBuilder(
				fontSetBuilder.GetAddressOf()
			);
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to create font set builder.");
				return false;
			}

			ComPtr<IDWriteFontFile> fontFile;
			hr = pFactory->CreateFontFileReference(
				_localUrl.wstr(),
				nullptr,
				fontFile.GetAddressOf()
			);
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to create font file reference.");
				return false;
			}

			hr = fontSetBuilder->AddFontFile(
				fontFile.Get()
			);
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to add font file to font set builder.");
				return false;
			}

			ComPtr<IDWriteFontSet> fontSet;
			hr = fontSetBuilder->CreateFontSet(
				fontSet.GetAddressOf()
			);
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to create font set.");
				return false;
			}

			hr = pFactory5->CreateFontCollectionFromFontSet(
				fontSet.Get(),
				pFontCollection.GetAddressOf()
			);
			if (FAILED(hr))
			{
				ERRORWINDOW_GLOBAL("Failed to create font collection from font set.");
				return false;
			}

			UINT32 familyCount = pFontCollection->GetFontFamilyCount();
			if (familyCount == 0)
			{
				ERRORWINDOW_GLOBAL("No font families found in local font collection: \"" + _fontName + L"\" (" + _localUrl + L")");
				return false;
			}

			ComPtr<IDWriteFontFamily> pFamily;
			hr = pFontCollection->GetFontFamily(0, pFamily.GetAddressOf());
			if (FAILED(hr) || !pFamily)
			{
				ERRORWINDOW_GLOBAL("Failed to get font family from local collection: \"" + _fontName + L"\" (" + _localUrl + L")");
				return false;
			}

			ComPtr<IDWriteLocalizedStrings> familyNames;
			hr = pFamily->GetFamilyNames(familyNames.GetAddressOf());
			if (FAILED(hr) || !familyNames)
			{
				ERRORWINDOW_GLOBAL("Failed to get family names from font family: \"" + _fontName + L"\" (" + _localUrl + L")");
				return false;
			}

			UINT32 nameIndex = 0;
			BOOL exists = FALSE;
			familyNames->FindLocaleName(_localeName.wstr(), &nameIndex, &exists);
			if (!exists)
			{
				WARNINGWINDOW_GLOBAL("Locale name \"" + _localeName + L"\" not found for font family: \"" + _fontName + L"\" (" + _localUrl + L"). Using default locale.");
				nameIndex = 0;
			}

			UINT32 nameLength = 0;
			familyNames->GetStringLength(nameIndex, &nameLength);
			std::wstring actualFamilyName(nameLength + 1, L'\0');
			familyNames->GetString(nameIndex, &actualFamilyName[0], nameLength + 1);

			localFontCollectionMap_[_fontName] = std::make_pair(String(actualFamilyName), pFontCollection);
			return true;
		}

		TextFactoryGlobal::TextFactoryGlobal()
		{
			DWriteCreateFactory(
				DWRITE_FACTORY_TYPE_SHARED,
				__uuidof(IDWriteFactory),
				reinterpret_cast<IUnknown**>(pDWriteFactory_.GetAddressOf())
			);
		}
	}

	Text::Text(const TextStyle& _textStyle) : style(_textStyle)
	{
	}

	Text::Text(String _content, const TextStyle& _textStyle) : content(_content), style(_textStyle)
	{
	}

	Text::Text(String _content) : content(_content), style(TextStyle(L"Arial", 16.0f))
	{
	}

	void Text::paint(float _x, float _y, Transform _transform)
	{
		style.paint(content, _x, _y, _transform);
	}

	void Text::paint(float _x, float _y, float _width, float _height, Transform _transform)
	{
		style.paint(content, _x, _y, _width, _height, _transform);
	}

	TextBlock::TextBlock(const Text& _text, float _maxWidth)
	{
		auto wstr = _text.content.wstr();
		graphics_core::TextFactoryGlobal::getDWriteFactory()->CreateTextLayout(
			wstr,
			static_cast<UINT32>(wcslen(wstr)),
			 _text.style.getDWriteTextFormat().Get(),
			_maxWidth,
			FLT_MAX,
			&pTextLayout_
		);
		pTextLayout_->GetMetrics(&textMetrics_);
		brush_ = _text.style.getBrush();
	}

	TextBlock::TextBlock(const Text& _text, float _maxWidth, float _maxHeight)
	{
		auto wstr = _text.content.wstr();
		graphics_core::TextFactoryGlobal::getDWriteFactory()->CreateTextLayout(
			wstr,
			static_cast<UINT32>(wcslen(wstr)),
			_text.style.getDWriteTextFormat().Get(),
			_maxWidth,
			_maxHeight,
			&pTextLayout_
		);
		pTextLayout_->GetMetrics(&textMetrics_);
		brush_ = _text.style.getBrush();
	}

	float TextBlock::getWidth()const
	{
		return textMetrics_.width;
	}

	float TextBlock::getHeight()const
	{
		return textMetrics_.height;
	}

	int TextBlock::getLineCount()const
	{
		return textMetrics_.lineCount;
	}

	void TextBlock::setMaxWidth(float _maxWidth)
	{
		pTextLayout_->SetMaxWidth(_maxWidth);
		pTextLayout_->GetMetrics(&textMetrics_);
	}

	void TextBlock::setMaxHeight(float _maxHeight)
	{
		pTextLayout_->SetMaxHeight(_maxHeight);
		pTextLayout_->GetMetrics(&textMetrics_);
	}

	void TextBlock::paint(float _x, float _y, Transform _transform)
	{
		graphics_core::setPaintingTransform(_transform);
		if (brush_.isValid())
		{
			graphics_core::drawTextLayout({ _x, _y }, pTextLayout_, brush_.getD2DBrush());
		}
		else
		{
			graphics_core::drawTextLayout({ _x, _y }, pTextLayout_, Brush::defaultBrush().getD2DBrush());
		}
	}
}