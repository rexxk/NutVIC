#include "CPU/CPU.h"

#include "cpu/opcode/BranchOps.hpp"
#include "cpu/opcode/CompareOps.hpp"
#include "cpu/opcode/ExecutionControl.hpp"
#include "cpu/opcode/LoadOps.hpp"
#include "cpu/opcode/LogicOps.hpp"
#include "cpu/opcode/MathOps.hpp"
#include "cpu/opcode/ShiftOps.hpp"
#include "cpu/opcode/StackOps.hpp"
#include "cpu/opcode/StatusControl.hpp"
#include "cpu/opcode/StoreOps.hpp"
#include "cpu/opcode/TransferOps.hpp"

#include "memory/Memory.h"

#include <chrono>
#include <cstdint>
#include <print>


namespace nvic
{

	constexpr std::uint16_t ResetVector = 0xFFFC;

	constexpr auto NotImplementedOpCode = [](Registers& registers, Signals& signals, Memory& memory)
		{
			// 0xFE is used to halt execution in automatic tests
			if (signals.DataBus != 0xF7)
				std::println("OpCode {:02x} is not implemented", signals.DataBus);

			return false;
		};


//	CPU::CPU(Clock& clock, Signals& signals)
//		: m_Clock(clock), m_Signals(signals)
	CPU::CPU(Signals& signals)
		: m_Signals(signals)
	{
		m_Registers.PC = ResetVector;

		for (auto i = 0; i < 256; i++)
			m_OpCodes.at(i) = NotImplementedOpCode;

		m_OpCodes[0x00] = opcode::Op00_BRK;
		m_OpCodes[0x01] = opcode::Op01_ORAindX;
		m_OpCodes[0x05] = opcode::Op05_ORAzp;
		m_OpCodes[0x06] = opcode::Op06_ASLzp;
		m_OpCodes[0x08] = opcode::Op08_PHP;
		m_OpCodes[0x09] = opcode::Op09_ORA;
		m_OpCodes[0x0A] = opcode::Op0A_ASL;
		m_OpCodes[0x0D] = opcode::Op0D_ORAabs;
		m_OpCodes[0x0E] = opcode::Op0E_ASLabs;
		m_OpCodes[0x10] = opcode::Op10_BPL;
		m_OpCodes[0x11] = opcode::Op11_ORAindY;
//		m_OpCodes[0x13] = ...;						// INVALID
		m_OpCodes[0x15] = opcode::Op15_ORAzpX;
		m_OpCodes[0x16] = opcode::Op16_ASLzpX;
		m_OpCodes[0x18] = opcode::Op18_CLC;
		m_OpCodes[0x19] = opcode::Op19_ORAabsY;
		m_OpCodes[0x1D] = opcode::Op1D_ORAabsX;
		m_OpCodes[0x1E] = opcode::Op1E_ASLabsX;
		m_OpCodes[0x20] = opcode::Op20_JSR;
		m_OpCodes[0x21] = opcode::Op21_ANDindX;
		m_OpCodes[0x24] = opcode::Op24_BITzp;
		m_OpCodes[0x25] = opcode::Op25_ANDzp;
		m_OpCodes[0x26] = opcode::Op26_ROLzp;
		m_OpCodes[0x28] = opcode::Op28_PLP;
		m_OpCodes[0x29] = opcode::Op29_AND;
		m_OpCodes[0x2A] = opcode::Op2A_ROL;
		m_OpCodes[0x2C] = opcode::Op2C_BITabs;
		m_OpCodes[0x2D] = opcode::Op2D_ANDabs;
		m_OpCodes[0x2E] = opcode::Op2E_ROLabs;
		m_OpCodes[0x30] = opcode::Op30_BMI;
		m_OpCodes[0x31] = opcode::Op31_ANDindY;
		m_OpCodes[0x35] = opcode::Op35_ANDzpX;
		m_OpCodes[0x36] = opcode::Op36_ROLzpX;
		m_OpCodes[0x38] = opcode::Op38_SEC;
		m_OpCodes[0x39] = opcode::Op39_ANDabsY;
		m_OpCodes[0x3D] = opcode::Op3D_ANDabsX;
		m_OpCodes[0x3E] = opcode::Op3E_ROLabsX;
		m_OpCodes[0x40] = opcode::Op40_RTI;
		m_OpCodes[0x41] = opcode::Op41_EORindX;
		m_OpCodes[0x45] = opcode::Op45_EORzp;
		m_OpCodes[0x46] = opcode::Op46_LSRzp;
		m_OpCodes[0x48] = opcode::Op48_PHA;
		m_OpCodes[0x49] = opcode::Op49_EOR;
		m_OpCodes[0x4A] = opcode::Op4A_LSR;
		m_OpCodes[0x4C] = opcode::Op4C_JMP;
		m_OpCodes[0x4D] = opcode::Op4D_EORabs;
		m_OpCodes[0x4E] = opcode::Op4E_LSRabs;
		m_OpCodes[0x50] = opcode::Op50_BVC;
		m_OpCodes[0x51] = opcode::Op51_EORindY;
		m_OpCodes[0x55] = opcode::Op55_EORzpX;
		m_OpCodes[0x56] = opcode::Op56_LSRzpX;
		m_OpCodes[0x58] = opcode::Op58_CLI;
		m_OpCodes[0x59] = opcode::Op59_EORabsY;
		m_OpCodes[0x5D] = opcode::Op5D_EORabsX;
		m_OpCodes[0x5E] = opcode::Op5E_LSRabsX;
		m_OpCodes[0x60] = opcode::Op60_RTS;
		m_OpCodes[0x61] = opcode::Op61_ADCindX;
		m_OpCodes[0x65] = opcode::Op65_ADCzp;
		m_OpCodes[0x66] = opcode::Op66_RORzp;
		m_OpCodes[0x68] = opcode::Op68_PLA;
		m_OpCodes[0x69] = opcode::Op69_ADC;
		m_OpCodes[0x6A] = opcode::Op6A_ROR;
		m_OpCodes[0x6C] = opcode::Op6C_JMPind;
		m_OpCodes[0x6D] = opcode::Op6D_ADCabs;
		m_OpCodes[0x6E] = opcode::Op6E_RORabs;
		m_OpCodes[0x70] = opcode::Op70_BVS;
		m_OpCodes[0x71] = opcode::Op71_ADCindY;
		m_OpCodes[0x75] = opcode::Op75_ADCzpX;
		m_OpCodes[0x76] = opcode::Op76_RORzpX;
		m_OpCodes[0x78] = opcode::Op78_SEI;
		m_OpCodes[0x79] = opcode::Op79_ADCabsY;
		m_OpCodes[0x7A] = opcode::OpEA_NOP;				// INVALID OP - treated as NOP
		m_OpCodes[0x7D] = opcode::Op7D_ADCabsX;
		m_OpCodes[0x7E] = opcode::Op7E_RORabsX;
		m_OpCodes[0x81] = opcode::Op81_STAindX;
		m_OpCodes[0x84] = opcode::Op84_STYzp;
		m_OpCodes[0x85] = opcode::Op85_STAzp;
		m_OpCodes[0x86] = opcode::Op86_STXzp;
		m_OpCodes[0x88] = opcode::Op88_DEY;
		m_OpCodes[0x8A] = opcode::Op8A_TXA;
		m_OpCodes[0x8C] = opcode::Op8C_STYabs;
		m_OpCodes[0x8D] = opcode::Op8D_STAabs;
		m_OpCodes[0x8E] = opcode::Op8E_STXabs;
		m_OpCodes[0x90] = opcode::Op90_BCC;
		m_OpCodes[0x91] = opcode::Op91_STAindY;
		m_OpCodes[0x94] = opcode::Op94_STYzpX;
		m_OpCodes[0x95] = opcode::Op95_STAzpX;
		m_OpCodes[0x96] = opcode::Op96_STXzpY;
		m_OpCodes[0x98] = opcode::Op98_TYA;
		m_OpCodes[0x99] = opcode::Op99_STAabsY;
		m_OpCodes[0x9A] = opcode::Op9A_TXS;
		m_OpCodes[0x9D] = opcode::Op9D_STAabsX;
		m_OpCodes[0xA0] = opcode::OpA0_LDY;
		m_OpCodes[0xA1] = opcode::OpA1_LDAindX;
		m_OpCodes[0xA2] = opcode::OpA2_LDX;
		m_OpCodes[0xA4] = opcode::OpA4_LDYzp;
		m_OpCodes[0xA5] = opcode::OpA5_LDAzp;
		m_OpCodes[0xA6] = opcode::OpA6_LDXzp;
		m_OpCodes[0xA8] = opcode::OpA8_TAY;
		m_OpCodes[0xA9] = opcode::OpA9_LDA;
		m_OpCodes[0xAA] = opcode::OpAA_TAX;
		m_OpCodes[0xAC] = opcode::OpAC_LDYabs;
		m_OpCodes[0xAD] = opcode::OpAD_LDAabs;
		m_OpCodes[0xAE] = opcode::OpAE_LDXabs;
		m_OpCodes[0xB0] = opcode::OpB0_BCS;
		m_OpCodes[0xB1] = opcode::OpB1_LDAindY;
		m_OpCodes[0xB4] = opcode::OpB4_LDYzpX;
		m_OpCodes[0xB5] = opcode::OpB5_LDAzpX;
		m_OpCodes[0xB6] = opcode::OpB6_LDXzpY;
		m_OpCodes[0xB8] = opcode::OpB8_CLV;
		m_OpCodes[0xB9] = opcode::OpB9_LDAabsY;
		m_OpCodes[0xBA] = opcode::OpBA_TSX;
		m_OpCodes[0xBC] = opcode::OpBC_LDYabsX;
		m_OpCodes[0xBD] = opcode::OpBD_LDAabsX;
		m_OpCodes[0xBE] = opcode::OpBE_LDXabsY;
		m_OpCodes[0xC0] = opcode::OpC0_CPY;
		m_OpCodes[0xC1] = opcode::OpC1_CMPindX;
		m_OpCodes[0xC4] = opcode::OpC4_CPYzp;
		m_OpCodes[0xC5] = opcode::OpC5_CMPzp;
		m_OpCodes[0xC6] = opcode::OpC6_DECzp;
		m_OpCodes[0xC8] = opcode::OpC8_INY;
		m_OpCodes[0xC9] = opcode::OpC9_CMP;
		m_OpCodes[0xCA] = opcode::OpCA_DEX;
		m_OpCodes[0xCC] = opcode::OpCC_CPYabs;
		m_OpCodes[0xCD] = opcode::OpCD_CMPabs;
		m_OpCodes[0xCE] = opcode::OpCE_DECabs;
		m_OpCodes[0xD0] = opcode::OpD0_BNE;
		m_OpCodes[0xD1] = opcode::OpD1_CMPindY;
		m_OpCodes[0xD5] = opcode::OpD5_CMPzpX;
		m_OpCodes[0xD6] = opcode::OpD6_DECzpX;
		m_OpCodes[0xD8] = opcode::OpD8_CLD;
		m_OpCodes[0xD9] = opcode::OpD9_CMPabsY;
		m_OpCodes[0xDC] = opcode::OpDC_NOP3bytes;		// INVALID OP
		m_OpCodes[0xDD] = opcode::OpDD_CMPabsX;
		m_OpCodes[0xDE] = opcode::OpDE_DECabsX;
		m_OpCodes[0xE0] = opcode::OpE0_CPX;
		m_OpCodes[0xE1] = opcode::OpE1_SBCindX;
		m_OpCodes[0xE4] = opcode::OpE4_CPXzp;
		m_OpCodes[0xE5] = opcode::OpE5_SBCzp;
		m_OpCodes[0xE6] = opcode::OpE6_INCzp;
		m_OpCodes[0xE8] = opcode::OpE8_INX;
		m_OpCodes[0xE9] = opcode::OpE9_SBC;
		m_OpCodes[0xEA] = opcode::OpEA_NOP;
		m_OpCodes[0xEC] = opcode::OpEC_CPXabs;
		m_OpCodes[0xED] = opcode::OpED_SBCabs;
		m_OpCodes[0xEE] = opcode::OpEE_INCabs;
		m_OpCodes[0xF0] = opcode::OpF0_BEQ;
		m_OpCodes[0xF1] = opcode::OpF1_SBCindY;
		m_OpCodes[0xF5] = opcode::OpF5_SBCzpX;
		m_OpCodes[0xF6] = opcode::OpF6_INCzpX;
		m_OpCodes[0xF8] = opcode::OpF8_SED;
		m_OpCodes[0xF9] = opcode::OpF9_SBCabsY;
		m_OpCodes[0xFD] = opcode::OpFD_SBCabsX;
		m_OpCodes[0xFE] = opcode::OpFE_INCabsX;
		m_OpCodes[0xFF] = opcode::OpFF_IRQ;
	}

