#include <gtest/gtest.h>

#include "cpu/CPU.h"
#include "cpu/Flags.h"
#include "cpu/Signals.h"
#include "memory/Memory.h"

using namespace nvic;


TEST(SbcTests, SBC_Immediate_No_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xE9;
	chunk.Data[0x101] = 0x30;
	chunk.Data[0x102] = 0xF7;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.Flags = 0;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x24);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

TEST(SbcTests, SBC_Immediate_No_Carry_Negative)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xE9;
	chunk.Data[0x101] = 0x55;
	chunk.Data[0x102] = 0xF7;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x30;
	registers.Flags = 0;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0xDA);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

TEST(SbcTests, SBC_Immediate_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xE9;
	chunk.Data[0x101] = 0x30;
	chunk.Data[0x102] = 0xF7;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x25);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

TEST(SbcTests, SBC_Immediate_Carry_Negative)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xE9;
	chunk.Data[0x101] = 0x55;
	chunk.Data[0x102] = 0xF7;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x30;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0xDB);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

////

TEST(SbcTests, SBC_Zeropage_No_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xE5;
	chunk.Data[0x101] = 0x0A;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0x30;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.Flags |= 0;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x24);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

TEST(SbcTests, SBC_Zeropage_No_Carry_Negative)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xE5;
	chunk.Data[0x101] = 0x0A;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0x55;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x30;
	registers.Flags = 0;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0xDA);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

TEST(SbcTests, SBC_Zeropage_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xE5;
	chunk.Data[0x101] = 0x0A;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0x30;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x25);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

TEST(SbcTests, SBC_Zeropage_Carry_Negative)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xE5;
	chunk.Data[0x101] = 0x0A;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0x55;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x30;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0xDB);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

////

TEST(SbcTests, SBC_ZeropageX_No_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xF5;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0x30;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.X = 0x02;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x24);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

TEST(SbcTests, SBC_ZeropageX_No_Carry_Negative)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xF5;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0x55;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x30;
	registers.X = 2;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0xDA);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

TEST(SbcTests, SBC_ZeropageX_With_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xF5;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0x30;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.X = 0x02;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x25);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

TEST(SbcTests, SBC_ZeropageX_With_Carry_Negative)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xF5;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0x55;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x30;
	registers.X = 0x02;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0xDB);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

////

TEST(SbcTests, SBC_Absolute_No_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xED;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x200] = 0x30;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x24);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

TEST(SbcTests, SBC_Absolute_No_Carry_Negative)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xED;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x200] = 0x55;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x30;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0xDA);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

TEST(SbcTests, SBC_Absolute_With_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xED;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x200] = 0x30;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x25);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

TEST(SbcTests, SBC_Absolute_With_Carry_Negative)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xED;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x200] = 0x55;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x30;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0xDB);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

////

TEST(SbcTests, SBC_AbsoluteX_No_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xFD;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x202] = 0x30;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.X = 0x02;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x24);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

TEST(SbcTests, SBC_AbsoluteX_No_Carry_Negative)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xFD;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x202] = 0x55;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x30;
	registers.X = 0x02;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0xDA);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

TEST(SbcTests, SBC_AbsoluteX_With_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xFD;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x202] = 0x30;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.X = 0x02;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x25);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

TEST(SbcTests, SBC_AbsoluteX_With_Carry_Negative)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xFD;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x202] = 0x55;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x30;
	registers.X = 0x02;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0xDB);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

////

TEST(SbcTests, SBC_AbsoluteY_No_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xF9;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x202] = 0x30;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.Y = 0x02;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x24);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

TEST(SbcTests, SBC_AbsoluteY_No_Carry_Negative)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xF9;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x202] = 0x55;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x30;
	registers.Y = 0x02;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0xDA);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

TEST(SbcTests, SBC_AbsoluteY_With_Carry)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xF9;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x202] = 0x30;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.Y = 0x02;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0x25);
	ASSERT_EQ(registers.Flags & Flag_Carry, Flag_Carry);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

TEST(SbcTests, SBC_AbsoluteY_With_Carry_Negative)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	auto& registers = cpu.GetRegisters();

	chunk.Data[0x100] = 0xF9;
	chunk.Data[0x101] = 0x00;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x202] = 0x55;

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x30;
	registers.Y = 0x02;
	registers.Flags |= Flag_Carry;

	while (cpu.Execute());

	ASSERT_EQ(registers.A, 0xDB);
	ASSERT_EQ(registers.Flags & Flag_Carry, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, Flag_Negative);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0);
}

////

//	TEST(SbcTests, SBC_IndirectX_No_Carry)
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
//		ASSERT_EQ(registers.A, 0x24);
//	}
//	
//	TEST(SbcTests, SBC_IndirectX_No_Carry_Overflow)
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
//		ASSERT_EQ(registers.A, 0x14);
//	}
//	
//	TEST(SbcTests, SBC_IndirectX_With_Carry)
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
//		ASSERT_EQ(registers.A, 0x25);
//	}
//	
//	TEST(SbcTests, SBC_IndirectX_With_Carry_Overflow)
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
//		ASSERT_EQ(registers.A, 0x15);
//	}
//	
//	////
//	
//	TEST(SbcTests, SBC_IndirectY_No_Carry)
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
//		ASSERT_EQ(registers.A, 0x24);
//	}
//	
//	TEST(SbcTests, SBC_IndirectY_No_Carry_Overflow)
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
//		ASSERT_EQ(registers.A, 0x14);
//	}
//	
//	TEST(SbcTests, SBC_IndirectY_With_Carry)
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
//		ASSERT_EQ(registers.A, 0x25);
//	}
//	
//	TEST(SbcTests, SBC_IndirectY_With_Carry_Overflow)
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
//		ASSERT_EQ(registers.A, 0x15);
//	}
