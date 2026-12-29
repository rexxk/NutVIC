#include "devices/Joystick.h"
#include "devices/Input.h"

#include "cpu/Signals.h"
#include "memory/Memory.h"

#include <cstdint>
#include <print>

#include <GLFW/glfw3.h>


namespace nvic
{

	Joystick::Joystick(MemoryChunk& ioMemory, Signals& signals, JoystickPort port)
		: m_IOMemory(ioMemory), m_Signals(signals), m_Port(port)
	{

	}


	auto Joystick::Update() -> void
	{
		auto& keys = Input::Keys();

		std::uint8_t portValue = (m_Port == JoystickPort::Port1) ? 1 : 0;
		std::uint8_t direction = m_IOMemory.Data[0xC02 + portValue];

		if (direction == 0xFF)
			return;

		std::uint8_t value{ 0xFF };
//		std::uint8_t value = m_IOMemory.Data[0xC00 + portValue];

		if (!keys[GLFW_KEY_KP_8]) value &= ~0x01;
		if (!keys[GLFW_KEY_KP_2]) value &= ~0x02;
		if (!keys[GLFW_KEY_KP_4]) value &= ~0x04;
		if (!keys[GLFW_KEY_KP_6]) value &= ~0x08;
		if (!keys[GLFW_KEY_KP_0]) value &= ~0x10;

		m_IOMemory.Data[0xC00 + portValue] &= (value & ~direction);
	}

	auto Joystick::SwapPort() -> void
	{
		if (m_Port == JoystickPort::Port1)
			m_Port = JoystickPort::Port2;
		else
			m_Port = JoystickPort::Port1;
	}

	auto Joystick::Port() -> std::uint8_t
	{
		if (m_Port == JoystickPort::Port1) return 1;
		else if (m_Port == JoystickPort::Port2) return 2;

		return 0;
	}

}
