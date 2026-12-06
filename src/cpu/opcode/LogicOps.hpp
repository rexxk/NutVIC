#pragma once

#include "cpu/Flags.h"
#include "cpu/Registers.h"
#include "cpu/Signals.h"
#include "memory/Memory.h"


namespace nvic
{

	namespace opcode
	{

		constexpr auto Op01_ORAindX = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						registers.BaseAddressHigh = 0;
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();
						registers.BaseAddressLow += registers.X;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress & 0xFF;
						memory.Read();
						registers.InternalRegister = signals.DataBus;

						return true;
					}

					case 3:
					{
						signals.AddressBus = (registers.BaseAddress + 1) & 0xFF;
						memory.Read();
						registers.InternalRegister += signals.DataBus << 8;

						return true;
					}

					case 4:
					{
						signals.AddressBus = registers.InternalRegister;
						memory.Read();
						signals.DataBus;

						registers.A = registers.A | signals.DataBus;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op05_ORAzp = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						registers.BaseAddressHigh = 0;
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();
						signals.DataBus;

						registers.A = registers.A | signals.DataBus;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op09_ORA = [](Registers& registers, Signals& signals, Memory& memory)
			{
				signals.AddressBus = registers.PC++;
				memory.Read();
				std::uint8_t value = signals.DataBus;

				registers.A = registers.A | value;

				if (registers.A == 0)
					registers.Flags |= Flag_Zero;
				else
					registers.Flags &= ~Flag_Zero;

				if (registers.A & 0x80)
					registers.Flags |= Flag_Negative;
				else
					registers.Flags &= ~Flag_Negative;

				signals.Executing = false;
				return true;
			};

		constexpr auto Op0D_ORAabs = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressHigh = signals.DataBus;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();
						signals.DataBus;

						registers.A = registers.A | signals.DataBus;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op11_ORAindY = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						registers.BaseAddressHigh = 0;
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.BaseAddress & 0xFF;
						memory.Read();
						registers.InternalRegister = signals.DataBus;

						return true;
					}

					case 2:
					{
						signals.AddressBus = (registers.BaseAddress + 1) & 0xFF;
						memory.Read();
						registers.InternalRegister += signals.DataBus << 8;

						registers.BaseAddress = registers.InternalRegister;
						registers.InternalRegister = registers.BaseAddressLow + registers.Y;
						registers.BaseAddressLow = registers.InternalRegister & 0xFF;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						if (registers.InternalRegister & 0x100)
							return true;

						registers.A = registers.A | signals.DataBus;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}

					case 4:
					{
						registers.BaseAddressHigh++;

						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						registers.A = registers.A | signals.DataBus;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op15_ORAzpX = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						registers.BaseAddressHigh = 0;
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						registers.BaseAddressLow += registers.X;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();
						signals.DataBus;

						registers.A = registers.A | signals.DataBus;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op19_ORAabsY = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressHigh = signals.DataBus;

						registers.InternalRegister = static_cast<std::uint16_t>(registers.BaseAddressLow) + registers.Y;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						registers.BaseAddressLow = registers.InternalRegister & 0xFF;

						if (registers.InternalRegister & 0x100)
							registers.BaseAddressHigh++;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						std::uint8_t value = signals.DataBus;

						registers.A = registers.A | value;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op1D_ORAabsX = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
				case 0:
				{
					signals.AddressBus = registers.PC++;
					memory.Read();
					registers.BaseAddressLow = signals.DataBus;

					return true;
				}

				case 1:
				{
					signals.AddressBus = registers.PC++;
					memory.Read();
					registers.BaseAddressHigh = signals.DataBus;

					registers.InternalRegister = static_cast<std::uint16_t>(registers.BaseAddressLow) + registers.X;

					return true;
				}

				case 2:
				{
					signals.AddressBus = registers.BaseAddress;
					memory.Read();

					registers.BaseAddressLow = registers.InternalRegister & 0xFF;

					if (registers.InternalRegister & 0x100)
						registers.BaseAddressHigh++;

					return true;
				}

				case 3:
				{
					signals.AddressBus = registers.BaseAddress;
					memory.Read();

					std::uint8_t value = signals.DataBus;

					registers.A = registers.A | value;

					if (registers.A == 0)
						registers.Flags |= Flag_Zero;
					else
						registers.Flags &= ~Flag_Zero;

					if (registers.A & 0x80)
						registers.Flags |= Flag_Negative;
					else
						registers.Flags &= ~Flag_Negative;

					signals.Executing = false;
					return true;
				}
				}

