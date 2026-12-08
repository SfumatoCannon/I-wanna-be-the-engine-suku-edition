#pragma once
#include <any>
#include <memory>

namespace suku
{
	class Var
	{
	public:
		Var() {};
		template<typename T> Var(T _x);
		template<typename T> Var& operator <<(T _x);
		template<typename T> operator T()const { return getValue<T>(); }
		template<typename T> T& operator >>(T& _x);
		template<typename T> bool operator ==(T _x);
		template<typename T> Var& operator +=(T _x);
		template<typename T> Var& operator -=(T _x);
		template<typename T> Var& operator *=(T _x);
		template<typename T> Var& operator /=(T _x);
		template<typename T> bool operator !=(T _x);
		template<typename T> bool operator <(T _x);
		template<typename T> bool operator >(T _x);
		template<typename T> bool operator <=(T _x);
		template<typename T> bool operator >=(T _x);
		template<typename T> Var operator +(T _x);
		template<typename T> Var operator -(T _x);
		template<typename T> Var operator *(T _x);
		template<typename T> Var operator /(T _x);
		template<typename T> void setValue(T _x);
		template<typename T> T getValue()const;
		// alias
			template<typename T> T get()const { return getValue<T>(); }
			template<typename T> void set(T _x) { setValue(_x); }
	private:
		std::any value_;
		const type_info* pTypeInfo_ = nullptr;
	};
}

#include "var.inl"