	auto CPU::Reset(bool test) -> void
	{
		if (test)
			m_Registers.PC = 0x0400;
		else
			m_Registers.PC = ResetVector;
	}

	auto CPU::SetMemory(Memory* memory) -> void
	{
		m_Memory = memory;
	}

	auto CPU::ExecuteThread() -> void
	{
		while (m_Running.load())
		{

		}
	}

	auto CPU::Update() -> void
	{
		m_Signals.CPU_IOPort &= 0xEF;
		m_Signals.CPU_IOPort |= m_Signals.Datassette_SENSE << 4;
		m_Signals.Datassette_MOTOR = m_Signals.CPU_IOPort & 0x20;

		m_Signals.AddressBus = 0x0001;
		m_Signals.DataBus = m_Signals.CPU_IOPort;
		m_Memory->Write();

//		m_Memory->WriteZeropageAddress(0x0001, m_Signals.CPU_IOPort);
	}

	auto CPU::Execute() -> bool
	{
		std::uint64_t startCycle{};
		std::uint64_t cycleCount{};
		std::uint64_t elapsedCycles{};

		std::uint64_t hostStartCycle{};
		std::uint64_t hostExecutionStartCycle{};

//		auto cpuClockDelay = m_Clock.CPUClockDelay();

//		while (m_Running)
		{
			hostStartCycle = __rdtsc();
//			startCycle = m_Clock.CPUClockCycles();

			if (m_Signals.JumpTo)
			{
				m_RunMode = RunMode::Continuous;

				if (m_Registers.PC == (m_Signals.JumpToAddress + 1))
				{
					m_RunMode = RunMode::Step;
					m_Signals.JumpTo = false;
				}
			}

			if (m_RunMode == RunMode::Step)
			{
				if (!m_SingleShot)
					return false;
//					continue;

				m_SingleShot.store(false);

//				std::println("Single shot");
			}

			// This should happen before VIC badline cycles
			if (!(m_Signals.Control & Signal_BusAvailable) && !m_Signals.Executing)
				return true;

			// This should happen during VIC badline control cycles
			if (!(m_Signals.Control & Signal_AddressEnableControl))
				return true;

			m_Signals.ControlUI = m_Signals.Control;

//			if (m_Registers.PC >= 0xFDDD && m_Registers.PC < 0xFDE2)
//			if (m_OpsRun > 10500)
//			if (m_Signals.Break || m_Registers.PC == 0xFF5E)
//			{
//				m_RunMode = RunMode::Step;
//				m_Signals.Break = false;
//			}

//			if (m_Signals.Control & Signal_AddressEnableControl && m_Signals.Control & Signal_ClockPhase1 && m_Signals.BusAvailable)
//			{
//				m_Signals.BusAvailable = true;

				hostExecutionStartCycle = __rdtsc();

				// Execute
				if (!m_Signals.Executing)
				{
					FetchOperand(m_Registers.PC == ResetVector);
					m_Signals.Executing = true;
					m_Signals.ExecutionCycle = 0;
					m_OpsRun++;

//					if (m_Registers.ActiveOperand == 0x55)
//					if (m_Registers.ActiveOperand == 0x91 && m_Signals.AddressBus == 0x0000)
//						m_RunMode = RunMode::Step;
				}
				else
				{
					if (!m_OpCodes[m_Registers.ActiveOperand](m_Registers, m_Signals, *m_Memory))
						m_RunMode = RunMode::Step;
				}
				//			auto cycles = m_OpCodes[m_Operand](m_Registers, m_Signals, *m_Memory);

				//			if (cycles == 0)

				m_DecoderHostExecutionTime = __rdtsc() - hostExecutionStartCycle;

				//			cycleCount = m_Clock.CPUClockCycles() - startCycle;

				if (m_RunMode == RunMode::Step)
				{
					m_OpCodeExecutionTime = cycleCount;
					//				m_OpCodeCycles = cycles;
				}

				// Delay, wait until cycleCount equals operation cycle time
//				while ((m_DecoderHostCycleTime = __rdtsc() - hostStartCycle) < cpuClockDelay);
				//			do
				//			{
				//				m_DecoderCycleTime = m_Clock.CPUClockCycles() - startCycle;
				//			m_DecoderHostCycleTime = __rdtsc() - hostStartCycle;
				//			} while (m_DecoderHostCycleTime < m_Clock.CPUClockDelay());
				//			} while (m_DecoderHostCycleTime < cycles * m_Clock.CPUClockDelay());

//				m_Signals.BusAvailable = false;
//				m_Signals.CPU_IOPort = m_Memory->ReadAddress(0x0001);
//			}
				m_Signals.AddressBusUI = m_Signals.AddressBus;
				m_Signals.DataBusUI = m_Signals.DataBus;
		}

		return true;
	}

