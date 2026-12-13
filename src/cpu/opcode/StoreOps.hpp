#pragma once

#include "cpu/Flags.h"
#include "cpu/Registers.h"
#include "cpu/Signals.h"
#include "memory/Memory.h"


namespace nvic
{

	namespace opcode
	{

		constexpr auto Op81_STAindX = [](Registers& registers, Signals& signals, Memory& memory)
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
						signals.CPU_IsWriting = true;

						return true;
					}

					case 4:
					{
						signals.AddressBus = registers.InternalRegister;
						signals.DataBus = registers.A;
						memory.Write();
						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op84_STYzp = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						registers.BaseAddressHigh = 0;

						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;
						signals.CPU_IsWriting = true;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.Y;
						memory.Write();
						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op85_STAzp = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						registers.BaseAddressHigh = 0;

						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;
						signals.CPU_IsWriting = true;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.A;
						memory.Write();
						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op86_STXzp = [](Registers& registers, Signals& signals, Memory& memory)
			{
				switch (signals.ExecutionCycle++)
				{
					case 0:
					{
						registers.BaseAddressHigh = 0;

						signals.AddressBus = registers.PC++;
						memory.Read();
						registers.BaseAddressLow = signals.DataBus;
						signals.CPU_IsWriting = true;

						return true;
					}

					case 1:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.X;
						memory.Write();
						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op8C_STYabs = [](Registers& registers, Signals& signals, Memory& memory)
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
						signals.CPU_IsWriting = true;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.Y;
						memory.Write();
						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op8D_STAabs = [](Registers& registers, Signals& signals, Memory& memory)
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
						signals.CPU_IsWriting = true;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.A;
						memory.Write();
						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op8E_STXabs = [](Registers& registers, Signals& signals, Memory& memory)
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
						signals.CPU_IsWriting = true;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.X;
						memory.Write();
						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op91_STAindY = [](Registers& registers, Signals& signals, Memory& memory)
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
							registers.BaseAddressHigh++;

						signals.CPU_IsWriting = true;

						return true;
					}

					case 4:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.A;
						memory.Write();
						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				return true;			
			};

		constexpr auto Op94_STYzpX = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.BaseAddressLow += registers.X;
						signals.AddressBus = registers.BaseAddress;
						memory.Read();
						signals.CPU_IsWriting = true;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.Y;
						memory.Write();
						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op95_STAzpX = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.BaseAddressLow += registers.X;
						signals.AddressBus = registers.BaseAddress;
						memory.Read();
						signals.CPU_IsWriting = true;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.A;
						memory.Write();
						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op96_STXzpY = [](Registers& registers, Signals& signals, Memory& memory)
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
						registers.BaseAddressLow += registers.Y;
						signals.AddressBus = registers.BaseAddress;
						memory.Read();
						signals.CPU_IsWriting = true;

						return true;
					}

					case 2:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.X;
						memory.Write();
						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op99_STAabsY = [](Registers& registers, Signals& signals, Memory& memory)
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
							registers.BaseAddressHigh++;

						signals.CPU_IsWriting = true;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.A;
						memory.Write();
						signals.CPU_IsWriting = false;

						signals.Executing = false;
						return true;
					}
				}

				return true;
			};

		constexpr auto Op9D_STAabsX = [](Registers& registers, Signals& signals, Memory& memory)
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
							registers.BaseAddressHigh++;

						signals.CPU_IsWriting = true;

						return true;
					}

					case 3:
					{
						signals.AddressBus = registers.BaseAddress;
						signals.DataBus = registers.A;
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
