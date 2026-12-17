#pragma once

#include "cpu/Registers.h"
#include "cpu/Signals.h"
#include "memory/Memory.h"


namespace nvic
{

	namespace opcode
	{

		constexpr auto Op0C_NOPabs = [](Registers& registers, Signals& signals, Memory& memory)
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
						signals.AddressBus = registers.BaseAddress;
						memory.Read();
						registers.BaseAddressHigh = signals.DataBus;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						signals.Executing = false;
						return true;
					}
				}

				signals.Executing = false;
				return true;
			};

		constexpr auto Op33_RLAindY = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.InternalRegisterLow = signals.DataBus;

						return true;
					}
					case 2:
					{
						signals.AddressBus = registers.BaseAddress + 1;
						memory.Read();
						registers.InternalRegisterHigh = signals.DataBus;

						return true;
					}
					case 3:
					{
						registers.InternalRegister8 = ((registers.InternalRegister + registers.Y) & 0x100) ? 1 : 0;
						registers.InternalRegisterLow += registers.Y;

						signals.AddressBus = registers.InternalRegister;
						memory.Read();

						return true;
					}
					case 4:
					{
						registers.InternalRegisterHigh += registers.InternalRegister8;

						signals.AddressBus = registers.InternalRegister;
						memory.Read();
						registers.InternalRegister8 = signals.DataBus;

						return true;
					}
					case 5:
					{
						signals.CPU_IsWriting = true;

						signals.AddressBus = registers.InternalRegister;
						signals.DataBus = registers.InternalRegister8;
						memory.Write();

						std::uint8_t oldCarry = static_cast<std::uint8_t>(registers.Flags & Flag_Carry);

						if (registers.InternalRegister8 & 0x80)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						registers.InternalRegister8 <<= 1;
						registers.InternalRegister8 += oldCarry;

						if (registers.InternalRegister8 == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.InternalRegister8 & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						return true;
					}
					case 6:
					{
						signals.CPU_IsWriting = true;

						signals.AddressBus = registers.InternalRegister;
						signals.DataBus = registers.InternalRegister8;
						memory.Write();

						registers.A = registers.A & signals.DataBus;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				signals.Executing = false;
				return true;
			};

		constexpr auto Op34_NOPzpX = [](Registers& registers, Signals& signals, Memory& memory)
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

						signals.Executing = false;
						return true;
					}
				}

				signals.Executing = false;
				return true;
			};

		constexpr auto Op3A_NOP = [](Registers& registers, Signals& signals, Memory& memory)
			{
				signals.AddressBus = registers.PC;
				memory.Read();

				signals.Executing = false;
				return true;
			};

		constexpr auto Op7F_RRCabsX = [](Registers& registers, Signals& signals, Memory& memory)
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

						registers.InternalRegister = registers.BaseAddressLow + registers.X;
						registers.BaseAddressLow = registers.InternalRegister & 0xFF;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();

						if (registers.InternalRegister & 0x100)
							registers.BaseAddressHigh++;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Read();
						registers.InternalRegister8 = signals.DataBus;

						return true;
					}

					case 4:
					{
						signals.CPU_IsWriting = true;

						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.InternalRegister8;
						memory.Write();

						std::uint8_t oldCarry = static_cast<std::uint8_t>(registers.Flags & Flag_Carry);

						if (registers.InternalRegister8 & 0x01)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						registers.InternalRegister8 >>= 1;
						registers.InternalRegister8 += (oldCarry << 7);

						if (registers.InternalRegister8 == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.InternalRegister8 & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						return true;
					}

					case 5:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.InternalRegister8;
						memory.Write();

						std::uint8_t carry = static_cast<std::uint8_t>(registers.Flags & Flag_Carry);
						std::uint16_t result = static_cast<std::uint8_t>(registers.A) + static_cast<std::uint8_t>(signals.DataBus) + static_cast<std::uint8_t>(carry);

						auto A = registers.A;

						if (registers.Flags & Flag_Decimal)
						{
							auto n1 = (registers.A & 0x0F) + (signals.DataBus & 0x0F) + carry;
							std::uint8_t halfCarry{};

							if (n1 > 9)
							{
								n1 += 6;
								halfCarry = 1;
							}

							auto n2 = (registers.A >> 4) + (signals.DataBus >> 4) + halfCarry;

							if (n2 > 9)
							{
								n2 += 6;
								result |= 0x100;
							}

							registers.A = ((n2 & 0xF) << 4) + (n1 & 0x0F);
						}
						else
						{
							registers.A = static_cast<std::uint8_t>(result);
						}

						if (result & 0x100)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						if (registers.A == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.A & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						if ((~(A ^ signals.DataBus) & (A ^ static_cast<std::uint8_t>(result))) & 0x80)
							registers.Flags |= Flag_Overflow;
						else
							registers.Flags &= ~Flag_Overflow;

						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				signals.Executing = false;
				return true;
			};

			constexpr auto OpF4_NOPzpX = [](Registers& registers, Signals& signals, Memory& memory)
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
					
							signals.Executing = false;
							return true;
						}
					}

					signals.Executing = false;
					return true;
				};

	}
}
