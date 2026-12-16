#include "chipset/CIA.h"
#include "cpu/Signals.h"
#include "cpu/Registers.h"
#include "utils/NumbersTools.h"

#include <chrono>
#include <print>


namespace nvic
{

	// 50/60Hz clock taken from grid frequency via 9V connector
	constexpr std::uint8_t TODClockFrequency = 60;


	CIA::CIA(std::uint8_t id, MemoryChunk& ioMemory, Signals& signals, Registers& registers)
		: m_ID(id), m_Memory(ioMemory), m_Signals(signals), m_Registers(registers)
	{
//		if (id == 0)
//		{
//			m_Memory.Data[0xC02] = 0x3F;
//			m_Memory.Data[0xC03] = 0x7F;
//		}

		m_TimerA_Latch = 0xFFFF;
		m_TimerB_Latch = 0xFFFF;

		m_Memory.Data[0xC00 + m_ID * 0x100 + 0xB] = 0x01;
	}


	auto CIA::Update() -> void
	{
		std::uint16_t startAddress = 0xC00 + m_ID * 0x100;

		// NMI is edge triggered, so set it to default false here
		m_PendingNMI = false;

		if (m_ID == 0)
		{
			m_TimerA_Low = m_Registers.CIA1_TimerA_LowByte_Latch;
			m_TimerA_High = m_Registers.CIA1_TimerA_HighByte_Latch;

			if (m_Signals.CIA_WriteDC05 && !(m_Memory.Data[0xC00 + CIA_ControlTimerA] & 0x01))
			{
				m_TimerA_Value = m_TimerA_Latch;
				m_Signals.CIA_WriteDC05 = false;
			}

			m_TimerB_Low = m_Registers.CIA1_TimerB_LowByte_Latch;
			m_TimerB_High = m_Registers.CIA1_TimerB_HighByte_Latch;

			if (m_Signals.CIA_WriteDC07 && !(m_Memory.Data[0xC00 + CIA_ControlTimerB] & 0x01))
			{
				m_TimerB_Value = m_TimerB_Latch;
				m_Signals.CIA_WriteDC07 = false;
			}

			if (m_Signals.CIA_ReadDC0D)
			{
				m_Memory.Data[0xC00 + CIA_InterruptControl] = 0x00;
				m_Signals.CIA_ReadDC0D = false;
			}

			// Time of day clock
			{
				if (m_Signals.CIA_ReadDC08) m_TODRunning = true;
				if (m_Signals.CIA_WriteDC08) m_TODRunning = true;
				if (m_Signals.CIA_WriteDC0B) m_TODRunning = false;
			}
		}
		else
		{
			m_TimerA_Low = m_Registers.CIA2_TimerA_LowByte_Latch;
			m_TimerA_High = m_Registers.CIA2_TimerA_HighByte_Latch;

			if (m_Signals.CIA_WriteDD05 && !(m_Memory.Data[0xD00 + CIA_ControlTimerA] & 0x01))
			{
				m_TimerA_Value = m_TimerA_Latch;
				m_Signals.CIA_WriteDD05 = false;
			}

			m_TimerB_Low = m_Registers.CIA2_TimerB_LowByte_Latch;
			m_TimerB_High = m_Registers.CIA2_TimerB_HighByte_Latch;

			if (m_Signals.CIA_WriteDD07 && !(m_Memory.Data[0xD00 + CIA_ControlTimerB] & 0x01))
			{
				m_TimerB_Value = m_TimerB_Latch;
				m_Signals.CIA_WriteDD07 = false;
			}

			if (m_Signals.CIA_ReadDD0D)
			{
				m_Memory.Data[0xD00 + CIA_InterruptControl] = 0x00;
				m_Signals.CIA_ReadDD0D = false;
			}

			// Time of day clock
			{
				if (m_Signals.CIA_ReadDD08) m_TODRunning = true;
				if (m_Signals.CIA_WriteDD08) m_TODRunning = true;
				if (m_Signals.CIA_WriteDD0B) m_TODRunning = false;
			}
		}

		auto& interruptControl = m_Memory.Data[startAddress + CIA_InterruptControl];


		if (m_Signals.Datassette_READ)
		{
			m_Signals.Datassette_READ = false;
			interruptControl |= 0x10;

			if (m_Registers.CIA1_InterruptMask & 0x10)
			{
				interruptControl |= 0x80;
			}
		}

		// Timer A
		{
			m_Memory.Data[startAddress + CIA_TimerALowByte] = m_TimerA_Value & 0xFF;
			m_Memory.Data[startAddress + CIA_TimerAHighByte] = m_TimerA_Value >> 8;

			auto& timerAControlFlag = m_Memory.Data[startAddress + CIA_ControlTimerA];

			if (timerAControlFlag & 0x10)
			{
				m_TimerA_Value = m_TimerA_Latch;
				timerAControlFlag &= ~0x10;
			}

			if (timerAControlFlag & 0x01)
			{
				m_TimerA_Value--;

				if (m_TimerA_Value == 0xFFFF)
				{
					m_TimerA_Value = m_TimerA_Latch;

					interruptControl |= 0x01;

					if ((m_ID == 0) && (m_Registers.CIA1_InterruptMask & 0x01))
					{
						interruptControl |= 0x80;
					}
					else if ((m_ID == 1) && (m_Registers.CIA2_InterruptMask & 0x01))
					{
						if (!(interruptControl & 0x80))
							m_PendingNMI = true;

						interruptControl |= 0x80;
					}

					if (timerAControlFlag & 0x08)
					{
						timerAControlFlag &= ~0x01;
					}
				}
			}

		}

		// Timer B
		{
			m_Memory.Data[startAddress + CIA_TimerBLowByte] = m_TimerB_Value & 0xFF;
			m_Memory.Data[startAddress + CIA_TimerBHighByte] = m_TimerB_Value >> 8;

			auto& timerBControlFlag = m_Memory.Data[startAddress + CIA_ControlTimerB];

			if (timerBControlFlag & 0x10)
			{
				m_TimerB_Value = m_TimerB_Latch;
				timerBControlFlag &= ~0x10;
			}

			if (timerBControlFlag & 0x01)
			{
				m_TimerB_Value--;

				if (m_TimerB_Value == 0xFFFF)
				{
					m_TimerB_Value = m_TimerB_Latch;

					interruptControl |= 0x02;

					if ((m_ID == 0) && (m_Registers.CIA1_InterruptMask & 0x02))
					{
						interruptControl |= 0x80;
					}
					else if ((m_ID == 1) && (m_Registers.CIA2_InterruptMask & 0x02))
					{
						if (!(interruptControl & 0x80))
							m_PendingNMI = true;

						interruptControl |= 0x80;
					}

					if (timerBControlFlag & 0x08)
					{
						timerBControlFlag &= ~0x01;
					}
				}
			}
		}

		if (m_ID == 0) m_PendingInterrupt = (m_Memory.Data[0xC00 + CIA_InterruptControl] & 0x80);
//		else if (m_ID == 1 && !m_PendingNMI)
//		{
//			// CIA2 interrupts is edge triggered
//			m_PendingNMI = (m_Memory.Data[0xD00 + CIA_InterruptControl] & 0x80);
//		}
	}


	auto CIA::Tick() -> void
	{
		std::uint16_t startAddress = 0xC00 + m_ID * 0x100;

		m_TODTicks++;

		m_Memory.Data[startAddress + CIA_RTCTenths] = ToBCD((m_TODTicks % 60) / 6);
		m_Memory.Data[startAddress + CIA_RTCSeconds] = ToBCD((m_TODTicks / 60) % 60);
		m_Memory.Data[startAddress + CIA_RTCMinutes] = ToBCD((m_TODTicks / 3600) % 60);
		m_Memory.Data[startAddress + CIA_RTCHours] = ToBCD((m_TODTicks / 216000) % 24);
	}

}