	auto CPU::Start() -> void
	{
		m_Running.store(true);
		m_Thread = std::jthread(&CPU::ExecuteThread, this);
	}

	auto CPU::Stop() -> void
	{
		m_Running.store(false);
		m_Thread.join();
	}

	auto CPU::SingleShot() -> void
	{
		m_SingleShot.store(true);
	}

	auto CPU::SetRunMode(RunMode mode) -> void
	{
		m_RunMode.store(mode);
	}

	auto CPU::FetchOperand(bool resetVector) -> void
	{
		if (!m_Signals.DisableInterrupts && m_Signals.InterruptRequest && !(m_Registers.Flags & Flag_Interrupt))
		{
			m_Signals.DataBus = 0xFF;
			m_Registers.ActiveOperand = 0xFF;
			m_Signals.Executing = true;
			m_Signals.ExecutionCycle = 0;
//			m_Signals.InterruptRequest = false;
			m_Signals.Control |= Signal_BusAvailable;

//			std::println("Interrupt : {:02x}  ({:02x})", m_Memory->GetChunks()[0xD][2]->Data[0xC0D], m_Registers.CIA1_InterruptMask);

			return;
		}

		if (resetVector)
		{
			m_Signals.AddressBus = ResetVector;
			m_Signals.DataBus = 0x4C;
			m_Registers.ActiveOperand = 0x4C;	// JMP
			m_Signals.Executing = true;
			m_Signals.ExecutionCycle = 0;
			m_Signals.Control |= Signal_BusAvailable;

			return;
		}

		m_Registers.SecondLastPC = m_Registers.LastPC;
		m_Registers.LastPC = m_Registers.PC;

		m_Signals.AddressBus = m_Registers.PC++;
		m_Memory->Read();
		m_Registers.SecondLastOperand = m_Registers.LastOperand;
		m_Registers.LastOperand = m_Registers.ActiveOperand;
		m_Registers.ActiveOperand = m_Signals.DataBus;

	}
}
