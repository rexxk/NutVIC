#pragma once

#include "cpu/Signals.h"
#include "memory/Memory.h"

#include <cstdint>


namespace nvic
{

	enum class JoystickPort
	{
		Port1,
		Port2,
	};

	class Joystick
	{
	public:
		Joystick(MemoryChunk& ioMemory, Signals& signals, JoystickPort port);

		auto SetPort(JoystickPort port) -> void { m_Port = port; }
		auto Update() -> void;

		auto SwapPort() -> void;

		auto Port() -> std::uint8_t;

	private:
		MemoryChunk& m_IOMemory;
		Signals& m_Signals;

		JoystickPort m_Port{};
	};


}
