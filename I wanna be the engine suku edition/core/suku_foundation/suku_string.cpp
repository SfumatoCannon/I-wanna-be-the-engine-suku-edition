#include "suku_string.h"
#include <Windows.h>
#include <utility>

namespace suku
{
	std::wstring String::toWString() const
	{
		return value_;
	}

	std::string String::toString() const
	{
		return getMultiByteString(value_.c_str());
	}

	String::String(const char* _string) : value_(getWideString(_string))
	{}

	String::String(const std::string& _string) : value_(getWideString(_string.c_str()))
	{}

	String::String(const wchar_t* _wstring)
	{
		if (_wstring)
			value_ = _wstring;
		else
			value_ = L"";
	}

	void String::clear()
	{
		value_.clear();
	}

	bool String::isEmpty() const
	{
		return value_.empty();
	}

	String String::operator+(const String& _other) const
	{
		return String(value_ + _other.value_);
	}

	String String::operator+(const char* _string) const
	{
		return String(value_ + getWideString(_string));
	}

	String String::operator+(const wchar_t* _wstring) const
	{
		return String(value_ + (_wstring ? _wstring : L""));
	}

	String String::operator+(const std::string& _string) const
	{
		return String(value_ + getWideString(_string.c_str()));
	}

	String String::operator+(const std::wstring& _wstring) const
	{
		return String(value_ + _wstring);
	}

	String& String::operator+=(const String& _other)
	{
		value_ += _other.value_;
		return *this;
	}

	String& String::operator+=(const char* _string)
	{
		value_ += getWideString(_string);
		return *this;
	}

	String& String::operator+=(const wchar_t* _wstring)
	{
		if (_wstring)
			value_ += _wstring;
		return *this;
	}

	String& String::operator+=(const std::string& _string)
	{
		value_ += getWideString(_string.c_str());
		return *this;
	}

	String& String::operator+=(const std::wstring& _wstring)
	{
		value_ += _wstring;
		return *this;
	}

	String operator+(const char* _string1, const String& _string2)
	{
		String result(_string1);
		result += _string2;
		return result;
	}

	String operator+(const wchar_t* _string1, const String& _string2)
	{
		String result(_string1);
		result += _string2;
		return result;
	}

	String operator+(std::string _string1, const String& _string2)
	{
		String result(_string1);
		result += _string2;
		return result;
	}

	String operator+(std::wstring _string1, const String& _string2)
	{
		String result(std::move(_string1));
		result += _string2;
		return result;
	}

	String getFileTypeFromURL(const String& _url)
	{
		const std::wstring value = _url.toWString();
		const size_t dot = value.find_last_of(L'.');
		if (dot == std::wstring::npos || dot == value.size() - 1)
			return String();
		return String(value.substr(dot + 1));
	}

	wchar_t getWideChar(char _multiByteChar)
	{
		return wchar_t(_multiByteChar);
	}

	char getMultiByteChar(wchar_t _wideChar)
	{
		return char(_wideChar);
	}

	std::wstring getWideString(const char* _multiByteString)
	{
		if (!_multiByteString)
			return {};

		const int length = MultiByteToWideChar(CP_ACP, 0, _multiByteString, -1, nullptr, 0);
		if (length <= 0)
			return {};

		std::wstring result(static_cast<size_t>(length), L'\0');
		const int convertedLength = MultiByteToWideChar(
			CP_ACP, 0, _multiByteString, -1, result.data(), length);
		if (convertedLength <= 0)
			return {};
		result.resize(static_cast<size_t>(convertedLength - 1));
		return result;
	}

	std::string getMultiByteString(const wchar_t* _wideString)
	{
		if (!_wideString)
			return {};

		const int length = WideCharToMultiByte(CP_ACP, 0, _wideString, -1, nullptr, 0, nullptr, nullptr);
		if (length <= 0)
			return {};

		std::string result(static_cast<size_t>(length), '\0');
		const int convertedLength = WideCharToMultiByte(
			CP_ACP, 0, _wideString, -1, result.data(), length, nullptr, nullptr);
		if (convertedLength <= 0)
			return {};
		result.resize(static_cast<size_t>(convertedLength - 1));
		return result;
	}
}
