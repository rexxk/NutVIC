#include <gtest/gtest.h>

#include "cpu/CPU.h"
#include "cpu/Flags.h"
#include "cpu/Signals.h"
#include "memory/Memory.h"

using namespace nvic;


TEST(LsrTests, LSR_Immediate)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x4A;
	chunk.Data[0x101] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0xAA;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x55);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
}

TEST(LsrTests, LSR_Immediate_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x4A;
	chunk.Data[0x101] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x2A);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
}

////

TEST(LsrTests, LSR_Zeropage)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x46;
	chunk.Data[0x101] = 0x0B;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0B] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0B];

	ASSERT_EQ(registers.A, 0x55);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
}

TEST(LsrTests, LSR_Zeropage_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x46;
	chunk.Data[0x101] = 0x0B;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0B] = 0x55;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0B];

	ASSERT_EQ(registers.A, 0x2A);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
}

////

TEST(LsrTests, LSR_ZeropageX)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x56;
	chunk.Data[0x101] = 0x09;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0B] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x02;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0B];

	ASSERT_EQ(registers.A, 0x55);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
}

TEST(LsrTests, LSR_ZeropageX_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x56;
	chunk.Data[0x101] = 0x09;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0B] = 0x55;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x02;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0B];

	ASSERT_EQ(registers.A, 0x2A);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
}

////

TEST(LsrTests, LSR_Absolute)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x4E;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0204] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x02;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0204];

	ASSERT_EQ(registers.A, 0x55);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
}

TEST(LsrTests, LSR_Absolute_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x4E;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0204] = 0x55;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x02;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0204];

	ASSERT_EQ(registers.A, 0x2A);
	ASSERT_EQ(registers.Flags & Flag_Carry, 1);
}

////

TEST(LsrTests, LSR_AbsoluteX)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x5E;
	chunk.Data[0x101] = 0x01;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0204] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x03;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0204];

	ASSERT_EQ(registers.A, 0x55);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
}

TEST(LsrTests, LSR_AbsoluteX_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x5E;
	chunk.Data[0x101] = 0xFF;
	chunk.Data[0x102] = 0x01;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0204] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x05;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0204];

	ASSERT_EQ(registers.A, 0x55);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
}

TEST(LsrTests, LSR_AbsoluteX_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x5E;
	chunk.Data[0x101] = 0x01;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0204] = 0x55;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x03;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0204];

	ASSERT_EQ(registers.A, 0x2A);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
}

TEST(LsrTests, LSR_AbsoluteX_Overflow_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x5E;
	chunk.Data[0x101] = 0xFF;
	chunk.Data[0x102] = 0x01;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0204] = 0x55;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x05;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0204];

	ASSERT_EQ(registers.A, 0x2A);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
}
