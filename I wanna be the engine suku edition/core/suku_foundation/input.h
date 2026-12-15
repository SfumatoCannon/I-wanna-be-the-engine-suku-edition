#pragma once
#include <utility>
#include <windows.h>

namespace suku::input
{
	bool isKeyDown(UINT8 _keyVCode);
	bool isKeyUp(UINT8 _keyVCode);
	bool isKeyHolding(UINT8 _keyVCode);
	std::pair<UINT, USHORT> onWindowInput(LPARAM _lParam);
	void pushKeyMessage(UINT _message, USHORT _keyVCode);
	void frameStateUpdate();
	void resetKeyState();

	namespace key_code
	{
		constexpr UINT INPUT_KEYDOWN = 0x01;
		constexpr UINT INPUT_KEYUP = 0x02;

		constexpr USHORT KEY_0 = 0x30;
		constexpr USHORT KEY_1 = 0x31;
		constexpr USHORT KEY_2 = 0x32;
		constexpr USHORT KEY_3 = 0x33;
		constexpr USHORT KEY_4 = 0x34;
		constexpr USHORT KEY_5 = 0x35;
		constexpr USHORT KEY_6 = 0x36;
		constexpr USHORT KEY_7 = 0x37;
		constexpr USHORT KEY_8 = 0x38;
		constexpr USHORT KEY_9 = 0x39;
		constexpr USHORT NUMPAD_0 = 0x60;
		constexpr USHORT NUMPAD_1 = 0x61;
		constexpr USHORT NUMPAD_2 = 0x62;
		constexpr USHORT NUMPAD_3 = 0x63;
		constexpr USHORT NUMPAD_4 = 0x64;
		constexpr USHORT NUMPAD_5 = 0x65;
		constexpr USHORT NUMPAD_6 = 0x66;
		constexpr USHORT NUMPAD_7 = 0x67;
		constexpr USHORT NUMPAD_8 = 0x68;
		constexpr USHORT NUMPAD_9 = 0x69;
		constexpr USHORT A = 0x41;
		constexpr USHORT B = 0x42;
		constexpr USHORT C = 0x43;
		constexpr USHORT D = 0x44;
		constexpr USHORT E = 0x45;
		constexpr USHORT F = 0x46;
		constexpr USHORT G = 0x47;
		constexpr USHORT H = 0x48;
		constexpr USHORT I = 0x49;
		constexpr USHORT J = 0x4A;
		constexpr USHORT K = 0x4B;
		constexpr USHORT L = 0x4C;
		constexpr USHORT M = 0x4D;
		constexpr USHORT N = 0x4E;
		constexpr USHORT O = 0x4F;
		constexpr USHORT P = 0x50;
		constexpr USHORT Q = 0x51;
		constexpr USHORT R = 0x52;
		constexpr USHORT S = 0x53;
		constexpr USHORT T = 0x54;
		constexpr USHORT U = 0x55;
		constexpr USHORT V = 0x56;
		constexpr USHORT W = 0x57;
		constexpr USHORT X = 0x58;
		constexpr USHORT Y = 0x59;
		constexpr USHORT Z = 0x5A;
		constexpr USHORT LEFT_ARROW = 0x25;
		constexpr USHORT UP_ARROW = 0x26;
		constexpr USHORT RIGHT_ARROW = 0x27;
		constexpr USHORT DOWN_ARROW = 0x28;
		constexpr USHORT ESC = 0x1B;
		constexpr USHORT SHIFT = 0x10;
		constexpr USHORT LEFT_SHIFT = 0xA0;
		constexpr USHORT RIGHT_SHIFT = 0xA1;
		constexpr USHORT ALT = 0x12;
		constexpr USHORT LEFT_ALT = 0xA4;
		constexpr USHORT RIGHT_ALT = 0xA5;
		constexpr USHORT CTRL = 0x11;
		constexpr USHORT LEFT_CTRL = 0xA2;
		constexpr USHORT RIGHT_CTRL = 0xA3;
		constexpr USHORT BACKSPACE = 0x08;
	}
}