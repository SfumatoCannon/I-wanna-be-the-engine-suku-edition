#pragma once
#include <string>
#include <compare>

namespace suku
{
	class String
	{
	public:
		std::wstring toWString()const;
		std::string toString()const;
		const wchar_t* wstr() const noexcept { return value_.c_str(); }
		String() = default;
		String(const char* _string);
		String(const std::string& _string);
		String(const wchar_t* _wstring);
		String(std::wstring _wstring) : value_(std::move(_wstring)) {}
		String(const String& _other) = default;
		String(String&& _other) noexcept = default;

		void clear();
		bool isEmpty()const;

		bool operator==(const String& _other) const = default;
		auto operator<=>(const String& _other) const = default;
		String& operator=(const String& _other) = default;
		String& operator=(String&& _other) noexcept = default;
		String operator+(const String& _other) const;
		String operator+(const char* _string) const;
		String operator+(const wchar_t* _wstring) const;
		String operator+(const std::string& _string) const;
		String operator+(const std::wstring& _wstring) const;
		String& operator+=(const String& _other);
		String& operator+=(const char* _string);
		String& operator+=(const wchar_t* _wstring);
		String& operator+=(const std::string& _string);
		String& operator+=(const std::wstring& _wstring);

	private:
		std::wstring value_;
	};
	String operator+(const char* _string1, const String& _string2);
	String operator+(const wchar_t* _string1, const String& _string2);
	String operator+(std::string _string1, const String& _string2);
	String operator+(std::wstring _string1, const String& _string2);

	String getFileTypeFromURL(const String& _url);

	wchar_t getWideChar(char _multiByteChar);
	char getMultiByteChar(wchar_t _wideChar);
	std::wstring getWideString(const char* _multiByteString);
	std::string getMultiByteString(const wchar_t* _wideString);
}

namespace std
{
	template<>
	struct hash<suku::String>
	{
		size_t operator()(const suku::String& str) const noexcept
		{
			return hash<std::wstring>{}(str.wstr());
		}
	};
}