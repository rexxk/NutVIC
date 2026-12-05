#include <gtest/gtest.h>

#include "cpu/CPU.h"
#include "cpu/Flags.h"
#include "cpu/Signals.h"
#include "memory/Memory.h"

using namespace nvic;


TEST(CpxTests, CPX_Immediate_Equal)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xE0;
	chunk.Data[0x101] = 0x3F;
	chunk.Data[0x102] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x3F;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, Flag_Zero);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}

TEST(CpxTests, CPX_Immediate_Above)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xE0;
	chunk.Data[0x101] = 0xBF;
	chunk.Data[0x102] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x3F;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
}

TEST(CpxTests, CPX_Immediate_Below)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xE0;
	chunk.Data[0x101] = 0x1F;
	chunk.Data[0x102] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x3F;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}

////

TEST(CpxTests, CPX_Zeropage_Equal)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xE4;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x08] = 0x3F;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x3F;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, Flag_Zero);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}

TEST(CpxTests, CPX_Zeropage_Above)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xE4;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x08] = 0xBF;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x3F;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
}

TEST(CpxTests, CPX_Zeropage_Below)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xE4;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x08] = 0x1F;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x3F;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}

////

TEST(CpxTests, CPX_Absolute_Equal)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xEC;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0204] = 0x3F;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x3F;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, Flag_Zero);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}

TEST(CpxTests, CPX_Absolute_Above)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xEC;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0204] = 0xBF;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x3F;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
}

TEST(CpxTests, CPX_Absolute_Below)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xEC;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0204] = 0x1F;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x3F;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
}
