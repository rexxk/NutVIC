#include <gtest/gtest.h>

#include "cpu/CPU.h"
#include "cpu/Flags.h"
#include "cpu/Signals.h"
#include "memory/Memory.h"

using namespace nvic;


TEST(AdcTests, ADC_Immediate_No_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x69;
	chunk.Data[0x101] = 0x24;
	chunk.Data[0x102] = 0xF7;

	cpu.SetMemory(&memory);
	cpu.GetRegisters().PC = 0x0100;
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x24);
}

TEST(AdcTests, ADC_Immediate_No_Carry_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x69;
	chunk.Data[0x101] = 0x24;
	chunk.Data[0x102] = 0xF7;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0xF0;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x14);
}

TEST(AdcTests, ADC_Immediate_With_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x69;
	chunk.Data[0x101] = 0x24;
	chunk.Data[0x102] = 0xF7;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x25);
}

TEST(AdcTests, ADC_Immediate_With_Carry_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x69;
	chunk.Data[0x101] = 0x24;
	chunk.Data[0x102] = 0xF7;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0xF0;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x15);
}

////

TEST(AdcTests, ADC_Zeropage_No_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x65;
	chunk.Data[0x101] = 0x0A;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0x24;

	cpu.SetMemory(&memory);
	cpu.GetRegisters().PC = 0x0100;
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x24);
}

TEST(AdcTests, ADC_Zeropage_No_Carry_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x65;
	chunk.Data[0x101] = 0x0A;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0x24;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0xF0;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x14);
}

TEST(AdcTests, ADC_Zeropage_With_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x65;
	chunk.Data[0x101] = 0x0A;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0x24;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x25);
}

TEST(AdcTests, ADC_Zeropage_With_Carry_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x65;
	chunk.Data[0x101] = 0x0A;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0x24;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0xF0;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x15);
}

////

TEST(AdcTests, ADC_ZeropageX_No_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x75;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0x24;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 2;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x24);
}

TEST(AdcTests, ADC_ZeropageX_No_Carry_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x75;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0x24;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0xF0;
	registers.X = 2;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x14);
}

TEST(AdcTests, ADC_ZeropageX_With_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x75;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0x24;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x02;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x25);
}

TEST(AdcTests, ADC_ZeropageX_With_Carry_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x75;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0x24;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0xF0;
	registers.X = 0x02;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x15);
}

////

TEST(AdcTests, ADC_Absolute_No_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x6D;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x200] = 0x24;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x24);
}

TEST(AdcTests, ADC_Absolute_No_Carry_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x6D;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x200] = 0x24;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0xF0;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x14);
}

TEST(AdcTests, ADC_Absolute_With_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x6D;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x200] = 0x24;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x25);
}

TEST(AdcTests, ADC_Absolute_With_Carry_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x6D;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x200] = 0x24;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0xF0;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x15);
}

////

TEST(AdcTests, ADC_AbsoluteX_No_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x7D;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x202] = 0x24;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x02;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x24);
}

TEST(AdcTests, ADC_AbsoluteX_No_Carry_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x7D;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x202] = 0x24;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0xF0;
	registers.X = 0x02;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x14);
}

TEST(AdcTests, ADC_AbsoluteX_With_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x7D;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x202] = 0x24;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x02;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x25);
}

TEST(AdcTests, ADC_AbsoluteX_With_Carry_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x7D;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x202] = 0x24;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0xF0;
	registers.X = 0x02;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x15);
}

////

TEST(AdcTests, ADC_AbsoluteY_No_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x79;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x202] = 0x24;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.Y = 0x02;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x24);
}

TEST(AdcTests, ADC_AbsoluteY_No_Carry_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x79;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x202] = 0x24;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0xF0;
	registers.Y = 0x02;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x14);
}

TEST(AdcTests, ADC_AbsoluteY_With_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x79;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x202] = 0x24;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.Y = 0x02;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x25);
}

TEST(AdcTests, ADC_AbsoluteY_With_Carry_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0x79;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x202] = 0x24;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0xF0;
	registers.Y = 0x02;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x15);
}

////

