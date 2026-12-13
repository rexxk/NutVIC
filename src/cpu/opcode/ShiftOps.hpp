#pragma once

#include "cpu/Flags.h"
#include "cpu/Registers.h"
#include "cpu/Signals.h"
#include "memory/Memory.h"


namespace nvic
{

	namespace opcode
	{

		constexpr auto Op06_ASLzp = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.InternalRegister8 = signals.DataBus;
						signals.CPU_IsWriting = true;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Write();
						signals.CPU_IsWriting = true;

						if (registers.InternalRegister8 & 0x80)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						registers.InternalRegister8 <<= 1;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.InternalRegister8;
						memory.Write();
						signals.CPU_IsWriting = false;

						if (registers.InternalRegister8 == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.InternalRegister8 & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op0A_ASL = [](Registers& registers, Signals& signals, Memory& memory)
			{
				signals.AddressBus = registers.PC;
				memory.Read();

				if (registers.A & 0x80)
					registers.Flags |= Flag_Carry;
				else
					registers.Flags &= ~Flag_Carry;

				registers.A <<= 1;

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

		constexpr auto Op0E_ASLabs = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.InternalRegister8 = signals.DataBus;
						signals.CPU_IsWriting = true;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Write();
						signals.CPU_IsWriting = true;

						if (registers.InternalRegister8 & 0x80)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						registers.InternalRegister8 <<= 1;

						return true;
					}

					case 4:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.InternalRegister8;
						memory.Write();
						signals.CPU_IsWriting = false;

						if (registers.InternalRegister8 == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.InternalRegister8 & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op16_ASLzpX = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.InternalRegister8 = signals.DataBus;
						signals.CPU_IsWriting = true;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Write();
						signals.CPU_IsWriting = true;

						if (registers.InternalRegister8 & 0x80)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						registers.InternalRegister8 <<= 1;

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

					case 4:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.InternalRegister8;
						memory.Write();
						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op1E_ASLabsX = [](Registers& registers, Signals& signals, Memory& memory)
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

						return true;
					}

					case 2:
					{
						registers.BaseAddressLow = registers.InternalRegister & 0xFF;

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
						signals.CPU_IsWriting = true;

						return true;
					}

					case 4:
					{

						signals.AddressBus = registers.BaseAddress;
						memory.Write();
						signals.CPU_IsWriting = true;

						if (registers.InternalRegister8 & 0x80)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						registers.InternalRegister8 <<= 1;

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
						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};


		constexpr auto Op26_ROLzp = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.InternalRegister8 = signals.DataBus;
						signals.CPU_IsWriting = true;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Write();
						signals.CPU_IsWriting = true;

						std::uint8_t oldCarry = static_cast<std::uint8_t>(registers.Flags & Flag_Carry);

						if (registers.InternalRegister8 & 0x80)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						registers.InternalRegister8 <<= 1;
						registers.InternalRegister8 += oldCarry;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.InternalRegister8;
						memory.Write();
						signals.CPU_IsWriting = false;

						if (registers.InternalRegister8 == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.InternalRegister8 & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op2A_ROL = [](Registers& registers, Signals& signals, Memory& memory)
			{
				signals.AddressBus = registers.PC;
				memory.Read();

				std::uint8_t oldCarry = static_cast<std::uint8_t>(registers.Flags & Flag_Carry);
				
				if (registers.A & 0x80)
					registers.Flags |= Flag_Carry;
				else
					registers.Flags &= ~Flag_Carry;

				registers.A <<= 1;
				registers.A += oldCarry;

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

		constexpr auto Op2E_ROLabs = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.InternalRegister8 = signals.DataBus;
						signals.CPU_IsWriting = true;

						return true;
					}
					
					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Write();
						signals.CPU_IsWriting = true;

						std::uint8_t oldCarry = static_cast<std::uint8_t>(registers.Flags & Flag_Carry);

						if (registers.InternalRegister8 & 0x80)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						registers.InternalRegister8 <<= 1;
						registers.InternalRegister8 += oldCarry;

						return true;
					}

					case 4:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.InternalRegister8;
						memory.Write();
						signals.CPU_IsWriting = false;

						if (registers.InternalRegister8 == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.InternalRegister8 & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op36_ROLzpX = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.InternalRegister8 = signals.DataBus;
						signals.CPU_IsWriting = true;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Write();
						signals.CPU_IsWriting = true;

						std::uint8_t oldCarry = static_cast<std::uint8_t>(registers.Flags & Flag_Carry);

						if (registers.InternalRegister8 & 0x80)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						registers.InternalRegister8 <<= 1;
						registers.InternalRegister8 += oldCarry;

						return true;
					}

					case 4:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.InternalRegister8;
						memory.Write();
						signals.CPU_IsWriting = false;

						if (registers.InternalRegister8 == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.InternalRegister8 & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op3E_ROLabsX = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.InternalRegister8 = signals.DataBus;
						signals.CPU_IsWriting = true;

						return true;
					}

					case 4:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Write();
						signals.CPU_IsWriting = true;

						std::uint8_t oldCarry = static_cast<std::uint8_t>(registers.Flags & Flag_Carry);

						if (registers.InternalRegister8 & 0x80)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						registers.InternalRegister8 <<= 1;
						registers.InternalRegister8 += oldCarry;

						return true;
					}

