#pragma once

#include "cpu/Flags.h"
#include "cpu/Registers.h"
#include "cpu/Signals.h"
#include "memory/Memory.h"


namespace nvic
{

	namespace opcode
	{

		constexpr auto OpC0_CPY = [](Registers& registers, Signals& signals, Memory& memory)
			{
				signals.AddressBus = registers.PC++;
				memory.Read();

				std::uint8_t result = registers.Y - signals.DataBus;

				if (registers.Y >= signals.DataBus)
					registers.Flags |= Flag_Carry;
				else
					registers.Flags &= ~Flag_Carry;

				if (result == 0)
					registers.Flags |= Flag_Zero;
				else
					registers.Flags &= ~Flag_Zero;

				if (result & 0x80)
					registers.Flags |= Flag_Negative;
				else
					registers.Flags &= ~Flag_Negative;

				signals.Executing = false;
				return true;
			};

		constexpr auto OpC1_CMPindX = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.InternalRegister = signals.DataBus;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress + 1;
						memory.Read();
						registers.InternalRegister += signals.DataBus << 8;

						return true;
					}

					case 4:
					{
						signals.AddressBus = registers.InternalRegister;
						memory.Read();

						std::uint8_t result = registers.A - signals.DataBus;

						if (registers.A >= signals.DataBus)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						if (result == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (result & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto OpC4_CPYzp = [](Registers& registers, Signals& signals, Memory& memory)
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

						std::uint8_t result = registers.Y - signals.DataBus;

						if (registers.Y >= signals.DataBus)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						if (result == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (result & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				signals.Executing = false;
				return true;
			};

		constexpr auto OpC5_CMPzp = [](Registers& registers, Signals& signals, Memory& memory)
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

						std::uint8_t result = registers.A - signals.DataBus;

						if (registers.A >= signals.DataBus)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						if (result == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (result & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				signals.Executing = false;
				return true;
			};

		constexpr auto OpC9_CMP = [](Registers& registers, Signals& signals, Memory& memory)
			{
				signals.AddressBus = registers.PC++;
				memory.Read();

				std::uint8_t result = registers.A - signals.DataBus;

				if (registers.A >= signals.DataBus)
					registers.Flags |= Flag_Carry;
				else
					registers.Flags &= ~Flag_Carry;

				if (result == 0)
					registers.Flags |= Flag_Zero;
				else
					registers.Flags &= ~Flag_Zero;

				if (result & 0x80)
					registers.Flags |= Flag_Negative;
				else
					registers.Flags &= ~Flag_Negative;

				signals.Executing = false;
				return true;
			};

		constexpr auto OpCC_CPYabs = [](Registers& registers, Signals& signals, Memory& memory)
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
						std::uint8_t result = registers.Y - signals.DataBus;

						if (registers.Y >= signals.DataBus)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						if (result == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (result & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto OpCD_CMPabs = [](Registers& registers, Signals& signals, Memory& memory)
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
						std::uint8_t result = registers.A - signals.DataBus;

						if (registers.A >= signals.DataBus)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						if (result == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (result & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto OpD1_CMPindY = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.InternalRegister = registers.BaseAddress;
						signals.AddressBus = registers.InternalRegister;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.InternalRegister + 1;
						memory.Read();
						registers.BaseAddressHigh = signals.DataBus;

						registers.InternalRegister = static_cast<std::uint16_t>(registers.BaseAddressLow) + registers.Y;

						return true;
					}

					case 3:
					{
						registers.BaseAddressLow = registers.InternalRegister & 0xFF;

						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						if (registers.InternalRegister & 0x100)
							return true;

						std::uint8_t result = registers.A - signals.DataBus;

						if (registers.A >= signals.DataBus)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						if (result == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (result & 0x80)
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

						std::uint8_t result = registers.A - signals.DataBus;

						if (registers.A >= signals.DataBus)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						if (result == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (result & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto OpD5_CMPzpX = [](Registers& registers, Signals& signals, Memory& memory)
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

					std::uint8_t result = registers.A - signals.DataBus;

					if (registers.A >= signals.DataBus)
						registers.Flags |= Flag_Carry;
					else
						registers.Flags &= ~Flag_Carry;

					if (result == 0)
						registers.Flags |= Flag_Zero;
					else
						registers.Flags &= ~Flag_Zero;

					if (result & 0x80)
						registers.Flags |= Flag_Negative;
					else
						registers.Flags &= ~Flag_Negative;

					signals.Executing = false;
					return true;
				}
				}

				signals.Executing = false;
				return true;
			};

			constexpr auto OpD9_CMPabsY = [](Registers& registers, Signals& signals, Memory& memory)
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
							registers.BaseAddressLow = registers.InternalRegister & 0xFF;

							signals.AddressBus = registers.BaseAddress;
							memory.Read();

							if (registers.InternalRegister & 0x100)
								return true;

							std::uint8_t result = registers.A - signals.DataBus;

							if (registers.A >= signals.DataBus)
								registers.Flags |= Flag_Carry;
							else
								registers.Flags &= ~Flag_Carry;

							if (result == 0)
								registers.Flags |= Flag_Zero;
							else
								registers.Flags &= ~Flag_Zero;

							if (result & 0x80)
								registers.Flags |= Flag_Negative;
							else
								registers.Flags &= ~Flag_Negative;

							signals.Executing = false;
							return true;
						}

						case 3:
						{
							registers.BaseAddressHigh++;
							signals.AddressBus = registers.BaseAddress;
							memory.Read();
							std::uint8_t result = registers.A - signals.DataBus;

							if (registers.A >= signals.DataBus)
								registers.Flags |= Flag_Carry;
							else
								registers.Flags &= ~Flag_Carry;

							if (result == 0)
								registers.Flags |= Flag_Zero;
							else
								registers.Flags &= ~Flag_Zero;

							if (result & 0x80)
								registers.Flags |= Flag_Negative;
							else
								registers.Flags &= ~Flag_Negative;

							signals.Executing = false;
							return true;
						}
					}

					return true;
				};

		constexpr auto OpDD_CMPabsX = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.BaseAddressLow = registers.InternalRegister & 0xFF;

						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						if (registers.InternalRegister & 0x100)
							return true;

						std::uint8_t result = registers.A - signals.DataBus;

						if (registers.A >= signals.DataBus)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						if (result == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (result & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}

					case 3:
					{
						registers.BaseAddressHigh++;
						signals.AddressBus = registers.BaseAddress;
						memory.Read();
						std::uint8_t result = registers.A - signals.DataBus;

						if (registers.A >= signals.DataBus)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						if (result == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (result & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto OpE0_CPX = [](Registers& registers, Signals& signals, Memory& memory)
			{
				signals.AddressBus = registers.PC++;
				memory.Read();

				std::uint8_t result = registers.X - signals.DataBus;

				if (registers.X >= signals.DataBus)
					registers.Flags |= Flag_Carry;
				else
					registers.Flags &= ~Flag_Carry;

				if (result == 0)
					registers.Flags |= Flag_Zero;
				else
					registers.Flags &= ~Flag_Zero;

				if (result & 0x80)
					registers.Flags |= Flag_Negative;
				else
					registers.Flags &= ~Flag_Negative;

				signals.Executing = false;
				return true;
			};

		constexpr auto OpE4_CPXzp = [](Registers& registers, Signals& signals, Memory& memory)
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

						std::uint8_t result = registers.X - signals.DataBus;

						if (registers.X >= signals.DataBus)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						if (result == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (result & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				signals.Executing = false;
				return true;
			};

		constexpr auto OpEC_CPXabs = [](Registers& registers, Signals& signals, Memory& memory)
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
						std::uint8_t result = registers.X - signals.DataBus;

						if (registers.X >= signals.DataBus)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						if (result == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (result & 0x80)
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