//	TEST(AdcTests, ADC_IndirectX_No_Carry)
//	{
//		nvic::Signals signals{};
//		nvic::CPU cpu{ signals };
//		nvic::PLA pla{ signals };
//	
//		nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
//		nvic::MemoryChunk chunk{};
//		memory.SetChunk(0, 0, chunk);
//	
//		auto& registers = cpu.GetRegisters();
//	
//		chunk.Data[0x100] = 0x61;
//		chunk.Data[0x101] = 0x08;
//		chunk.Data[0x103] = 0xFE;
//	
//		chunk.Data[0x0A] = 0x04;
//		chunk.Data[0x0B] = 0x02;
//	
//		chunk.Data[0x204] = 0x24;
//	
//		cpu.SetMemory(&memory);
//		cpu.SetRunMode(nvic::CPU::RunMode::Continuous);
//	
//		registers.PC = 0x0100;
//		registers.X = 0x02;
//	
//		while (cpu.Execute());
//	
//		ASSERT_EQ(cpu.GetRegisters().A, 0x24);
//	}
//	
//	TEST(AdcTests, ADC_IndirectX_No_Carry_Overflow)
//	{
//		nvic::Signals signals{};
//		nvic::CPU cpu{ signals };
//		nvic::PLA pla{ signals };
//	
//		nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
//		nvic::MemoryChunk chunk{};
//		memory.SetChunk(0, 0, chunk);
//	
//		auto& registers = cpu.GetRegisters();
//	
//		chunk.Data[0x100] = 0x61;
//		chunk.Data[0x101] = 0x08;
//		chunk.Data[0x103] = 0xFE;
//	
//		chunk.Data[0x0A] = 0x04;
//		chunk.Data[0x0B] = 0x02;
//	
//		chunk.Data[0x204] = 0x24;
//	
//	
//		cpu.SetMemory(&memory);
//		cpu.SetRunMode(nvic::CPU::RunMode::Continuous);
//	
//		registers.PC = 0x0100;
//		registers.A = 0xF0;
//		registers.X = 0x02;
//	
//		while (cpu.Execute());
//	
//		ASSERT_EQ(cpu.GetRegisters().A, 0x14);
//	}
//	
//	TEST(AdcTests, ADC_IndirectX_With_Carry)
//	{
//		nvic::Signals signals{};
//		nvic::CPU cpu{ signals };
//		nvic::PLA pla{ signals };
//	
//		nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
//		nvic::MemoryChunk chunk{};
//		memory.SetChunk(0, 0, chunk);
//	
//		auto& registers = cpu.GetRegisters();
//	
//		chunk.Data[0x100] = 0x61;
//		chunk.Data[0x101] = 0x08;
//		chunk.Data[0x103] = 0xFE;
//	
//		chunk.Data[0x0A] = 0x04;
//		chunk.Data[0x0B] = 0x02;
//	
//		chunk.Data[0x204] = 0x24;
//	
//		cpu.SetMemory(&memory);
//		cpu.SetRunMode(nvic::CPU::RunMode::Continuous);
//	
//		registers.PC = 0x0100;
//		registers.X = 0x02;
//		registers.Flags |= Flag_Carry;
//	
//		while (cpu.Execute());
//	
//		ASSERT_EQ(cpu.GetRegisters().A, 0x25);
//	}
//	
//	TEST(AdcTests, ADC_IndirectX_With_Carry_Overflow)
//	{
//		nvic::Signals signals{};
//		nvic::CPU cpu{ signals };
//		nvic::PLA pla{ signals };
//	
//		nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
//		nvic::MemoryChunk chunk{};
//		memory.SetChunk(0, 0, chunk);
//	
//		auto& registers = cpu.GetRegisters();
//	
//		chunk.Data[0x100] = 0x61;
//		chunk.Data[0x101] = 0x08;
//		chunk.Data[0x103] = 0xFE;
//	
//		chunk.Data[0x0A] = 0x04;
//		chunk.Data[0x0B] = 0x02;
//	
//		chunk.Data[0x204] = 0x24;
//	
//		cpu.SetMemory(&memory);
//		cpu.SetRunMode(nvic::CPU::RunMode::Continuous);
//	
//		registers.PC = 0x0100;
//		registers.A = 0xF0;
//		registers.X = 0x02;
//		registers.Flags |= Flag_Carry;
//	
//		while (cpu.Execute());
//	
//		ASSERT_EQ(cpu.GetRegisters().A, 0x15);
//	}
//	
//	////
//	
//	TEST(AdcTests, ADC_IndirectY_No_Carry)
//	{
//		nvic::Signals signals{};
//		nvic::CPU cpu{ signals };
//		nvic::PLA pla{ signals };
//	
//		nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
//		nvic::MemoryChunk chunk{};
//		memory.SetChunk(0, 0, chunk);
//	
//		auto& registers = cpu.GetRegisters();
//	
//		chunk.Data[0x100] = 0x71;
//		chunk.Data[0x101] = 0x0A;
//		chunk.Data[0x103] = 0xFE;
//	
//		chunk.Data[0x0A] = 0x02;
//		chunk.Data[0x0B] = 0x02;
//	
//		chunk.Data[0x204] = 0x24;
//	
//		cpu.SetMemory(&memory);
//		cpu.SetRunMode(nvic::CPU::RunMode::Continuous);
//	
//		registers.PC = 0x0100;
//		registers.Y = 0x02;
//	
//		while (cpu.Execute());
//	
//		ASSERT_EQ(cpu.GetRegisters().A, 0x24);
//	}
//	
//	TEST(AdcTests, ADC_IndirectY_No_Carry_Overflow)
//	{
//		nvic::Signals signals{};
//		nvic::CPU cpu{ signals };
//		nvic::PLA pla{ signals };
//	
//		nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
//		nvic::MemoryChunk chunk{};
//		memory.SetChunk(0, 0, chunk);
//	
//		auto& registers = cpu.GetRegisters();
//	
//		chunk.Data[0x100] = 0x71;
//		chunk.Data[0x101] = 0x0A;
//		chunk.Data[0x103] = 0xFE;
//	
//		chunk.Data[0x0A] = 0x02;
//		chunk.Data[0x0B] = 0x02;
//	
//		chunk.Data[0x204] = 0x24;
//	
//		cpu.SetMemory(&memory);
//		cpu.SetRunMode(nvic::CPU::RunMode::Continuous);
//	
//		registers.PC = 0x0100;
//		registers.A = 0xF0;
//		registers.Y = 0x02;
//	
//		while (cpu.Execute());
//	
//		ASSERT_EQ(cpu.GetRegisters().A, 0x14);
//	}
//	
//	TEST(AdcTests, ADC_IndirectY_With_Carry)
//	{
//		nvic::Signals signals{};
//		nvic::CPU cpu{ signals };
//		nvic::PLA pla{ signals };
//	
//		nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
//		nvic::MemoryChunk chunk{};
//		memory.SetChunk(0, 0, chunk);
//	
//		auto& registers = cpu.GetRegisters();
//	
//		chunk.Data[0x100] = 0x71;
//		chunk.Data[0x101] = 0x0A;
//		chunk.Data[0x103] = 0xFE;
//	
//		chunk.Data[0x0A] = 0x02;
//		chunk.Data[0x0B] = 0x02;
//	
//		chunk.Data[0x204] = 0x24;
//	
//		cpu.SetMemory(&memory);
//		cpu.SetRunMode(nvic::CPU::RunMode::Continuous);
//	
//		registers.PC = 0x0100;
//		registers.Y = 0x02;
//		registers.Flags |= Flag_Carry;
//	
//		while (cpu.Execute());
//	
//		ASSERT_EQ(cpu.GetRegisters().A, 0x25);
//	}
//	
//	TEST(AdcTests, ADC_IndirectY_With_Carry_Overflow)
//	{
//		nvic::Signals signals{};
//		nvic::CPU cpu{ signals };
//		nvic::PLA pla{ signals };
//	
//		nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
//		nvic::MemoryChunk chunk{};
//		memory.SetChunk(0, 0, chunk);
//	
//		auto& registers = cpu.GetRegisters();
//	
//		chunk.Data[0x100] = 0x71;
//		chunk.Data[0x101] = 0x0A;
//		chunk.Data[0x103] = 0xFE;
//	
//		chunk.Data[0x0A] = 0x02;
//		chunk.Data[0x0B] = 0x02;
//	
//		chunk.Data[0x204] = 0x24;
//	
//		cpu.SetMemory(&memory);
//		cpu.SetRunMode(nvic::CPU::RunMode::Continuous);
//	
//		registers.PC = 0x0100;
//		registers.A = 0xF0;
//		registers.Y = 0x02;
//		registers.Flags |= Flag_Carry;
//	
//		while (cpu.Execute());
//	
//		ASSERT_EQ(cpu.GetRegisters().A, 0x15);
//	}