				return true;
			};

		constexpr auto Op21_ANDindX = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						registers.BaseAddressHigh = 0;
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();
						registers.BaseAddressLow += registers.X;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress & 0xFF;
						memory.Read();
						registers.InternalRegister = signals.DataBus;

						return true;
					}

					case 3:
					{
						signals.AddressBus = (registers.BaseAddress + 1) & 0xFF;
						memory.Read();
						registers.InternalRegister += signals.DataBus << 8;

						return true;
					}

					case 4:
					{
						signals.AddressBus = registers.InternalRegister;
						memory.Read();

						registers.A = registers.A & signals.DataBus;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op24_BITzp = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						registers.BaseAddressHigh = 0;
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						std::uint8_t result = registers.A & signals.DataBus;

						if (result == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						registers.Flags = (registers.Flags & 0x3F) | (signals.DataBus & 0xC0);

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op25_ANDzp = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						registers.BaseAddressHigh = 0;
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();
						signals.DataBus;

						registers.A = registers.A & signals.DataBus;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op29_AND = [](Registers& registers, Signals& signals, Memory& memory)
			{
				signals.AddressBus = registers.PC++;
				memory.Read();
				std::uint8_t value = signals.DataBus;

				registers.A = registers.A & value;

				if (registers.A == 0)
					registers.Flags |= Flag_Zero;
				else
					registers.Flags &= ~Flag_Zero;

				if (registers.A & 0x80)
					registers.Flags |= Flag_Negative;
				else
					registers.Flags &= ~Flag_Negative;

				signals.Executing = false;
				return true;
			};

		constexpr auto Op2C_BITabs = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressHigh = signals.DataBus;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						std::uint8_t result = registers.A & signals.DataBus;

						if (result == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						registers.Flags = (registers.Flags & 0x3F) | (signals.DataBus & 0xC0);

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op2D_ANDabs = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressHigh = signals.DataBus;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();
						signals.DataBus;

						registers.A = registers.A & signals.DataBus;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op31_ANDindY = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						registers.BaseAddressHigh = 0;
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.BaseAddress & 0xFF;
						memory.Read();
						registers.InternalRegister = signals.DataBus;

						return true;
					}

					case 2:
					{
						signals.AddressBus = (registers.BaseAddress + 1) & 0xFF;
						memory.Read();
						registers.InternalRegister += signals.DataBus << 8;

						registers.BaseAddress = registers.InternalRegister;
						registers.InternalRegister = registers.BaseAddressLow + registers.Y;
						registers.BaseAddressLow = registers.InternalRegister & 0xFF;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						if (registers.InternalRegister & 0x100)
							return true;

						registers.A = registers.A & signals.DataBus;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}

					case 4:
					{
						registers.BaseAddressHigh++;

						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						registers.A = registers.A & signals.DataBus;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op35_ANDzpX = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						registers.BaseAddressHigh = 0;
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						registers.BaseAddressLow += registers.X;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();
						signals.DataBus;

						registers.A = registers.A & signals.DataBus;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op39_ANDabsY = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressHigh = signals.DataBus;

						registers.InternalRegister = static_cast<std::uint16_t>(registers.BaseAddressLow) + registers.Y;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						registers.BaseAddressLow = registers.InternalRegister & 0xFF;

						if (registers.InternalRegister & 0x100)
							registers.BaseAddressHigh++;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						std::uint8_t value = signals.DataBus;

						registers.A = registers.A & value;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op3D_ANDabsX = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressHigh = signals.DataBus;

						registers.InternalRegister = static_cast<std::uint16_t>(registers.BaseAddressLow) + registers.X;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						registers.BaseAddressLow = registers.InternalRegister & 0xFF;

						if (registers.InternalRegister & 0x100)
							registers.BaseAddressHigh++;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						std::uint8_t value = signals.DataBus;

						registers.A = registers.A & value;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op41_EORindX = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						registers.BaseAddressHigh = 0;
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();
						registers.BaseAddressLow += registers.X;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress & 0xFF;
						memory.Read();
						registers.InternalRegister = signals.DataBus;

						return true;
					}

					case 3:
					{
						signals.AddressBus = (registers.BaseAddress + 1) & 0xFF;
						memory.Read();
						registers.InternalRegister += signals.DataBus << 8;

						return true;
					}

					case 4:
					{
						signals.AddressBus = registers.InternalRegister;
						memory.Read();
						signals.DataBus;

						registers.A = registers.A ^ signals.DataBus;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op45_EORzp = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						registers.BaseAddressHigh = 0;
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						registers.A = registers.A ^ signals.DataBus;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op49_EOR = [](Registers& registers, Signals& signals, Memory& memory)
			{
				signals.AddressBus = registers.PC++;
				memory.Read();
				std::uint8_t value = signals.DataBus;

				registers.A = registers.A ^ value;

				if (registers.A == 0)
					registers.Flags |= Flag_Zero;
				else
					registers.Flags &= ~Flag_Zero;

				if (registers.A & 0x80)
					registers.Flags |= Flag_Negative;
				else
					registers.Flags &= ~Flag_Negative;

				signals.Executing = false;
				return true;
			};

		constexpr auto Op4D_EORabs = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressHigh = signals.DataBus;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();
						signals.DataBus;

						registers.A = registers.A ^ signals.DataBus;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op51_EORindY = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						registers.BaseAddressHigh = 0;
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.BaseAddress & 0xFF;
						memory.Read();
						registers.InternalRegister = signals.DataBus;

						return true;
					}

					case 2:
					{
						signals.AddressBus = (registers.BaseAddress + 1) & 0xFF;
						memory.Read();
						registers.InternalRegister += signals.DataBus << 8;

						registers.BaseAddress = registers.InternalRegister;
						registers.InternalRegister = registers.BaseAddressLow + registers.Y;
						registers.BaseAddressLow = registers.InternalRegister & 0xFF;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						if (registers.InternalRegister & 0x100)
							return true;

						registers.A = registers.A ^ signals.DataBus;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}

					case 4:
					{
						registers.BaseAddressHigh++;

						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						registers.A = registers.A ^ signals.DataBus;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op55_EORzpX = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						registers.BaseAddressHigh = 0;
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						registers.BaseAddressLow += registers.X;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						registers.A = registers.A ^ signals.DataBus;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op59_EORabsY = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressHigh = signals.DataBus;

						registers.InternalRegister = static_cast<std::uint16_t>(registers.BaseAddressLow) + registers.Y;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						registers.BaseAddressLow = registers.InternalRegister & 0xFF;

						if (registers.InternalRegister & 0x100)
							registers.BaseAddressHigh++;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						std::uint8_t value = signals.DataBus;

						registers.A = registers.A ^ value;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op5D_EORabsX = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressHigh = signals.DataBus;

						registers.InternalRegister = static_cast<std::uint16_t>(registers.BaseAddressLow) + registers.X;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						registers.BaseAddressLow = registers.InternalRegister & 0xFF;

						if (registers.InternalRegister & 0x100)
							registers.BaseAddressHigh++;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						std::uint8_t value = signals.DataBus;

						registers.A = registers.A ^ value;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

	}

}
