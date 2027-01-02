#include "chipset/VIC_II.h"

#include "chipset/Clock.h"
#include "cpu/Signals.h"
#include "memory/Memory.h"
#include <chrono>
#include <print>

using namespace std::chrono_literals;


constexpr std::uint16_t VIC_MemoryBankRegister = 0xD00;
constexpr std::uint8_t VIC_MemoryBanks = 0x03;

constexpr std::uint16_t UpperVisibleRasterLineNTSC = 12;
constexpr std::uint16_t LowerVisibleRasterLineNTSC = 263;
constexpr std::uint16_t UpperDisplayRasterLineNTSC = 51;
constexpr std::uint16_t LowerDisplayRasterLineNTSC = 250;

constexpr std::uint16_t UpperVisibleRasterLinePAL = 15;
constexpr std::uint16_t LowerVisibleRasterLinePAL = 300;
constexpr std::uint16_t UpperDisplayRasterLinePAL = 51;
constexpr std::uint16_t LowerDisplayRasterLinePAL = 250;

// RSEL start/stop lines
std::array<std::uint16_t, 2> UpperDisplayLine{ 0x37, 0x33 };
std::array<std::uint16_t, 2> LowerDisplayLine{ 0xF6, 0xFA };

std::array<std::uint16_t, 2> LeftBorder{ 0x1F, 0x18 };
std::array<std::uint16_t, 2> RightBorder{ 0x14E, 0x157 };

namespace nvic
{

	constexpr std::array<std::uint16_t, 4> BankAddress
	{
		0x0000,
		0x4000,
		0x8000,
		0xC000,
	};

	constexpr std::array<std::uint32_t, 16> ColorPalette
	{
		0xff000000,			// Black
		0xffffffff,			// White
		0xff444e9f,			// Red
		0xffc6bf6a,			// Cyan
		0xffa357a0,			// Magenta
		0xff5eab5c,			// Green
		0xff9b4550,			// Blue
		0xff87d4c9,			// Yellow
		0xff3c68a1,			// Orange
		0xff12546d,			// Brown
		0xff757ecb,			// Bright red
		0xff626262,			// Dark blue
		0xff898989,			// Grey
		0xff9be29a,			// Bright green
		0xffcb7e88,			// Bright blue
		0xffadadad,			// Bright grey
	};

	VIC_II::VIC_II(Memory& memory, Signals& signals, Registers& registers)
		: m_Memory(memory), m_Signals(signals), m_Registers(registers)
	{
		// Set default values
		auto ioMemory = m_Memory.GetChunks().at(0xD)[2];
		ioMemory->Data[VIC_ControlRegister1] = 0x9B;
		ioMemory->Data[VIC_ControlRegister2] = 0x08;
		ioMemory->Data[VIC_MemoryPointers] = 0x14;
		ioMemory->Data[VIC_InterruptRegister] = 0x0F;

		m_CData.resize(40);
	
//		m_Pixels.resize(320 * 200 * 4);
		// NTSC 6567R8
//		m_Pixels.resize(418 * 251);
		// PAL-B
		m_Pixels.resize(403 * 312);

//		std::memset(m_Pixels.data(), 0, 320 * 200 * 4);
//		std::memset(m_Pixels.data(), 0, 418 * 251);
		std::memset(m_Pixels.data(), 0, 403 * 312);

		m_Signals.Control |= Signal_BusAvailable | Signal_AddressEnableControl;
	}

