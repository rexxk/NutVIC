#pragma once

#include "cpu/Signals.h"
#include "cpu/Registers.h"
#include "memory/Memory.h"

#include <cstdint>


namespace nvic
{

	constexpr std::uint8_t CIA_DataPortA = 0x00;
	constexpr std::uint8_t CIA_DataPortB = 0x01;
	constexpr std::uint8_t CIA_DataDirectionPortA = 0x02;
	constexpr std::uint8_t CIA_DataDirectionPortB = 0x03;
	constexpr std::uint8_t CIA_TimerALowByte = 0x04;
	constexpr std::uint8_t CIA_TimerAHighByte = 0x05;
	constexpr std::uint8_t CIA_TimerBLowByte = 0x06;
	constexpr std::uint8_t CIA_TimerBHighByte = 0x07;
	constexpr std::uint8_t CIA_RTCTenths = 0x08;
	constexpr std::uint8_t CIA_RTCSeconds = 0x09;
	constexpr std::uint8_t CIA_RTCMinutes = 0x0A;
	constexpr std::uint8_t CIA_RTCHours = 0x0B;
	constexpr std::uint8_t CIA_SerialShiftRegister = 0x0C;
	constexpr std::uint8_t CIA_InterruptControl = 0x0D;
	constexpr std::uint8_t CIA_ControlTimerA = 0x0E;
	constexpr std::uint8_t CIA_ControlTimerB = 0x0F;


	class CIA
	{
	public:
		CIA(std::uint8_t id, MemoryChunk& ioMemory, Signals& signals, Registers& registers);

		auto Update() -> void;

		auto PendingInterrupt() const -> bool { return m_PendingInterrupt; }
		auto PendingNMI() const -> bool { return m_PendingNMI; }

		auto Tick() -> void;
		auto TODRunning() -> bool { return m_TODRunning; }

	private:
		MemoryChunk& m_Memory;
		Signals& m_Signals;
		Registers& m_Registers;

		std::uint8_t m_ID{};
		std::uint8_t m_TODClock{};

		std::uint64_t m_TODTicks{};

		union
		{
			struct
			{
				std::uint8_t m_TimerA_Low;
				std::uint8_t m_TimerA_High;
			};

			std::uint16_t m_TimerA_Latch;
		};

		union
		{
			struct
			{
				std::uint8_t m_TimerB_Low;
				std::uint8_t m_TimerB_High;
			};

			std::uint16_t m_TimerB_Latch;
		};

		std::uint16_t m_TimerA_Value{};
		std::uint16_t m_TimerB_Value{};

		bool m_TODRunning{ false };
		bool m_PendingInterrupt{ false };
		bool m_PendingNMI{ false };
	};

}
