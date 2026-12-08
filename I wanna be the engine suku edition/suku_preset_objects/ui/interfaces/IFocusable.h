#pragma once
#include <suku_preset_objects/ui/UIElement.h>
namespace suku
{
	class IFocusable
	{
	public:
		virtual ~IFocusable() = default;
		virtual bool focus() = 0;	// returns false when failed to focus (is locked)
		virtual void unfocus() = 0;
		virtual bool isFocused() const = 0;
		virtual void lock() = 0;	// a locked element will never be focused until unlocks it
		virtual void unlock() = 0;
		virtual bool isLocked() const = 0;
	protected:
		IFocusable() = default;
		IFocusable(const IFocusable& _other) = default;
	};

	class FocusableBase : public IFocusable
	{
	public:
		virtual bool focus() override final 
		{ 
			if (isLocked_)
				return false;
			isFocused_ = true;
			onFocus();
			return true;
		}
		virtual void unfocus() override final { isFocused_ = false; onUnfocus(); }
		virtual bool isFocused() const override final { return isFocused_; }
		virtual void lock() override final
		{
			isLocked_ = true;
			if (isFocused_)
				isFocused_ = false;
			onLock();
		}
		virtual void unlock() override final { isLocked_ = false; onUnlock(); }
		virtual bool isLocked() const override final { return isLocked_; }
	protected:
		virtual void onFocus() {}
		virtual void onUnfocus() {}
		virtual void onLock() {}
		virtual void onUnlock() {}
	private:
		bool isFocused_ = false;
		bool isLocked_ = false;
	};
} 