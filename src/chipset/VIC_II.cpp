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

constexpr std::uint16_t UpperVisibleRasterLinePAL = 0;
constexpr std::uint16_t LowerVisibleRasterLinePAL = 300;
constexpr std::uint16_t UpperDisplayRasterLinePAL = 51;
constexpr std::uint16_t LowerDisplayRasterLinePAL = 250;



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
//		m_IOMemory.Data[VIC_ControlRegister1] = 0x9B;
//		m_IOMemory.Data[VIC_ControlRegister2] = 0x08;
//		m_IOMemory.Data[VIC_MemoryPointers] = 0x14;
//		m_IOMemory.Data[VIC_InterruptRegister] = 0x0F;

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
	}

	auto VIC_II::Execute() -> void
	{
		// New rewrite of the VIC-II functionality
		// - Keep c-access and g-access data
		// - Move bad line code into standard line code to keep sync

		m_Signals.Control &= ~Signal_AddressEnableControl;

		auto* ioMemory = m_Memory.GetChunks().at(0xD)[2];
		auto& vicControlRegister1 = ioMemory->Data[VIC_ControlRegister1];
		auto& vicInterruptRegister = ioMemory->Data[VIC_InterruptRegister];
		auto& vicInterruptEnabled = ioMemory->Data[VIC_InterruptEnabled];
		auto& vicMemoryPointers = ioMemory->Data[VIC_MemoryPointers];
		auto& vicControlRegister2 = ioMemory->Data[VIC_ControlRegister2];

		std::uint8_t borderColorIndex = ioMemory->Data[VIC_BorderColor] & 0x0F;
		std::uint8_t backgroundColorIndex1 = ioMemory->Data[VIC_BackgroundColor0] & 0x0F;
		std::uint8_t backgroundColorIndex2 = ioMemory->Data[VIC_BackgroundColor1] & 0x0F;
		std::uint8_t backgroundColorIndex3 = ioMemory->Data[VIC_BackgroundColor2] & 0x0F;

		bool screenEnable = vicControlRegister1 & 0x10;

		m_ScreenMode = 0;

// Multicolor
		m_ScreenMode |= (vicControlRegister2 & 0x10) ? 0x01 : 0;
// Bitmap
		m_ScreenMode |= (vicControlRegister1 & 0x20) ? 0x02 : 0;
// Extended
		m_ScreenMode |= (vicControlRegister1 & 0x40) ? 0x04 : 0;

		if (m_Signals.VIC_WriteD019)
		{
			if (ioMemory->Data[VIC_InterruptRegister] & 0x80)
			{
				ioMemory->Data[VIC_InterruptRegister] = 0;
			}

//			ioMemory->Data[VIC_InterruptRegister] = m_Registers.VIC_RasterInterruptRegister;

			m_Signals.VIC_WriteD019 = false;
		}

//		std::uint16_t currentRasterLine = (m_RasterLine - UpperDisplayRasterLinePAL);

		if (m_RasterLine >= UpperVisibleRasterLinePAL && m_RasterLine <= LowerVisibleRasterLinePAL)
			m_VisibleRasterLine = true;
		else
			m_VisibleRasterLine = false;

		// Read raster interrupt line from latch
		m_RasterInterruptLine = (m_Registers.VIC_RasterInterruptHighByte << 8) + m_Registers.VIC_RasterInterruptLowByte;

		// Wait for CPU to finish before doing bad line operations
//		if (m_BadLine && m_Signals.Executing)
//		{
//			if (m_Signals.Executing)
//			{
//				return;
//			}
//		}

		// Act according to cycle

		// Do cycle specific work
		if (m_CycleCounter == 0)
		{
			// Update raster line
//			m_RasterLine++;

//			if (m_RasterLine++ == 312)
//				m_RasterLine = 0;

			// Reset VCBase if rasterline = 0
			if (m_RasterLine == 0)
			{
				m_VideoCounterBase = 0;
			}
			
			// Update raster line register
			ioMemory->Data[VIC_RasterCounter] = static_cast<std::uint8_t>(m_RasterLine & 0xFF);

			if (m_RasterLine & 0x100)
				ioMemory->Data[VIC_ControlRegister1] |= (1 << 7);
			else
				ioMemory->Data[VIC_ControlRegister1] &= ~(1 << 7);

			// Trigger raster line interrupt if possible
			if (((m_RasterLine + m_RasterInterruptOffset) == m_RasterInterruptLine) && (vicInterruptEnabled & 0x01))
				vicInterruptRegister |= 0x81;

			// Detect bad line
			if ((m_RasterLine >= 0x30) && (m_RasterLine <= 0xF7) && ((m_RasterLine & 0x7) == (vicControlRegister1 & 0x7)) && screenEnable)
			{
				m_BadLine = true;
			}
		}
		else if (m_CycleCounter == 12)
		{
			if (m_BadLine)
				m_Signals.Control &= ~Signal_BusAvailable;
		}
		else if (m_CycleCounter == 14)
		{
			m_VideoCounter = m_VideoCounterBase;
			m_VideoMemoryLineIndex = 0;

			if (m_BadLine)
				m_RowCounter = 0;
		}
		else if (m_CycleCounter == 55)
		{
			m_Signals.Control |= Signal_BusAvailable;
		}
		else if (m_CycleCounter == 58)
		{
			if (m_RowCounter == 7)
			{
//				vicControlRegister1 &= ~0x10;
				m_VideoCounterBase = m_VideoCounter;
			}
			else
			{
				m_RowCounter++;
			}
		}
		else if (m_CycleCounter == 62)
		{
			if (m_RasterLine++ == 312)
				m_RasterLine = 0;

			if (m_BadLine)
				m_BadLine = false;
		}


		if (m_CycleCounter >= 12 && m_CycleCounter < 16)
		{
			if (m_VisibleRasterLine)
			{
				for (auto i = 0; i < 8; i++)
					m_Pixels[((m_CycleCounter - 12) * 8) + i + (m_RasterLine - UpperVisibleRasterLinePAL) * 403] = ColorPalette[borderColorIndex];
			}
		}
		else if (m_CycleCounter >= 16 && m_CycleCounter < 56)
		{
			if (m_VisibleRasterLine)
			{
				if (m_BadLine)
				{
					// C-access needed
					m_CAddress = (vicMemoryPointers & 0xF0) << 6;
					m_CAddress |= m_VideoCounter;
					// Adjust for current VIC bank
					m_CAddress += BankAddress[m_RAMSelect];

//					std::uint8_t cChunk = m_CAddress >> 12;
//					std::uint16_t cAddress = m_CAddress & 0x0FFF;

					// Read out the location of the 8x8/4x8 chunk in character/data memory
//					if (cChunk == ((BankAddress[m_RAMSelect] >> 12) + 1) && !(m_RAMSelect & 0x01))
//						m_CData[m_VideoMemoryLineIndex] = m_CharROM.Data[cAddress];
//					else
//					m_CData[m_VideoMemoryLineIndex] = m_RAM.at(cChunk).Data[cAddress] + ((m_IOMemory.Data[0x800 + m_VideoCounter] & 0x0F) << 8);

					m_Signals.AddressBus = m_CAddress;
					m_Memory.Read();

					m_CData[m_VideoMemoryLineIndex] = m_Signals.DataBus + ((ioMemory->Data[0x800 + m_VideoCounter] & 0x0F) << 8);
				}

				if ((m_RasterLine >= UpperDisplayRasterLinePAL) && (m_RasterLine <= LowerDisplayRasterLinePAL) && screenEnable && m_VisibleRasterLine)
				{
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

//							std::uint8_t gChunk = gAddress >> 12;
//							gAddress &= 0x0FFF;

//							if ((gChunk == ((BankAddress[m_RAMSelect] >> 12) + 1)) && !(m_RAMSelect & 0x01))
//								gData = m_CharROM.Data[gAddress];
//							else
//								gData = m_RAM.at(gChunk).Data[gAddress];

							m_Signals.AddressBus = gAddress;
							m_Memory.Read();
							std::uint8_t gData = m_Signals.DataBus;

							// Draw character for the current raster line
							for (std::uint8_t i = 0; i < 8; i++)
							{
								auto pixel = gData & (1 << (7 - i));
								m_Pixels[((m_CycleCounter - 12) * 8) + i + m_RasterLine * 403] = pixel ? ColorPalette[color] : ColorPalette[backgroundColorIndex1];
							}

							break;
						}

						case VIC_ScreenModeMulticolorCharacter:
						{
							std::uint16_t gAddress = (vicMemoryPointers & 0x0E) << 10;
							gAddress |= (m_CData[m_VideoMemoryLineIndex] & 0xFF) << 3;
							gAddress |= (m_RowCounter & 0x07);
							gAddress += BankAddress[m_RAMSelect];

//							std::uint8_t gChunk = gAddress >> 12;
//							gAddress &= 0x0FFF;

							m_Signals.AddressBus = gAddress;
							m_Memory.Read();
							std::uint8_t gData = m_Signals.DataBus;

//							if ((gChunk == ((BankAddress[m_RAMSelect] >> 12) + 1)) && !(m_RAMSelect & 0x01))
//								gData = m_CharROM.Data[gAddress];
//							else
//								gData = m_RAM.at(gChunk).Data[gAddress];

							std::uint8_t color;

							// Do multicolor?
							if (m_CData[m_VideoMemoryLineIndex] & 0x800)
							{
								for (auto i = 0; i < 4; i++)
								{
									auto pixelValue = (gData >> ((3 - i) * 2)) & 0x03;

									if (pixelValue == 0) color = backgroundColorIndex1;
									if (pixelValue == 1) color = backgroundColorIndex2;
									if (pixelValue == 2) color = backgroundColorIndex3;
									if (pixelValue == 3) color = (m_CData[m_VideoMemoryLineIndex] >> 8) & 0x7;

									auto location = (m_CycleCounter - 12) * 8 + m_RasterLine * 403 + i * 2;
									m_Pixels[location] = ColorPalette[color];
									m_Pixels[location + 1] = ColorPalette[color];
								}
							}
							else
							{
								for (auto i = 0; i < 8; i++)
								{
									auto pixelValue = gData & (1 << (7 - i));
									m_Pixels[((m_CycleCounter - 12) * 8) + i + m_RasterLine * 403] = pixelValue ? ColorPalette[(m_CData[m_VideoMemoryLineIndex] >> 8) & 0x7] : ColorPalette[backgroundColorIndex1];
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

//							std::uint8_t gChunk = gAddress >> 12;
//							gAddress &= 0x0FFF;

//							gData = m_RAM.at(gChunk).Data[gAddress];

							std::uint8_t color1 = (m_CData[m_VideoMemoryLineIndex] >> 4) & 0x0F;
							std::uint8_t color0 = (m_CData[m_VideoMemoryLineIndex] >> 0) & 0x0F;

							for (auto i = 0; i < 8; i++)
							{
								auto pixel = gData & (1 << (7 - i));
								m_Pixels[((m_CycleCounter - 12) * 8) + i + (m_RasterLine - UpperVisibleRasterLinePAL) * 403] = pixel ? ColorPalette[color1] : ColorPalette[color0];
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

//							std::uint8_t gChunk = gAddress >> 12;
//							gAddress &= 0x0FFF;

							m_Signals.AddressBus = gAddress;
							m_Memory.Read();
							std::uint8_t gData = m_Signals.DataBus;

//							if ((gChunk == ((BankAddress[m_RAMSelect] >> 12) + 1)) && !(m_RAMSelect & 0x01))
//								gData = m_CharROM.Data[gAddress];
//							else
//								gData = m_RAM.at(gChunk).Data[gAddress];

							// Draw character for the current raster line
							for (std::uint8_t i = 0; i < 4; i++)
							{
								auto colorSelect = (gData >> ((3 - i) * 2)) & 0x03;

								if (colorSelect == 0) color = backgroundColorIndex1;
								if (colorSelect == 1) color = color01;
								if (colorSelect == 2) color = color10;
								if (colorSelect == 3) color = color11;

								auto location = ((m_CycleCounter - 12) * 8) + (i * 2) + m_RasterLine * 403;
								m_Pixels[location] = ColorPalette[color];
								m_Pixels[location + 1] = ColorPalette[color];
							}

							break;
						}

						case VIC_ScreenModeExtendedBackgroundColor:
						{
							__debugbreak();
							break;
						}
					}

					m_VideoCounter++;
					m_VideoMemoryLineIndex++;

				}
				else
				{
					for (auto i = 0; i < 8; i++)
						m_Pixels[((m_CycleCounter - 12) * 8) + i + (m_RasterLine - UpperVisibleRasterLinePAL) * 403] = ColorPalette[borderColorIndex];
				}
			}
		}
		else if (m_CycleCounter >= 56 && m_CycleCounter < 60)
		{
			if (m_VisibleRasterLine)
			{
				for (auto i = 0; i < 8; i++)
					m_Pixels[((m_CycleCounter - 12) * 8) + i + ((m_RasterLine - UpperVisibleRasterLinePAL) * 403)] = ColorPalette[borderColorIndex];
			}
		}

		m_CycleCounter++;

		if (m_CycleCounter > 62)
			m_CycleCounter = 0;

		m_PendingInterrupt = vicInterruptRegister & 0x80;

		if (!m_BadLine)
			m_Signals.Control |= Signal_AddressEnableControl;
	}

	auto VIC_II::Update() -> void
	{
		auto& ioMemory = m_Memory.GetChunks().at(0xD)[2];

		// Invert select
		m_RAMSelect = 3 - ioMemory->Data[VIC_MemoryBankRegister] & VIC_MemoryBanks;

		m_BaseAddress = ioMemory->Data[VIC_MemoryPointers];
	}

}
