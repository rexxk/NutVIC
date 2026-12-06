#include <gtest/gtest.h>

#include "cpu/CPU.h"
#include "cpu/Flags.h"
#include "cpu/Signals.h"
#include "memory/Memory.h"

using namespace nvic;


TEST(RolTests, ROL_Accumulator)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x2A;
	chunk.Data[0x101] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xAA);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
}

TEST(RolTests, ROL_Accumulator_CarryIn)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x2A;
	chunk.Data[0x101] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xAB);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
}

TEST(RolTests, ROL_Accumulator_CarryOut)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x2A;
	chunk.Data[0x101] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0xAA;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x54);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
}

TEST(RolTests, ROL_Accumulator_CarryInOut)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x2A;
	chunk.Data[0x101] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0xAA;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0x55);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
}

////

TEST(RolTests, ROL_Zeropage)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x26;
	chunk.Data[0x101] = 0x0B;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0B] = 0x55;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0B];

	ASSERT_EQ(cpu.GetRegisters().A, 0xAA);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
}

TEST(RolTests, ROL_Zeropage_CarryIn)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x26;
	chunk.Data[0x101] = 0x0B;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0B] = 0x55;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0B];

	ASSERT_EQ(cpu.GetRegisters().A, 0xAB);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
}

TEST(RolTests, ROL_Zeropage_CarryOut)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x26;
	chunk.Data[0x101] = 0x0B;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0B] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0B];

	ASSERT_EQ(cpu.GetRegisters().A, 0x54);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
}

TEST(RolTests, ROL_Zeropage_CarryInOut)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x26;
	chunk.Data[0x101] = 0x0B;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0B] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0B];

	ASSERT_EQ(cpu.GetRegisters().A, 0x55);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
}

////

TEST(RolTests, ROL_ZeropageX)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x36;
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

	ASSERT_EQ(cpu.GetRegisters().A, 0xAA);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
}

TEST(RolTests, ROL_ZeropageX_CarryIn)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x36;
	chunk.Data[0x101] = 0x09;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0B] = 0x55;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x02;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0B];

	ASSERT_EQ(cpu.GetRegisters().A, 0xAB);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
}

TEST(RolTests, ROL_ZeropageX_CarryOut)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x36;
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

	ASSERT_EQ(cpu.GetRegisters().A, 0x54);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
}

TEST(RolTests, ROL_ZeropageX_CarryInOut)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x36;
	chunk.Data[0x101] = 0x09;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0B] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x02;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0B];

	ASSERT_EQ(cpu.GetRegisters().A, 0x55);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
}

////

TEST(RolTests, ROL_Absolute)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x2E;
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

	ASSERT_EQ(cpu.GetRegisters().A, 0xAA);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
}

TEST(RolTests, ROL_Absolute_CarryIn)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x2E;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0204] = 0x55;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x02;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0204];

	ASSERT_EQ(cpu.GetRegisters().A, 0xAB);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
}

TEST(RolTests, ROL_Absolute_CarryOut)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x2E;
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

	ASSERT_EQ(cpu.GetRegisters().A, 0x54);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
}

TEST(RolTests, ROL_Absolute_CarryInOut)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x2E;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0204] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x02;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0204];

	ASSERT_EQ(cpu.GetRegisters().A, 0x55);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
}

////

TEST(RolTests, ROL_AbsoluteX)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x3E;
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

	ASSERT_EQ(cpu.GetRegisters().A, 0xAA);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
}

TEST(RolTests, ROL_AbsoluteX_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x3E;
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

	ASSERT_EQ(cpu.GetRegisters().A, 0xAA);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
}

TEST(RolTests, ROL_AbsoluteX_CarryIn)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x3E;
	chunk.Data[0x101] = 0x01;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0204] = 0x55;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x03;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0204];

	ASSERT_EQ(cpu.GetRegisters().A, 0xAB);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
}

TEST(RolTests, ROL_AbsoluteX_Overflow_CarryIn)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x3E;
	chunk.Data[0x101] = 0xFF;
	chunk.Data[0x102] = 0x01;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0204] = 0x55;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x05;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0204];

	ASSERT_EQ(cpu.GetRegisters().A, 0xAB);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
}

TEST(RolTests, ROL_AbsoluteX_CarryOut)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x3E;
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

	ASSERT_EQ(cpu.GetRegisters().A, 0x54);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
}

TEST(RolTests, ROL_AbsoluteX_Overflow_CarryOut)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x3E;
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

	ASSERT_EQ(cpu.GetRegisters().A, 0x54);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
}

TEST(RolTests, ROL_AbsoluteX_CarryInOut)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x3E;
	chunk.Data[0x101] = 0x01;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0204] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x03;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0204];
	registers.Flags |= Flag_Carry;

	ASSERT_EQ(cpu.GetRegisters().A, 0x55);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
}

TEST(RolTests, ROL_AbsoluteX_Overflow_CarryInOut)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x3E;
	chunk.Data[0x101] = 0xFF;
	chunk.Data[0x102] = 0x01;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0204] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.X = 0x05;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	registers.A = chunk.Data[0x0204];

	ASSERT_EQ(cpu.GetRegisters().A, 0x55);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
}
