#pragma once

#include "cpu/Registers.h"
#include "cpu/Signals.h"
#include "memory/Memory.h"


namespace nvic
{

	namespace opcode
	{

		constexpr auto Op00_BRK = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						if (!signals.CPU_BreakInterrupt && !signals.CPU_BreakNMI) signals.AddressBus = registers.PC++;
						else signals.AddressBus = registers.PC;
						memory.Read();

						return true;
					}

					case 1:
					{
						signals.CPU_IsWriting = true;

						signals.AddressBus = 0x100 + registers.StackPointer--;
						signals.DataBus = registers.PC >> 8;
						memory.Write();

						return true;
					}

					case 2:
					{
						signals.CPU_IsWriting = true;

						signals.AddressBus = 0x100 + registers.StackPointer--;
						signals.DataBus = registers.PC & 0xFF;
						memory.Write();

						return true;
					}

					case 3:
					{
						signals.CPU_IsWriting = true;
						
						if (!signals.CPU_BreakInterrupt && !signals.CPU_BreakNMI)
							registers.Flags |= Flag_Break | Flag_Unused;
						else
							registers.Flags |= Flag_Unused;

						signals.AddressBus = 0x100 + registers.StackPointer--;
						signals.DataBus = registers.Flags;
						memory.Write();
						
						registers.Flags |= Flag_Interrupt;

						signals.CPU_IsWriting = false;

						return true;
					}

					case 4:
					{
						if (signals.CPU_BreakNMI) signals.AddressBus = 0xFFFA;
						else signals.AddressBus = 0xFFFE;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 5:
					{
						if (signals.CPU_BreakNMI) signals.AddressBus = 0xFFFB;
						else signals.AddressBus = 0xFFFF;
						memory.Read();
						registers.BaseAddressHigh = signals.DataBus;

						registers.PC = registers.BaseAddress;

						signals.Executing = false;
						return true;
					}
				}

				signals.Executing = false;
				return true;
			};

		constexpr auto Op20_JSR = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.InternalRegister8 = signals.DataBus;

						return true;
					}
					case 1:
					{
						signals.AddressBus = 0x100 + registers.StackPointer;
						memory.Read();

						return true;
					}
					case 2:
					{
						signals.CPU_IsWriting = true;

						signals.AddressBus = 0x100 + registers.StackPointer--;
						signals.DataBus = registers.PC >> 8;
						memory.Write();

						return true;
					}
					case 3:
					{
						signals.CPU_IsWriting = true;

						signals.AddressBus = 0x100 + registers.StackPointer--;
						signals.DataBus = registers.PC & 0xFF;
						memory.Write();

						signals.CPU_IsWriting = false;

						return true;
					}
					case 4:
					{
						signals.AddressBus = registers.PC;
						memory.Read();

						registers.PC = (signals.DataBus << 8) + registers.InternalRegister8;
						signals.Executing = false;
					}
				}

				return true;
			};

		constexpr auto Op40_RTI = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						signals.AddressBus = registers.PC;
						memory.Read();

						return true;
					}

					case 1:
					{
						signals.AddressBus = 0x100 + registers.StackPointer++;
						memory.Read();

						return true;
					}

					case 2:
					{
						signals.AddressBus = 0x100 + registers.StackPointer++;
						memory.Read();
						registers.Flags = signals.DataBus & 0xCF;

						return true;
					}

					case 3:
					{
						signals.AddressBus = 0x100 + registers.StackPointer++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 4:
					{
						signals.AddressBus = 0x100 + registers.StackPointer;
						memory.Read();
						registers.BaseAddressHigh = signals.DataBus;

						registers.PC = registers.BaseAddress;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op4C_JMP = [](Registers& registers, Signals& signals, Memory& memory)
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
						signals.AddressBus = registers.PC;
						memory.Read();
						registers.BaseAddressHigh = signals.DataBus;
						
						registers.PC = registers.BaseAddress;

						signals.Executing = false;
						return true;
					}
				}

				return false;
			};

		constexpr auto Op60_RTS = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						signals.AddressBus = registers.PC;
						memory.Read();

						return true;
					}

					case 1:
					{
						signals.AddressBus = 0x100 + registers.StackPointer++;
						memory.Read();

						return true;
					}

					case 2:
					{
						signals.AddressBus = 0x100 + registers.StackPointer++;
						memory.Read();

						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 3:
					{
						signals.AddressBus = 0x100 + registers.StackPointer;
						memory.Read();

						registers.BaseAddressHigh = signals.DataBus;

						return true;
					}

					case 4:
					{
						registers.PC = registers.BaseAddress;

						signals.AddressBus = registers.PC;
						memory.Read();

						registers.PC++;

						signals.Executing = false;
						return true;
					}

				}

				return true;
			};

		constexpr auto Op6C_JMPind = [](Registers& registers, Signals& signals, Memory& memory)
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

						registers.InternalRegister = registers.BaseAddress;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.InternalRegister;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.InternalRegister + 1;
						memory.Read();
						registers.BaseAddressHigh = signals.DataBus;

						registers.PC = registers.BaseAddress;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto OpDC_NOP3bytes = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.PC++;
						memory.Read();

						signals.Executing = false;
						return true;
					}
				}

				signals.Executing = false;
				return true;
			};

		constexpr auto OpEA_NOP = [](Registers& registers, Signals& signals, Memory& memory)
			{
				signals.AddressBus = registers.PC;
				memory.Read();

				signals.Executing = false;
				return true;
			};

//		constexpr auto OpFF_IRQ = [](Registers& registers, Signals& signals, Memory& memory)
//			{
//				switch (signals.ExecutionCycle++)
//				{
//					case 0:
//					{
//						signals.AddressBus = registers.PC;
//						memory.Read();
//
//						return true;
//					}
//
//					case 1:
//					{
//						signals.CPU_IsWriting = true;
//
//						signals.AddressBus = 0x100 + registers.StackPointer--;
//						signals.DataBus = registers.PC >> 8;
//						memory.Write();
//
//
//						return true;
//					}
//
//					case 2:
//					{
//						signals.CPU_IsWriting = true;
//
//						signals.AddressBus = 0x100 + registers.StackPointer--;
//						signals.DataBus = registers.PC & 0xFF;
//						memory.Write();
//
//						return true;
//					}
//
//					case 3:
//					{
//						signals.CPU_IsWriting = true;
//
//						signals.AddressBus = 0x100 + registers.StackPointer--;
//						registers.InternalRegister8 = registers.Flags;
//						signals.DataBus = registers.InternalRegister8;
//						memory.Write();
//
//						registers.Flags |= Flag_Interrupt | Flag_Unused;
//						signals.CPU_IsWriting = true;
//
//						return true;
//					}
//
//					case 4:
//					{
//						if (signals.CPU_BreakNMI) signals.AddressBus = 0xFFFA;
//						else signals.AddressBus = 0xFFFE;
//						memory.Read();
//						registers.BaseAddressLow = signals.DataBus;
//
//						return true;
//					}
//
//					case 5:
//					{
//						if (signals.CPU_BreakNMI) signals.AddressBus = 0xFFFB;
//						else signals.AddressBus = 0xFFFF;
//						memory.Read();
//						registers.BaseAddressHigh = signals.DataBus;
//
//						registers.PC = registers.BaseAddress;
//
//						signals.Executing = false;
//						return true;
//					}
//				}
//
//				signals.Executing = false;
//				return true;
//			};


	}

}
