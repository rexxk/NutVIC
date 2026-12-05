#include <gtest/gtest.h>

#include "cpu/CPU.h"
#include "cpu/Flags.h"
#include "cpu/Signals.h"
#include "memory/Memory.h"

using namespace nvic;


TEST(LdaTests, LDA_Immediate)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xA9;
	chunk.Data[0x101] = 0x8C;
	chunk.Data[0x102] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x8C);
}

////

TEST(LdaTests, LDA_Zeropage)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xA5;
	chunk.Data[0x101] = 0x0A;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0x8C;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x8C);
}

////

TEST(LdaTests, LDA_ZeropageX)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xB5;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0x8C;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x02;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x8C);
}

TEST(LdaTests, LDA_ZeropageX_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xB5;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x07] = 0x8C;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0xFF;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x8C);
}

////

TEST(LdaTests, LDA_Absolute)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xAD;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x204] = 0x8C;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x8C);
}

////

TEST(LdaTests, LDA_AbsoluteX)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xBD;
	chunk.Data[0x101] = 0x01;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x204] = 0x8C;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x03;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x8C);
}

TEST(LdaTests, LDA_AbsoluteX_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xBD;
	chunk.Data[0x101] = 0xFF;
	chunk.Data[0x102] = 0x01;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x2FE] = 0x8C;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0xFF;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x8C);
}


////

TEST(LdaTests, LDA_AbsoluteY)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xB9;
	chunk.Data[0x101] = 0x01;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x204] = 0x8C;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.Y = 0x03;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x8C);
}

TEST(LdaTests, LDA_AbsoluteY_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xB9;
	chunk.Data[0x101] = 0xFF;
	chunk.Data[0x102] = 0x01;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x2FE] = 0x8C;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.Y = 0xFF;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x8C);
}

////

TEST(LdaTests, LDA_IndirectX)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xA1;
	chunk.Data[0x101] = 0x01;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x04] = 0x04;
	chunk.Data[0x05] = 0x02;

	chunk.Data[0x204] = 0x8C;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x03;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x8C);
}

TEST(LdaTests, LDA_IndirectX_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xA1;
	chunk.Data[0x101] = 0x01;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x00] = 0x04;
	chunk.Data[0x01] = 0x02;

	chunk.Data[0x204] = 0x8C;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0xFF;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x8C);
}

////

TEST(LdaTests, LDA_IndirectY)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xB1;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x04] = 0x01;
	chunk.Data[0x05] = 0x02;

	chunk.Data[0x204] = 0x8C;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.Y = 0x03;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x8C);
}

TEST(LdaTests, LDA_IndirectY_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0xB1;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x04] = 0xFF;
	chunk.Data[0x05] = 0x01;

	chunk.Data[0x2FE] = 0x8C;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.Y = 0xFF;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x8C);
}
