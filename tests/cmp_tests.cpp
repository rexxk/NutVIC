#include <gtest/gtest.h>

#include "cpu/CPU.h"
#include "cpu/Flags.h"
#include "cpu/Signals.h"
#include "memory/Memory.h"

using namespace nvic;


TEST(CmpTests, CMP_Immediate_Equal)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xC9;
	chunk.Data[0x101] = 0x3F;
	chunk.Data[0x102] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, Flag_Zero);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}

TEST(CmpTests, CMP_Immediate_Above)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xC9;
	chunk.Data[0x101] = 0xBF;
	chunk.Data[0x102] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
}

TEST(CmpTests, CMP_Immediate_Below)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xC9;
	chunk.Data[0x101] = 0x1F;
	chunk.Data[0x102] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}

////

TEST(CmpTests, CMP_Zeropage_Equal)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xC5;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x08] = 0x3F;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, Flag_Zero);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}

TEST(CmpTests, CMP_Zeropage_Above)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xC5;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x08] = 0xBF;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
}

TEST(CmpTests, CMP_Zeropage_Below)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xC5;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x08] = 0x1F;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}

////

TEST(CmpTests, CMP_ZeropageX_Equal)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xD5;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0x3F;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;
	registers.X = 0x02;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, Flag_Zero);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}

TEST(CmpTests, CMP_ZeropageX_Above)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xD5;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0xBF;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;
	registers.X = 0x02;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
}

TEST(CmpTests, CMP_ZeropageX_Below)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xD5;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x06] = 0x1F;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;
	registers.X = 0xFD;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}

////

TEST(CmpTests, CMP_Absolute_Equal)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xCD;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0204] = 0x3F;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, Flag_Zero);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}

TEST(CmpTests, CMP_Absolute_Above)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xCD;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0204] = 0xBF;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
}

TEST(CmpTests, CMP_Absolute_Below)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xCD;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0204] = 0x1F;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}

////

TEST(CmpTests, CMP_AbsoluteX_Equal)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xDD;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0206] = 0x3F;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;
	registers.X = 0x02;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, Flag_Zero);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}

TEST(CmpTests, CMP_AbsoluteX_Above)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xDD;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0303] = 0xBF;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;
	registers.X = 0xFF;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
}

TEST(CmpTests, CMP_AbsoluteX_Below)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xDD;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0214] = 0x1F;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;
	registers.X = 0x10;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}

////

TEST(CmpTests, CMP_AbsoluteY_Equal)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xD9;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0206] = 0x3F;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;
	registers.Y = 0x02;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, Flag_Zero);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}

TEST(CmpTests, CMP_AbsoluteY_Above)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xD9;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0303] = 0xBF;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;
	registers.Y = 0xFF;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
}

TEST(CmpTests, CMP_AbsoluteY_Below)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xD9;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0214] = 0x1F;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;
	registers.Y = 0x10;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}

////

//	TEST(CmpTests, CMP_IndirectX_Equal)
//	{
//		nvic::Signals signals{};
//		nvic::CPU cpu{ signals };
//		nvic::PLA pla{ signals };
//	
//		signals.Control |= Signal_AddressEnableControl;
//		
//		nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
//		nvic::MemoryChunk chunk{};
//		memory.SetChunk(0, 0, chunk);
//	
//		chunk.Data[0x100] = 0xC1;
//		chunk.Data[0x101] = 0x06;
//		chunk.Data[0x102] = 0xF7;
//	
//		chunk.Data[0x08] = 0x06;
//		chunk.Data[0x09] = 0x02;
//	
//		chunk.Data[0x0206] = 0x3F;
//	
//		auto& registers = cpu.GetRegisters();
//	
//		cpu.SetMemory(&memory);
//		cpu.SetRunMode(nvic::CPU::RunMode::Continuous);
//	
//		registers.PC = 0x0100;
//		registers.A = 0x3F;
//		registers.X = 0x02;
//	
//		while (cpu.Execute());
//	
//		ASSERT_EQ(registers.Flags & Flag_Zero, Flag_Zero);
//		ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
//		ASSERT_EQ(registers.Flags & Flag_Negative, 0);
//	}
//	
//	TEST(CmpTests, CMP_IndirectX_Above)
//	{
//		nvic::Signals signals{};
//		nvic::CPU cpu{ signals };
//		nvic::PLA pla{ signals };
//	
//		signals.Control |= Signal_AddressEnableControl;
//		
//		nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
//		nvic::MemoryChunk chunk{};
//		memory.SetChunk(0, 0, chunk);
//	
//		chunk.Data[0x100] = 0xC1;
//		chunk.Data[0x101] = 0x06;
//		chunk.Data[0x102] = 0xF7;
//	
//		chunk.Data[0x05] = 0x03;
//		chunk.Data[0x06] = 0x03;
//	
//		chunk.Data[0x0303] = 0xBF;
//	
//		auto& registers = cpu.GetRegisters();
//	
//		cpu.SetMemory(&memory);
//		cpu.SetRunMode(nvic::CPU::RunMode::Continuous);
//	
//		registers.PC = 0x0100;
//		registers.A = 0x3F;
//		registers.X = 0xFF;
//	
//		while (cpu.Execute());
//	
//		ASSERT_EQ(registers.Flags & Flag_Zero, 0);
//		ASSERT_EQ(registers.Flags & Flag_Carry, 0);
//		ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
//	}
//	
//	TEST(CmpTests, CMP_IndirectX_Below)
//	{
//		nvic::Signals signals{};
//		nvic::CPU cpu{ signals };
//		nvic::PLA pla{ signals };
//	
//		signals.Control |= Signal_AddressEnableControl;
//		
//		nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
//		nvic::MemoryChunk chunk{};
//		memory.SetChunk(0, 0, chunk);
//	
//		chunk.Data[0x100] = 0xC1;
//		chunk.Data[0x101] = 0x04;
//		chunk.Data[0x102] = 0xF7;
//	
//		chunk.Data[0x14] = 0x14;
//		chunk.Data[0x15] = 0x02;
//	
//		chunk.Data[0x0214] = 0x1F;
//	
//		auto& registers = cpu.GetRegisters();
//	
//		cpu.SetMemory(&memory);
//		cpu.SetRunMode(nvic::CPU::RunMode::Continuous);
//	
//		registers.PC = 0x0100;
//		registers.A = 0x3F;
//		registers.X = 0x10;
//	
//		while (cpu.Execute());
//	
//		ASSERT_EQ(registers.Flags & Flag_Zero, 0);
//		ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
//		ASSERT_EQ(registers.Flags & Flag_Negative, 0);
//	}

////

TEST(CmpTests, CMP_IndirectY_Equal)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xD1;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x08] = 0x06;
	chunk.Data[0x09] = 0x02;

	chunk.Data[0x0208] = 0x3F;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;
	registers.Y = 0x02;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, Flag_Zero);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}

TEST(CmpTests, CMP_IndirectY_Above)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xD1;
	chunk.Data[0x101] = 0x05;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x05] = 0x03;
	chunk.Data[0x06] = 0x03;

	chunk.Data[0x0402] = 0xBF;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;
	registers.Y = 0xFF;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
}

TEST(CmpTests, CMP_IndirectY_Below)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xD1;
	chunk.Data[0x101] = 0x14;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x14] = 0x14;
	chunk.Data[0x15] = 0x02;

	chunk.Data[0x0224] = 0x1F;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x3F;
	registers.Y = 0x10;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}