	auto VIC_II::Execute(VICPhase phase) -> void
	{
		// New rewrite of the VIC-II functionality

		// Take control of address bus
		m_Signals.Control &= ~Signal_AddressEnableControl;

		auto* ioMemory = m_Memory.GetChunks().at(0xD)[2];
		auto& vicControlRegister1 = ioMemory->Data[VIC_ControlRegister1];
		auto& vicInterruptRegister = ioMemory->Data[VIC_InterruptRegister];
		auto& vicInterruptEnabled = ioMemory->Data[VIC_InterruptEnabled];
		auto& vicMemoryPointers = ioMemory->Data[VIC_MemoryPointers];
		auto& vicControlRegister2 = ioMemory->Data[VIC_ControlRegister2];

		auto& vicSpriteYExpansion = ioMemory->Data[VIC_SpriteYExpansion];
		auto& vicSpriteEnabled = ioMemory->Data[VIC_SpriteEnabled];

		std::uint8_t RSEL = (vicControlRegister1 & 0x08) ? 1 : 0;
		std::uint8_t CSEL = (vicControlRegister2 & 0x08) ? 1 : 0;

		// Acknowledge IRQ
		if (m_Signals.VIC_WriteD019)
		{
			if (ioMemory->Data[VIC_InterruptRegister] & 0x80)
			{
				ioMemory->Data[VIC_InterruptRegister] = 0;
			}

			m_Signals.VIC_WriteD019 = false;
		}

		// Read raster interrupt line from latch
		m_RasterInterruptLine = (m_Registers.VIC_RasterInterruptHighByte << 8) + m_Registers.VIC_RasterInterruptLowByte;

		// Trigger raster interrupt if 
//		if ((m_Signals.VIC_RasterInterruptTrigger) && (m_RasterInterruptLine == m_RasterLine) && !m_Signals.VIC_InterruptLineTriggered && (vicInterruptEnabled & 0x01))
//		{
//			vicInterruptRegister |= 0x81;
//			m_Signals.VIC_InterruptLineTriggered = true;
//		}
//
//		m_Signals.VIC_RasterInterruptTrigger = false;

		// Act according to cycle

		if (phase == VICPhase::Phase1)
		{
			m_CycleCounter++;

			if (m_CycleCounter > 62)
				m_CycleCounter = 0;
		}

		// Do cycle specific work
		if (m_CycleCounter == 0)
		{
			if (phase == VICPhase::Phase1)
			{
				// Reset VCBase if rasterline = 0
				if (m_RasterLine == 0)
				{
					m_VideoCounterBase = 0;
				}

				// Is it a visible line?
				if (m_RasterLine >= UpperVisibleRasterLinePAL && m_RasterLine <= LowerVisibleRasterLinePAL)
					m_VisibleRasterLine = true;
				else
					m_VisibleRasterLine = false;

				// Update raster line register
				ioMemory->Data[VIC_RasterCounter] = static_cast<std::uint8_t>(m_RasterLine & 0xFF);

				if (m_RasterLine & 0x100)
					ioMemory->Data[VIC_ControlRegister1] |= (1 << 7);
				else
					ioMemory->Data[VIC_ControlRegister1] &= ~(1 << 7);

				// Trigger raster line interrupt if possible
				if (((m_RasterLine + m_RasterInterruptOffset) == m_RasterInterruptLine) && (vicInterruptEnabled & 0x01) && !(m_Signals.VIC_InterruptLineTriggered))
				{
					vicInterruptRegister |= 0x81;
					m_Signals.VIC_InterruptLineTriggered = true;
				}

				// P-access Sprite 3
				m_PAddress = (vicMemoryPointers & 0xF0) << 6;
				m_PAddress |= (0x7F << 3);
				m_PAddress |= 3;
				m_PAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_PAddress;
				m_Memory.Read();

				m_PData[3] = m_Signals.DataBus;

				if (m_SpriteActive[3])
					m_Signals.Control &= ~Signal_BusAvailable;
				else
					m_Signals.Control |= Signal_BusAvailable;
			}

			// Sprite 3 DMA
			if ((phase == VICPhase::Phase2) && m_SpriteActive[3])
			{
				m_SAddress = m_PData[3] << 6;
				m_SAddress |= m_MOBDataCounter[3]++ & 0x3F;
				m_SAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_SAddress;
				m_Memory.Read();

				m_MOBSequencer[3] = (m_Signals.DataBus << 16) & 0xFF0000;
			}
		}
		else if (m_CycleCounter == 1)
		{
			if (phase == VICPhase::Phase1)
			{
				if (m_SpriteActive[3])
				{
					m_SAddress = m_PData[3] << 6;
					m_SAddress |= m_MOBDataCounter[3]++ & 0x3F;
					m_SAddress += BankAddress[m_RAMSelect];

					m_Signals.AddressBus = m_SAddress;
					m_Memory.Read();

					m_MOBSequencer[3] |= m_Signals.DataBus << 8;

					m_Signals.Control &= ~Signal_BusAvailable;
				}
			}

			if ((phase == VICPhase::Phase2) && m_SpriteActive[3])
			{
				m_SAddress = m_PData[3] << 6;
				m_SAddress |= m_MOBDataCounter[3]++ & 0x3F;
				m_SAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_SAddress;
				m_Memory.Read();

				m_MOBSequencer[3] |= m_Signals.DataBus;

				if (m_SpriteActive[4])
					m_Signals.Control &= ~Signal_BusAvailable;
				else
					m_Signals.Control |= Signal_BusAvailable;
			}
		}
		else if (m_CycleCounter == 2)
		{
			if (phase == VICPhase::Phase1)
			{
				// P-access Sprite 4
				m_PAddress = (vicMemoryPointers & 0xF0) << 6;
				m_PAddress |= (0x7F << 3);
				m_PAddress |= 4;
				m_PAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_PAddress;
				m_Memory.Read();

				m_PData[4] = m_Signals.DataBus;

				if (m_SpriteActive[4])
					m_Signals.Control &= ~Signal_BusAvailable;
				else
					m_Signals.Control |= Signal_BusAvailable;
			}

			// Sprite 4 DMA
			if ((phase == VICPhase::Phase2) && m_SpriteActive[4])
			{
				m_SAddress = m_PData[4] << 6;
				m_SAddress |= m_MOBDataCounter[4]++ & 0x3F;
				m_SAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_SAddress;
				m_Memory.Read();

				m_MOBSequencer[4] = (m_Signals.DataBus << 16) & 0xFF0000;
			}
		}
		else if (m_CycleCounter == 3)
		{
			if (phase == VICPhase::Phase1)
			{
				if (m_SpriteActive[4])
				{
					m_SAddress = m_PData[4] << 6;
					m_SAddress |= m_MOBDataCounter[4]++ & 0x3F;
					m_SAddress += BankAddress[m_RAMSelect];

					m_Signals.AddressBus = m_SAddress;
					m_Memory.Read();

					m_MOBSequencer[4] |= m_Signals.DataBus << 8;

					m_Signals.Control &= ~Signal_BusAvailable;
				}
			}

			if ((phase == VICPhase::Phase2) && m_SpriteActive[4])
			{
				m_SAddress = m_PData[4] << 6;
				m_SAddress |= m_MOBDataCounter[4]++ & 0x3F;
				m_SAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_SAddress;
				m_Memory.Read();

				m_MOBSequencer[4] |= m_Signals.DataBus;

				if (m_SpriteActive[5])
					m_Signals.Control &= ~Signal_BusAvailable;
				else
					m_Signals.Control |= Signal_BusAvailable;
			}
		}
		else if (m_CycleCounter == 4)
		{
			if (phase == VICPhase::Phase1)
			{
				// P-access Sprite 5
				m_PAddress = (vicMemoryPointers & 0xF0) << 6;
				m_PAddress |= (0x7F << 3);
				m_PAddress |= 5;
				m_PAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_PAddress;
				m_Memory.Read();

				m_PData[5] = m_Signals.DataBus;

				if (m_SpriteActive[5])
					m_Signals.Control &= ~Signal_BusAvailable;
				else
					m_Signals.Control |= Signal_BusAvailable;
			}

			// Sprite 5 DMA
			if (phase == VICPhase::Phase2)
			{
				m_SAddress = m_PData[5] << 6;
				m_SAddress |= m_MOBDataCounter[5]++ & 0x3F;
				m_SAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_SAddress;
				m_Memory.Read();

				m_MOBSequencer[5] = (m_Signals.DataBus << 16) & 0xFF0000;
			}
		}
		else if (m_CycleCounter == 5)
		{
			if (phase == VICPhase::Phase1)
			{
				if (m_SpriteActive[5])
				{
					m_SAddress = m_PData[5] << 6;
					m_SAddress |= m_MOBDataCounter[5]++ & 0x3F;
					m_SAddress += BankAddress[m_RAMSelect];

					m_Signals.AddressBus = m_SAddress;
					m_Memory.Read();

					m_MOBSequencer[5] |= m_Signals.DataBus << 8;

					m_Signals.Control &= ~Signal_BusAvailable;
				}
			}

			if ((phase == VICPhase::Phase2) && m_SpriteActive[5])
			{
				m_SAddress = m_PData[5] << 6;
				m_SAddress |= m_MOBDataCounter[5]++ & 0x3F;
				m_SAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_SAddress;
				m_Memory.Read();

				m_MOBSequencer[5] |= m_Signals.DataBus;

				if (m_SpriteActive[6])
					m_Signals.Control &= ~Signal_BusAvailable;
				else
					m_Signals.Control |= Signal_BusAvailable;
			}
		}
		else if (m_CycleCounter == 6)
		{
			if (phase == VICPhase::Phase1)
			{
				// P-access Sprite 6
				m_PAddress = (vicMemoryPointers & 0xF0) << 6;
				m_PAddress |= (0x7F << 3);
				m_PAddress |= 6;
				m_PAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_PAddress;
				m_Memory.Read();

				m_PData[6] = m_Signals.DataBus;

				if (m_SpriteActive[6])
					m_Signals.Control &= ~Signal_BusAvailable;
				else
					m_Signals.Control |= Signal_BusAvailable;
			}

			// Sprite 6 DMA
			if ((phase == VICPhase::Phase2) && m_SpriteActive[6])
			{
				m_SAddress = m_PData[6] << 6;
				m_SAddress |= m_MOBDataCounter[6]++ & 0x3F;
				m_SAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_SAddress;
				m_Memory.Read();

				m_MOBSequencer[6] = (m_Signals.DataBus << 16) & 0xFF0000;
			}
		}
		else if (m_CycleCounter == 7)
		{
			if (phase == VICPhase::Phase1)
			{
				if (m_SpriteActive[6])
				{
					m_SAddress = m_PData[6] << 6;
					m_SAddress |= m_MOBDataCounter[6]++ & 0x3F;
					m_SAddress += BankAddress[m_RAMSelect];

					m_Signals.AddressBus = m_SAddress;
					m_Memory.Read();

					m_MOBSequencer[6] |= m_Signals.DataBus << 8;

					m_Signals.Control &= ~Signal_BusAvailable;
				}
			}

			if ((phase == VICPhase::Phase2) && m_SpriteActive[6])
			{
				m_SAddress = m_PData[6] << 6;
				m_SAddress |= m_MOBDataCounter[6]++ & 0x3F;
				m_SAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_SAddress;
				m_Memory.Read();

				m_MOBSequencer[6] |= m_Signals.DataBus;

				if (m_SpriteActive[7])
					m_Signals.Control &= ~Signal_BusAvailable;
				else
					m_Signals.Control |= Signal_BusAvailable;
			}
		}
		else if (m_CycleCounter == 8)
		{
			if (phase == VICPhase::Phase1)
			{
				// P-access Sprite 7
				m_PAddress = (vicMemoryPointers & 0xF0) << 6;
				m_PAddress |= (0x7F << 3);
				m_PAddress |= 7;
				m_PAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_PAddress;
				m_Memory.Read();

				m_PData[7] = m_Signals.DataBus;

				if (m_SpriteActive[7])
					m_Signals.Control &= ~Signal_BusAvailable;
				else
					m_Signals.Control |= Signal_BusAvailable;
			}

			// Sprite 7 DMA
			if ((phase == VICPhase::Phase2) && m_SpriteActive[7])
			{
				m_SAddress = m_PData[7] << 6;
				m_SAddress |= m_MOBDataCounter[7]++ & 0x3F;
				m_SAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_SAddress;
				m_Memory.Read();

				m_MOBSequencer[7] = (m_Signals.DataBus << 16) & 0xFF0000;
			}
		}
		else if (m_CycleCounter == 9)
		{
			if (phase == VICPhase::Phase1)
			{
				if (m_SpriteActive[7])
				{
					m_SAddress = m_PData[7] << 6;
					m_SAddress |= m_MOBDataCounter[7]++ & 0x3F;
					m_SAddress += BankAddress[m_RAMSelect];

					m_Signals.AddressBus = m_SAddress;
					m_Memory.Read();

					m_MOBSequencer[7] |= m_Signals.DataBus << 8;

					m_Signals.Control &= ~Signal_BusAvailable;
				}
			}

			if ((phase == VICPhase::Phase2) && m_SpriteActive[7])
			{
				m_SAddress = m_PData[7] << 6;
				m_SAddress |= m_MOBDataCounter[7]++ & 0x3F;
				m_SAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_SAddress;
				m_Memory.Read();

				m_MOBSequencer[7] |= m_Signals.DataBus;

				m_Signals.Control |= Signal_BusAvailable;
			}
		}
		else if (m_CycleCounter == 11)
		{
			if (phase == VICPhase::Phase1)
			{
				// Detect bad line
				if ((m_RasterLine >= 0x30) && (m_RasterLine <= 0xF8) && ((m_RasterLine & 0x7) == (vicControlRegister1 & 0x7)) && m_ScreenEnable)
				{
					m_BadLine = true;
					m_Signals.Control &= ~Signal_BusAvailable;
				}
			}

			m_BorderColorIndex = ioMemory->Data[VIC_BorderColor] & 0x0F;
			m_BackgroundColorIndex1 = ioMemory->Data[VIC_BackgroundColor0] & 0x0F;
			m_BackgroundColorIndex2 = ioMemory->Data[VIC_BackgroundColor1] & 0x0F;
			m_BackgroundColorIndex3 = ioMemory->Data[VIC_BackgroundColor2] & 0x0F;

			m_ScreenEnable = vicControlRegister1 & 0x10;

			m_ScreenMode = 0;

			// Multicolor
			m_ScreenMode |= (vicControlRegister2 & 0x10) ? 0x01 : 0;
			// Bitmap
			m_ScreenMode |= (vicControlRegister1 & 0x20) ? 0x02 : 0;
			// Extended
			m_ScreenMode |= (vicControlRegister1 & 0x40) ? 0x04 : 0;
		}
		else if (m_CycleCounter == 13)
		{
			if (phase == VICPhase::Phase1)
			{
				m_VideoCounter = m_VideoCounterBase;
				m_VideoMemoryLineIndex = 0;

				if (m_BadLine && m_ScreenEnable)
					m_RowCounter = 0;
			}
		}
		else if (m_CycleCounter == 14)
		{
			if (phase == VICPhase::Phase1)
			{
				for (auto i = 0; i < 8; i++)
				{
					if (m_YExpansion[i])
					{
						m_MOBDataCounterBase[i] += 2;
					}
				}
			}

			if (phase == VICPhase::Phase2)
			{
				// C-access needed
				m_CAddress = (vicMemoryPointers & 0xF0) << 6;
				m_CAddress |= m_VideoCounter;
				// Adjust for current VIC bank
				m_CAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_CAddress;
				m_Memory.Read();

				m_CData[m_VideoMemoryLineIndex] = m_Signals.DataBus + ((ioMemory->Data[0x800 + m_VideoCounter] & 0x0F) << 8);
			}
		}
		else if (m_CycleCounter == 15)
		{
			if (phase == VICPhase::Phase1)
			{
				for (auto i = 0; i < 8; i++)
				{
					if (m_YExpansion[i])
						m_MOBDataCounterBase[i]++;

					if (m_MOBDataCounterBase[i] == 63)
					{
						m_SpriteActive[i] = false;
					}
				}

			}
		}
		else if (m_CycleCounter == 53)
		{
			if (phase == VICPhase::Phase2)
			{
				m_Signals.Control |= Signal_BusAvailable | Signal_AddressEnableControl;
				m_BadLine = false;
			}
		}
		else if (m_CycleCounter == 54)
		{
			if (phase == VICPhase::Phase1)
			{
				// Check sprites
				for (auto i = 0; i < 8; i++)
				{
					auto yPosition = ioMemory->Data[VIC_Sprite0CoordinateY + (i * 2)];

					if (vicSpriteYExpansion & (1 << i))
						m_YExpansion[i] = !m_YExpansion[i];

					if ((vicSpriteEnabled & (1 << i)) && (yPosition == (m_RasterLine & 0xFF)))
					{
						m_SpriteActive[i] = true;

						m_MOBDataCounter[i] = 0;
						m_MOBDataCounterBase[i] = 0;

						if (vicSpriteYExpansion & (1 << i))
							m_YExpansion[i] = false;
						else
							m_YExpansion[i] = true;
					}
//					else
//						m_SpriteActive[i] = false;
				}

				if (m_SpriteActive[0])
					m_Signals.Control &= ~Signal_BusAvailable;
				else
					m_Signals.Control |= Signal_BusAvailable;
			}
		}
		else if (m_CycleCounter == 55)
		{
			// Set expansion flip flop
			if (phase == VICPhase::Phase1)
			{
				// Check sprites - AGAIN
				for (auto i = 0; i < 8; i++)
				{
					auto yPosition = ioMemory->Data[VIC_Sprite0CoordinateY + (i * 2)];

					if ((vicSpriteEnabled & (1 << i)) && (yPosition == (m_RasterLine & 0xFF)))
					{
						m_SpriteActive[i] = true;

						m_MOBDataCounter[i] = 0;
						m_MOBDataCounterBase[i] = 0;

						if (vicSpriteYExpansion & (1 << i))
							m_YExpansion[i] = false;
						else
							m_YExpansion[i] = true;
					}
//					else
//						m_SpriteActive[i] = false;
				}
			}

//			if (phase == VICPhase::Phase2)
//			{
//				__debugbreak();
//			}
		}
		else if (m_CycleCounter == 56)
		{
			if (phase == VICPhase::Phase1)
			{
				if (m_SpriteActive[0])
					m_Signals.Control &= ~Signal_BusAvailable;
				else
					m_Signals.Control |= Signal_BusAvailable;
			}
		}
		else if (m_CycleCounter == 57)
		{
			if (phase == VICPhase::Phase1)
			{
				if (m_RowCounter == 7)
				{
					m_VideoCounterBase = m_VideoCounter;
				}
				else
				{
					m_RowCounter++;
				}

				for (auto i = 0; i < 8; i++)
				{
					m_MOBDataCounter[i] = m_MOBDataCounterBase[i];
				}

				// P-access Sprite 0
				m_PAddress = (vicMemoryPointers & 0xF0) << 6;
				m_PAddress |= (0x7F << 3);
				m_PAddress |= 0;
				m_PAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_PAddress;
				m_Memory.Read();

				m_PData[0] = m_Signals.DataBus;

				if (m_SpriteActive[0])
					m_Signals.Control &= ~Signal_BusAvailable;
				else
					m_Signals.Control |= Signal_BusAvailable;
			}
			// Sprite 0 DMA
			if ((phase == VICPhase::Phase2) && m_SpriteActive[0])
			{
				m_SAddress = m_PData[0] << 6;
				m_SAddress |= m_MOBDataCounter[0]++ & 0x3F;
				m_SAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_SAddress;
				m_Memory.Read();

				m_MOBSequencer[0] = (m_Signals.DataBus << 16) & 0xFF0000;
			}
		}
		else if (m_CycleCounter == 58)
		{
			if (phase == VICPhase::Phase1)
			{
				if (m_SpriteActive[0])
				{
					m_SAddress = m_PData[0] << 6;
					m_SAddress |= m_MOBDataCounter[0]++ & 0x3F;
					m_SAddress += BankAddress[m_RAMSelect];

					m_Signals.AddressBus = m_SAddress;
					m_Memory.Read();

					m_MOBSequencer[0] |= m_Signals.DataBus << 8;

					m_Signals.Control &= ~Signal_BusAvailable;
				}
			}

			if ((phase == VICPhase::Phase2) && m_SpriteActive[0])
			{
				m_SAddress = m_PData[0] << 6;
				m_SAddress |= m_MOBDataCounter[0]++ & 0x3F;
				m_SAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_SAddress;
				m_Memory.Read();

				m_MOBSequencer[0] |= m_Signals.DataBus;

				if (m_SpriteActive[1])
					m_Signals.Control &= ~Signal_BusAvailable;
				else
					m_Signals.Control |= Signal_BusAvailable;
			}
		}
		else if (m_CycleCounter == 59)
		{
			if (phase == VICPhase::Phase1)
			{
				// P-access Sprite 1
				m_PAddress = (vicMemoryPointers & 0xF0) << 6;
				m_PAddress |= (0x7F << 3);
				m_PAddress |= 1;
				m_PAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_PAddress;
				m_Memory.Read();

				m_PData[1] = m_Signals.DataBus;

				if (m_SpriteActive[1])
					m_Signals.Control &= ~Signal_BusAvailable;
				else
					m_Signals.Control |= Signal_BusAvailable;
			}

			// Sprite 1 DMA
			if ((phase == VICPhase::Phase2) && m_SpriteActive[1])
			{
				m_SAddress = m_PData[1] << 6;
				m_SAddress |= m_MOBDataCounter[1] & 0x3F;
				m_SAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_SAddress;
				m_Memory.Read();

				m_MOBSequencer[1] = (m_Signals.DataBus << 16) & 0xFF0000;
			}
		}
		else if (m_CycleCounter == 60)
		{
			if (phase == VICPhase::Phase1)
			{
				if (m_SpriteActive[1])
				{
					m_SAddress = m_PData[1] << 6;
					m_SAddress |= m_MOBDataCounter[1]++ & 0x3F;
					m_SAddress += BankAddress[m_RAMSelect];

					m_Signals.AddressBus = m_SAddress;
					m_Memory.Read();

					m_MOBSequencer[1] |= m_Signals.DataBus << 8;

					m_Signals.Control &= ~Signal_BusAvailable;
				}
			}

			if ((phase == VICPhase::Phase2) && m_SpriteActive[1])
			{
				m_SAddress = m_PData[1] << 6;
				m_SAddress |= m_MOBDataCounter[1]++ & 0x3F;
				m_SAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_SAddress;
				m_Memory.Read();

				m_MOBSequencer[1] |= m_Signals.DataBus;

				if (m_SpriteActive[2])
					m_Signals.Control &= ~Signal_BusAvailable;
				else
					m_Signals.Control |= Signal_BusAvailable;
			}
		}
		else if (m_CycleCounter == 61)
		{
			if (phase == VICPhase::Phase1)
			{
				// P-access Sprite 2
				m_PAddress = (vicMemoryPointers & 0xF0) << 6;
				m_PAddress |= (0x7F << 3);
				m_PAddress |= 2;
				m_PAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_PAddress;
				m_Memory.Read();

				m_PData[2] = m_Signals.DataBus;

				if (m_SpriteActive[2])
					m_Signals.Control &= ~Signal_BusAvailable;
				else
					m_Signals.Control |= Signal_BusAvailable;
			}

			// Sprite 2 DMA
			if ((phase == VICPhase::Phase2) && m_SpriteActive[2])
			{
				m_SAddress = m_PData[2] << 6;
				m_SAddress |= m_MOBDataCounter[2] & 0x3F;
				m_SAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_SAddress;
				m_Memory.Read();

				m_MOBSequencer[2] = (m_Signals.DataBus << 16) & 0xFF0000;
			}
		}
		else if (m_CycleCounter == 62)
		{
			if (phase == VICPhase::Phase1)
			{
				if (m_RasterLine++ == 312)
					m_RasterLine = 0;

				if (m_BadLine)
					m_BadLine = false;

				m_Signals.VIC_InterruptLineTriggered = false;

				if (m_SpriteActive[2])
				{
					m_SAddress = m_PData[2] << 6;
					m_SAddress |= m_MOBDataCounter[2]++ & 0x3F;
					m_SAddress += BankAddress[m_RAMSelect];

					m_Signals.AddressBus = m_SAddress;
					m_Memory.Read();

					m_MOBSequencer[2] |= m_Signals.DataBus << 8;

					m_Signals.Control &= ~Signal_BusAvailable;
				}
			}

			if ((phase == VICPhase::Phase2) && m_SpriteActive[2])
			{
				m_SAddress = m_PData[2] << 6;
				m_SAddress |= m_MOBDataCounter[2]++ & 0x3F;
				m_SAddress += BankAddress[m_RAMSelect];

				m_Signals.AddressBus = m_SAddress;
				m_Memory.Read();

				m_MOBSequencer[2] |= m_Signals.DataBus;
			
				if (m_SpriteActive[3])
					m_Signals.Control &= ~Signal_BusAvailable;
				else
					m_Signals.Control |= Signal_BusAvailable;
			}

		}


		if (m_CycleCounter >= 11 && m_CycleCounter < 15)
		{
			if (m_VisibleRasterLine && (phase == VICPhase::Phase1))
			{
				for (auto i = 0; i < 8; i++)
				{
					m_Pixels[((m_CycleCounter - 11) * 8) + i + (m_RasterLine - UpperVisibleRasterLinePAL) * 403] = ColorPalette[m_BorderColorIndex];
				}
			}
		}
		else if (m_CycleCounter >= 15 && m_CycleCounter < 55)
		{
			if (m_VisibleRasterLine)
			{
				if (phase == VICPhase::Phase1)
				{
					if ((m_RasterLine >= UpperDisplayLine[RSEL]) && (m_RasterLine <= LowerDisplayLine[RSEL]) && m_ScreenEnable) // && !((!CSEL && (m_CycleCounter == 15)) || (!CSEL && (m_CycleCounter == 54)))) // && m_VisibleRasterLine)
					{
						std::uint8_t spriteColor{};

						m_CycleDrawColor = 0;
						m_CycleDrawType = 0;


						// Main display area
						switch (m_ScreenMode)
						{
							case VIC_ScreenModeStandardCharacter:
							{
								std::uint16_t gAddress = (vicMemoryPointers & 0x0E) << 10;
								gAddress |= (m_CData[m_VideoMemoryLineIndex] & 0xFF) << 3;
								gAddress |= (m_RowCounter & 0x07);
								gAddress += BankAddress[m_RAMSelect];

								std::uint8_t color = (m_CData[m_VideoMemoryLineIndex] >> 8) & 0xF;

								m_Signals.AddressBus = gAddress;
								m_Memory.Read();
								std::uint8_t gData = m_Signals.DataBus;

								// Draw character for the current raster line
//								for (std::uint8_t i = 0; i < 8; i++)
								for (std::int8_t i = 7; i >= 0; i--)
								{
									auto pixelValue = gData & (1 << i);

									if (pixelValue)
									{
										m_CycleDrawColor += (color & 0x0F) << (i * 4);
										m_CycleDrawType += 0xF << (i * 4);
									}
									else
									{
										m_CycleDrawColor += (m_BackgroundColorIndex1 & 0x0F) << (i * 4);
									}
								}

								break;
							}

							case VIC_ScreenModeMulticolorCharacter:
							{
								std::uint16_t gAddress = (vicMemoryPointers & 0x0E) << 10;
								gAddress |= (m_CData[m_VideoMemoryLineIndex] & 0xFF) << 3;
								gAddress |= (m_RowCounter & 0x07);
								gAddress += BankAddress[m_RAMSelect];

								m_Signals.AddressBus = gAddress;
								m_Memory.Read();
								std::uint8_t gData = m_Signals.DataBus;

								std::uint8_t color;

								// Do multicolor?
								if (m_CData[m_VideoMemoryLineIndex] & 0x800)
								{
//									for (auto i = 0; i < 4; i++)
									for (std::int8_t i = 3; i >= 0; i--)
									{
										auto pixelValue = (gData >> (i * 2)) & 0x03;

										if (pixelValue == 0) color = m_BackgroundColorIndex1;
										if (pixelValue == 1) color = m_BackgroundColorIndex2;
										if (pixelValue == 2) color = m_BackgroundColorIndex3;
										if (pixelValue == 3) color = (m_CData[m_VideoMemoryLineIndex] >> 8) & 0x7;

										m_CycleDrawColor += color << ((i * 2) * 4);
										m_CycleDrawColor += color << (((i * 2) + 1) * 4);

										if (pixelValue > 1)
										{
											m_CycleDrawType += 0xF << ((i * 2) * 4);
											m_CycleDrawType += 0xF << (((i * 2) + 1) * 4);
										}
									}
								}
								else
								{
//									for (auto i = 0; i < 8; i++)
									for (std::int8_t i = 7; i >= 0; i--)
									{
										auto pixelValue = gData & (1 << i);
//										m_Pixels[((m_CycleCounter - 11) * 8) + i + (m_RasterLine - UpperVisibleRasterLinePAL) * 403] = pixelValue ? ColorPalette[(m_CData[m_VideoMemoryLineIndex] >> 8) & 0x7] : ColorPalette[m_BackgroundColorIndex1];

										if (pixelValue)
										{
											m_CycleDrawColor += ((m_CData[m_VideoMemoryLineIndex] >> 8) & 0x07) << (i * 4);
											m_CycleDrawType += 0xF << (i * 4);
										}
										else
										{
											m_CycleDrawColor += (m_BackgroundColorIndex1 & 0x0F) << (i * 4);
										}
									}
								}

								break;
							}

							case VIC_ScreenModeStandardBitmap:
							{
								std::uint16_t gAddress = (vicMemoryPointers & 0x08) << 10;
								gAddress |= (m_VideoCounter & 0x3FF) << 3;
								gAddress |= ((m_RowCounter + m_RasterAdjust) & 0x07);
								gAddress += BankAddress[m_RAMSelect];

								m_Signals.AddressBus = gAddress;
								m_Memory.Read();
								std::uint8_t gData = m_Signals.DataBus;

								std::uint8_t color1 = (m_CData[m_VideoMemoryLineIndex] >> 4) & 0x0F;
								std::uint8_t color0 = (m_CData[m_VideoMemoryLineIndex] >> 0) & 0x0F;

								for (std::int8_t i = 7; i >= 0; i--)
//								for (auto i = 0; i < 8; i++)
								{
									auto pixelValue = gData & (1 << i);

									if (pixelValue)
									{
										m_CycleDrawColor += (color1 & 0x0F) << (i * 4);
										m_CycleDrawType += 0xF << (i * 4);
									}
									else
									{
										m_CycleDrawColor += (color0 & 0x0F) << (i * 4);
									}

								}

								break;
							}

							case VIC_ScreenModeMulticolorBitmap:
							{
								std::uint16_t gAddress = (vicMemoryPointers & 0x08) << 10;
								gAddress |= (m_VideoCounter & 0x3FF) << 3;
								gAddress |= ((m_RowCounter + m_RasterAdjust) & 0x07);
								gAddress += BankAddress[m_RAMSelect];

								std::uint8_t color{};
								std::uint8_t color11 = (m_CData[m_VideoMemoryLineIndex] >> 8) & 0x0F;
								std::uint8_t color01 = (m_CData[m_VideoMemoryLineIndex] >> 4) & 0x0F;
								std::uint8_t color10 = (m_CData[m_VideoMemoryLineIndex] >> 0) & 0x0F;

								m_Signals.AddressBus = gAddress;
								m_Memory.Read();
								std::uint8_t gData = m_Signals.DataBus;

								// Draw character for the current raster line
//								for (std::uint8_t i = 0; i < 4; i++)
								for (std::int8_t i = 3; i >= 0; i--)
								{
									auto pixelValue = (gData >> (i * 2)) & 0x03;

									if (pixelValue == 0) color = m_BackgroundColorIndex1;
									if (pixelValue == 1) color = color01;
									if (pixelValue == 2) color = color10;
									if (pixelValue == 3) color = color11;

									m_CycleDrawColor += color << (((i * 2) + 1) * 4);
									m_CycleDrawColor += color << ((i * 2) * 4);

									if (pixelValue > 1)
									{
										m_CycleDrawType += 0xF << (((i * 2) + 1) * 4);
										m_CycleDrawType += 0xF << ((i * 2) * 4);
									}
								}

								break;
							}

							case VIC_ScreenModeExtendedBackgroundColor:
							{
								__debugbreak();
								break;
							}
						}

						// Draw the sprites in the cycle range
						for (std::int8_t i = 7; i >= 0; i--)
						{
							if (!m_SpriteActive[i])
								continue;

							if (m_MOBSequencer[i] == 0)
								continue;

							// Check if sprite is drawn within the cycle
							std::uint16_t spriteXPosition = ioMemory->Data[VIC_Sprite0CoordinateX + (i * 2)];
							if (ioMemory->Data[VIC_SpriteCoordinateXMSB] & (1 << i)) spriteXPosition |= 0x100;

							if ((spriteXPosition >= (LeftBorder[CSEL] + (m_VideoMemoryLineIndex * 8))) && (spriteXPosition < (LeftBorder[CSEL] + ((m_VideoMemoryLineIndex + 1) * 8))))
							{
								m_SpriteStartDelay[i] = spriteXPosition - (LeftBorder[CSEL] + (static_cast<std::uint16_t>(m_VideoMemoryLineIndex) * 8));
							}
							else
								m_SpriteStartDelay[i] = 0xFF;

							if ((m_SpriteStartDelay[i] == 0xFF) && (m_MOBSequencerPointer[i] == 0xFF))
								continue;

							// Start sequencer
							for (std::int8_t j = 7; j >= 0; j--)
							{
								if (((7 - j) == m_SpriteStartDelay[i]) && (m_SpriteStartDelay[i] != 0xFF))
								{
									m_MOBSequencerPointer[i] = 23;
									m_SpriteStartDelay[i] = 0xFF;
								}

//								if (m_MOBSequencerPointer[i] >= 0 && m_MOBSequencerPointer[i] < 24)
								if (m_MOBSequencerPointer[i] != 0xFF)
								{
//									if (ioMemory->Data[VIC_SpriteMulticolor] & (1 << i))
//									{
//										std::uint8_t spritePixel{};
//
////										if ((j == 7) && (m_MOBSequencerPointer[i] & 0x1))
////											spritePixel = m_ActiveSpritePixel[i];
////										else
////										{
//											spritePixel = ((m_MOBSequencer[i] & (1 << (m_MOBSequencerPointer[i]--))) ? 1 : 0) << 1;
//											spritePixel += (m_MOBSequencer[i] & (1 << (m_MOBSequencerPointer[i]--))) ? 1 : 0;
////										}
//
////										m_ActiveSpritePixel[i] = spritePixel;
//
//										std::uint8_t color{};
//
//										if (spritePixel)
//										{
//											if (spritePixel == 1) color = ioMemory->Data[VIC_SpriteMulticolor0] & 0xF;
//											if (spritePixel == 2) color = ioMemory->Data[VIC_ColorSprite0 + i] & 0xF;
//											if (spritePixel == 3) color = ioMemory->Data[VIC_SpriteMulticolor1] & 0xF;
//
//											std::uint8_t pixelOwner = (m_CycleDrawType >> (j * 4)) & 0xF;
//
//											if (pixelOwner == 0xF)
//											{
//												// Sprite-background collision
//												if (!m_Signals.VIC_InterruptLineTriggered && (m_Registers.VIC_InterruptMask & 0x02))
//												{
//													vicInterruptRegister |= 0x82;
//													m_Signals.VIC_InterruptLineTriggered = true;
//												}
//											}
//											else if (pixelOwner != 0)
//											{
//												// Sprite-sprite collision
//												if (!m_Signals.VIC_InterruptLineTriggered && (m_Registers.VIC_InterruptMask & 0x04))
//												{
//													vicInterruptRegister |= 0x84;
//													m_Signals.VIC_InterruptLineTriggered = true;
//												}
//											}
//
//											m_CycleDrawColor &= ~(0xF << (j * 4));
//											m_CycleDrawType &= ~(0xF << (j * 4));
//
//											m_CycleDrawColor += color << (j * 4);
//											m_CycleDrawType += (i + 1) << (j * 4);
//
//											m_CycleDrawColor &= ~(0xF << ((j - 1) * 4));
//											m_CycleDrawType &= ~(0xF << ((j - 1) * 4));
//
//											m_CycleDrawColor += color << ((j - 1) * 4);
//											m_CycleDrawType += (i + 1) << ((j - 1) * 4);
//
//											j--;
//										}
//									}
//									else
									{
										std::uint8_t spritePixel = (m_MOBSequencer[i] & (1 << (m_MOBSequencerPointer[i]--))) ? 1 : 0;

										if (spritePixel)
										{
											std::uint8_t pixelOwner = (m_CycleDrawType >> (j * 4)) & 0xF;
											if (pixelOwner == 0xF)
											{
												// Sprite-background collision
												if (!m_Signals.VIC_InterruptLineTriggered && (m_Registers.VIC_InterruptMask & 0x02))
												{
													vicInterruptRegister |= 0x82;
													m_Signals.VIC_InterruptLineTriggered = true;
												}
											}
											else if (pixelOwner != 0)
											{
												// Sprite-sprite collision
												if (!m_Signals.VIC_InterruptLineTriggered && (m_Registers.VIC_InterruptMask & 0x04))
												{
													vicInterruptRegister |= 0x84;
													m_Signals.VIC_InterruptLineTriggered = true;
												}
											}

											m_CycleDrawColor &= ~(0xF << (j * 4));
											m_CycleDrawType &= ~(0xF << (j * 4));

											m_CycleDrawColor += ((ioMemory->Data[VIC_ColorSprite0 + i]) & 0x0F) << (j * 4);
											m_CycleDrawType += (i + 1) << (j * 4);
										}
									}

									if (m_MOBSequencerPointer[i] == 0xFF)
									{
										break;
									}
								}
							}
						}

						// Draw screen
						for (std::int8_t i = 7; i >= 0; i--)
						{
							m_Pixels[LeftBorder[CSEL] + (m_VideoMemoryLineIndex * 8) + (7 - i) + (m_RasterLine - UpperVisibleRasterLinePAL) * 403] = ColorPalette[(m_CycleDrawColor >> (i * 4) & 0xF)];
//							m_Pixels[((m_CycleCounter - 11) * 8) + i + (m_RasterLine - UpperVisibleRasterLinePAL) * 403] = ColorPalette[(m_CycleDrawColor >> ((7 - i) * 4) & 0xf)];
//							m_Pixels[((m_CycleCounter - 11) * 8) + i + (m_RasterLine - UpperVisibleRasterLinePAL) * 403] = pixelValue ? ColorPalette[color1] : ColorPalette[color0];
						}

						m_VideoCounter++;
						m_VideoMemoryLineIndex++;

					}
					else
					{
						for (auto i = 0; i < 8; i++)
						{
//							m_Pixels[LeftBorder[CSEL] + (m_VideoMemoryLineIndex * 8) + i + (m_RasterLine - UpperVisibleRasterLinePAL) * 403] = ColorPalette[m_BorderColorIndex];
							m_Pixels[((m_CycleCounter - 11) * 8) + i + (m_RasterLine - UpperVisibleRasterLinePAL) * 403] = ColorPalette[m_BorderColorIndex];
//							m_Pixels[((m_CycleCounter - 11) * 8) + i + (m_RasterLine - UpperVisibleRasterLinePAL) * 403] = ColorPalette[m_BorderColorIndex];
						}

						if (m_BadLine)
						{
							m_VideoCounter++;
							m_VideoMemoryLineIndex++;
						}
					}
				}
				else if ((phase == VICPhase::Phase2) && (m_CycleCounter < 54))
				{
					// C-access needed
					m_CAddress = (vicMemoryPointers & 0xF0) << 6;
					m_CAddress |= m_VideoCounter;
					// Adjust for current VIC bank
					m_CAddress += BankAddress[m_RAMSelect];

					m_Signals.AddressBus = m_CAddress;
					m_Memory.Read();

					m_CData[m_VideoMemoryLineIndex] = m_Signals.DataBus + ((ioMemory->Data[0x800 + m_VideoCounter] & 0x0F) << 8);
				}

			}
		}
		else if (m_CycleCounter >= 55 && m_CycleCounter < 59)
		{
			if (m_VisibleRasterLine && (phase == VICPhase::Phase1))
			{
				for (auto i = 0; i < 8; i++)
					m_Pixels[RightBorder[CSEL] + ((m_CycleCounter - 55) * 8) + i + ((m_RasterLine - UpperVisibleRasterLinePAL) * 403)] = ColorPalette[m_BorderColorIndex];
			}
		}

		m_PendingInterrupt = vicInterruptRegister & 0x80;

		if (!m_BadLine || (m_BadLine && m_Signals.CPU_IsWriting))//(m_CycleCounter < 14)))
			m_Signals.Control |= Signal_AddressEnableControl; // | Signal_BusAvailable;
	}

	auto VIC_II::Update() -> void
	{
		auto& ioMemory = m_Memory.GetChunks().at(0xD)[2];

		// Invert select
		m_RAMSelect = 3 - ioMemory->Data[VIC_MemoryBankRegister] & VIC_MemoryBanks;

		m_BaseAddress = ioMemory->Data[VIC_MemoryPointers];
	}

}