					case 5:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.InternalRegister8;
						memory.Write();
						signals.CPU_IsWriting = false;

						if (registers.InternalRegister8 == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.InternalRegister8 & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op46_LSRzp = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.InternalRegister8 = signals.DataBus;
						signals.CPU_IsWriting = true;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Write();
						signals.CPU_IsWriting = true;

						if (registers.InternalRegister8 & 0x01)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						registers.InternalRegister8 >>= 1;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.InternalRegister8;
						memory.Write();
						signals.CPU_IsWriting = false;

						if (registers.InternalRegister8 == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						registers.Flags &= 0x7F;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op4A_LSR = [](Registers& registers, Signals& signals, Memory& memory)
			{
				signals.AddressBus = registers.PC;
				memory.Read();

				if (registers.A & 0x01)
					registers.Flags |= Flag_Carry;
				else
					registers.Flags &= ~Flag_Carry;

				registers.A >>= 1;

				if (registers.A == 0)
					registers.Flags |= Flag_Zero;
				else
					registers.Flags &= ~Flag_Zero;

				registers.Flags &= 0x7F;

				signals.Executing = false;
				return true;
			};

		constexpr auto Op4E_LSRabs = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.InternalRegister8 = signals.DataBus;
						signals.CPU_IsWriting = true;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Write();
						signals.CPU_IsWriting = true;

						if (registers.InternalRegister8 & 0x01)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						registers.InternalRegister8 >>= 1;

						return true;
					}

					case 4:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.InternalRegister8;
						memory.Write();
						signals.CPU_IsWriting = false;

						if (registers.InternalRegister8 == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						registers.Flags &= 0x7F;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op56_LSRzpX = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.InternalRegister8 = signals.DataBus;
						signals.CPU_IsWriting = true;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Write();
						signals.CPU_IsWriting = true;

						if (registers.InternalRegister8 & 0x01)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						registers.InternalRegister8 >>= 1;

						if (registers.InternalRegister8 == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						registers.Flags &= 0x7F;

						return true;
					}

					case 4:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.InternalRegister8;
						memory.Write();
						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op5E_LSRabsX = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.InternalRegister8 = signals.DataBus;
						signals.CPU_IsWriting = true;

						return true;
					}

					case 4:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Write();
						signals.CPU_IsWriting = true;

						if (registers.InternalRegister8 & 0x01)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						registers.InternalRegister8 >>= 1;

						return true;
					}

					case 5:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.InternalRegister8;
						memory.Write();
						signals.CPU_IsWriting = false;

						if (registers.InternalRegister8 == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						registers.Flags &= 0x7F;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op66_RORzp = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.InternalRegister8 = signals.DataBus;
						signals.CPU_IsWriting = true;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Write();
						signals.CPU_IsWriting = true;

						std::uint8_t oldCarry = static_cast<std::uint8_t>(registers.Flags & Flag_Carry);

						if (registers.InternalRegister8 & 0x01)
							registers.Flags |= Flag_Carry;
						else
							registers.Flags &= ~Flag_Carry;

						registers.InternalRegister8 >>= 1;
						registers.InternalRegister8 += (oldCarry << 7);

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.InternalRegister8;
						memory.Write();
						signals.CPU_IsWriting = false;

						if (registers.InternalRegister8 == 0)
							registers.Flags |= Flag_Zero;
						else
							registers.Flags &= ~Flag_Zero;

						if (registers.InternalRegister8 & 0x80)
							registers.Flags |= Flag_Negative;
						else
							registers.Flags &= ~Flag_Negative;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op6A_ROR = [](Registers& registers, Signals& signals, Memory& memory)
			{
				signals.AddressBus = registers.PC;
				memory.Read();

				std::uint8_t oldCarry = static_cast<std::uint8_t>(registers.Flags & Flag_Carry);

				if (registers.A & 0x01)
					registers.Flags |= Flag_Carry;
				else
					registers.Flags &= ~Flag_Carry;

				registers.A >>= 1;
				registers.A += (oldCarry << 7);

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

		constexpr auto Op6E_RORabs = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.InternalRegister8 = signals.DataBus;
						signals.CPU_IsWriting = true;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Write();
						signals.CPU_IsWriting = true;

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

					case 4:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.InternalRegister8;
						memory.Write();
						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op76_RORzpX = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.InternalRegister8 = signals.DataBus;
						signals.CPU_IsWriting = true;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Write();
						signals.CPU_IsWriting = true;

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

					case 4:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.InternalRegister8;
						memory.Write();
						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op7E_RORabsX = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.InternalRegister8 = signals.DataBus;
						signals.CPU_IsWriting = true;

						return true;
					}

					case 4:
					{
						signals.AddressBus = registers.BaseAddress;
						memory.Write();
						signals.CPU_IsWriting = true;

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
						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

	}

}
