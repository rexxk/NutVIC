#include "chipset/PLA.h"

#include "cpu/Signals.h"

#include <atomic>
#include <thread>


namespace nvic
{

	constexpr std::uint8_t CPUIO_LORAM = 0x01;
	constexpr std::uint8_t CPUIO_HIRAM = 0x02;
	constexpr std::uint8_t CPUIO_CHAREN = 0x04;
	constexpr std::uint8_t CPUIO_CassetteWrite = 0x08;
	constexpr std::uint8_t CPUIO_CassetteSwitchSense = 0x10;
	constexpr std::uint8_t CPUIO_CassetteMotorControl = 0x20;


	PLA::PLA(Signals& signals)
		: m_Signals(signals)
	{
		m_ActiveCPUPortSignals = 0x00;

	}

	auto PLA::GetBankSelector(bool read) const -> const std::uint8_t
	{
		// 
		std::uint8_t selectBits{ 0x03 };


		if (m_Signals.CPU_IOPort & CPUIO_LORAM) selectBits |= 0x08;
		if (m_Signals.CPU_IOPort & CPUIO_HIRAM) selectBits |= 0x04;
//		if (m_Signals.CPU_IOPort & SIGNAL_GAME) selectBits |= 0x02;
//		if (m_Signals.CPU_IOPort & SIGNAL_EXROM) selectBits |= 0x01;

		auto bank = m_Signals.AddressBus >> 12;

		switch (selectBits)
		{
			// 1111
			case 0x0F:
			{
				if (m_Signals.CPU_IOPort & CPUIO_CHAREN)
				{
					if (read)
					{
						if (bank == 0xA || bank == 0xB)
							return 1;
						else if (bank == 0xE || bank == 0xF)
							return 1;
						else if (bank == 0xD)
							return 2;
						else
							return 0;
					}
					else
					{
						if (bank == 0xD)
						{
							m_Signals.WriteToIO = true;
							return 2;
						}
						else
							return 0;
					}
				}
				else
				{
					if (read)
					{
						if (bank == 0xA || bank == 0xB)
							return 1;
						else if (bank == 0xE || bank == 0xF)
							return 1;
						else if (bank == 0xD)
							return 1;
						else
							return 0;
					}
					else
					{
						return 0;
					}
				}

				break;
			}

			// 011x
			case 0x06:
			case 0x07:
			{
				if (m_Signals.CPU_IOPort & CPUIO_CHAREN)
				{
					if (read)
					{
						if (bank == 0xE || bank == 0xF)
							return 1;
						else if (bank == 0xD)
							return 2;
						else
							return 0;
					}
					else
					{
						if (bank == 0xD)
						{
							m_Signals.WriteToIO = true;
							return 2;
						}
						else
							return 0;
					}
				}
				else
				{
					if (read)
					{
						if (bank == 0xE || bank == 0xF)
							return 1;
						else if (bank == 0xD)
							return 1;
						else
							return 0;
					}
					else
					{
						return 0;
					}
				}

				break;
			}

			// 1000
			case 0x08:
			{
				if (m_Signals.CPU_IOPort & CPUIO_CHAREN)
				{
					if (read)
					{
						if (bank == 0xD)
							return 2;
						else
							return 0;
					}
					else
					{
						if (bank == 0xD)
						{
							m_Signals.WriteToIO = true;
							return 2;
						}
						else
							return 0;
					}
				}
				else
				{
					return 0;
				}

				break;
			}

			// 101x
			case 0x0A:
			case 0x0B:
			{
				if (m_Signals.CPU_IOPort & CPUIO_CHAREN)
				{
					if (read)
					{
						if (bank == 0xD)
							return 2;
						else
							return 0;
					}
					else
					{
						if (bank == 0xD)
						{
							m_Signals.WriteToIO = true;
							return 2;
						}
						else
							return 0;
					}
				}
				else
				{
					if (read)
					{
						if (bank == 0xD)
							return 1;
						else
							return 0;
					}
					else
						return 0;
				}

				break;
			}


			// 1100
			case 0x0C:
			{
				if (m_Signals.CPU_IOPort & CPUIO_CHAREN)
				{
					if (read)
					{
						if (bank == 0x8 || bank == 0x9)
							return 2;
						else if (bank == 0xA || bank == 0xB)
							return 2;
						else if (bank == 0xD)
							return 2;
						else if (bank == 0xE || bank == 0xF)
							return 1;
						else
							return 0;
					}
					else
					{
						if (bank == 0xD)
						{
							m_Signals.WriteToIO = true;
							return 2;
						}
						else
							return 0;
					}
				}
				else
				{
					if (read)
					{
						if (bank == 0x8 || bank == 0x9)
							return 2;
						else if (bank == 0xA || bank == 0xB)
							return 2;
						else if (bank == 0xD)
							return 1;
						else if (bank == 0xE || bank == 0xF)
							return 1;
						else
							return 0;
					}
					else
						return 0;
				}

				break;
			}

			// 001x or 00x0
			case 0x00:
			case 0x02:
			case 0x03:
			{
				return 0;
			}

			// 0100
			case 0x04:
			{
				if (m_Signals.CPU_IOPort & CPUIO_CHAREN)
				{
					if (read)
					{
						if (bank == 0xA || bank == 0xB)
							return 2;
						else if (bank == 0xE || bank == 0xF)
							return 1;
						else if (bank == 0xD)
							return 2;
						else
							return 0;
					}
					else
					{
						if (bank == 0xD)
						{
							m_Signals.WriteToIO = true;
							return 2;
						}
						else
							return 0;
					}
				}
				else
				{
					if (read)
					{
						if (bank == 0xA || bank == 0xB)
							return 2;
						else if (bank == 0xE || bank == 0xF)
							return 1;
						else if (bank == 0xD)
							return 1;
						else
							return 0;
					}
					else
					{
						return 0;
					}
				}

				break;
			}

			// 1110
			case 0x0E:
			{
				if (m_Signals.CPU_IOPort & CPUIO_CHAREN)
				{
					if (read)
					{
						if (bank == 0x8 || bank == 0x9)
							return 2;
						else if (bank == 0xA || bank == 0xB)
							return 1;
						else if (bank == 0xE || bank == 0xF)
							return 1;
						else if (bank == 0xD)
							return 2;
						else
							return 0;
					}
					else
					{
						if (bank == 0xD)
						{
							m_Signals.WriteToIO = true;
							return 2;
						}
						else
							return 0;
					}
				}
				else
				{
					if (read)
					{
						if (bank == 0x8 || bank == 0x9)
							return 2;
						else if (bank == 0xA || bank == 0xB)
							return 1;
						else if (bank == 0xE || bank == 0xF)
							return 1;
						else if (bank == 0xD)
							return 1;
						else
							return 0;
					}
					else
					{
						return 0;
					}
				}

				break;
			}


		}



//		if (m_Signals.Control & Signal_AddressEnableControl)
//		{
//			// CPU
//
//			if (read)
//			{
//				if (m_Signals.BusAvailable)
//				{
//					if ((bank == 0xA || bank == 0xB) && (m_Signals.CPU_IOPort & CPUIO_LORAM))
//						return 1;
//					else if ((bank == 0xE || bank == 0xF) && (m_Signals.CPU_IOPort & CPUIO_HIRAM))
//						return 1;
//					else if ((bank == 0xD) && (m_Signals.CPU_IOPort & CPUIO_CHAREN))
//						return 2;
//					else if ((bank == 0xD) && !(m_Signals.CPU_IOPort & CPUIO_CHAREN))
//						return 1;
//					else
//						return 0;
//				}
//				else
//				{
//					if ((bank == 0xA || bank == 0xB) && (m_Signals.CPU_IOPort & CPUIO_LORAM))
//						return 1;
//					else if ((bank == 0xE || bank == 0xF) && (m_Signals.CPU_IOPort & CPUIO_HIRAM))
//						return 1;
//					else if (bank == 0xD && !(m_Signals.CPU_IOPort & CPUIO_CHAREN))
//						return 1;
//					else if (bank == 0xD && (m_Signals.CPU_IOPort & CPUIO_CHAREN))
//						return 0;
//					else
//						return 0;
//
//					// TODO: Fix this - hack to get key matrix to be read by interrupt handler
////					else if (bank == 0xD)
////						return 2;
//				}
//			}
//			else
//			{
//				if ((bank == 0xD) && CPUIO_CHAREN)
//				{
//					m_Signals.WriteToIO = true;
//					return 2;
//				}
//				else
//					return 0;
//			}
//		}
//		else
//		{
//			// VIC
//			if (bank == 0x01 || bank == 0x09)
//				return 2;
//			else
//				return 0;
//		}



		return 0;
	}

//	auto PLA::Update() -> void
//	{
//		m_Signals.BusAvailable
//		m_Signals.Read
//
//
//
//		if (m_Signals.CPU_IOPort != m_ActiveCPUPortSignals)
//		{
//			m_ActiveCPUPortSignals = m_Signals.CPU_IOPort;
//
//			// true - BASIC ROM
//			// false - RAM
//			if (m_Signals.CPU_IOPort & CPUIO_LORAM)
//			{
//				m_Memory.SetBank(0xA, 1);
//				m_Memory.SetBank(0xB, 1);
//			}
//			else
//			{
//				m_Memory.SetBank(0xA, 0);
//				m_Memory.SetBank(0xB, 0);
//			}
//
//			// true = KERNAL ROM
//			// false = RAM
//			if (m_Signals.CPU_IOPort & CPUIO_HIRAM)
//			{
//				m_Memory.SetBank(0xE, 1);
//				m_Memory.SetBank(0xF, 1);
//			}
//			else
//			{
//				m_Memory.SetBank(0xE, 0);
//				m_Memory.SetBank(0xF, 0);
//			}
//
//			// true = IO
//			// false = CHARGEN ROM
//			if (m_Signals.CPU_IOPort & CPUIO_CHAREN)
//			{
//				m_Memory.SetBank(0xD, 1);
//			}
//			else
//			{
//				m_Memory.SetBank(0xD, 0);
//			}
//
//
//		}
//	}

}
