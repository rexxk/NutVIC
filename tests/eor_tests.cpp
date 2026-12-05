#include <gtest/gtest.h>

#include "cpu/CPU.h"
#include "cpu/Flags.h"
#include "cpu/Signals.h"
#include "memory/Memory.h"

using namespace nvic;


TEST(EorTests, EOR_Immediate_FF)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x49;
	chunk.Data[0x101] = 0xFF;
	chunk.Data[0x102] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xAA);
}

TEST(EorTests, EOR_Immediate_AA)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x49;
	chunk.Data[0x101] = 0xAA;
	chunk.Data[0x102] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xFF);
}

////

TEST(EorTests, EOR_Zeropage_FF)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x45;
	chunk.Data[0x101] = 0x0A;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0xFF;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xAA);
}

TEST(EorTests, EOR_Zeropage_AA)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x45;
	chunk.Data[0x101] = 0x0A;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xFF);
}

////

TEST(EorTests, EOR_ZeropageX_FF)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x55;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0xFF;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.X = 0x02;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xAA);
}

TEST(EorTests, EOR_ZeropageX_AA)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x55;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.X = 0x02;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xFF);
}

////

TEST(EorTests, EOR_Absolute_FF)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x4D;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x204] = 0xFF;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xAA);
}

TEST(EorTests, EOR_Absolute_AA)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x4D;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x204] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.X = 0x02;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xFF);
}

////

TEST(EorTests, EOR_AbsoluteX_FF)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x5D;
	chunk.Data[0x101] = 0x01;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x204] = 0xFF;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.X = 0x03;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xAA);
}

TEST(EorTests, EOR_AbsoluteX_Overflow_FF)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x5D;
	chunk.Data[0x101] = 0xFF;
	chunk.Data[0x102] = 0x01;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x204] = 0xFF;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.X = 0x05;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xAA);
}

TEST(EorTests, EOR_AbsoluteX_AA)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x5D;
	chunk.Data[0x101] = 0x01;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x204] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.X = 0x03;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xFF);
}

TEST(EorTests, EOR_AbsoluteX_Overflow_AA)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x5D;
	chunk.Data[0x101] = 0xFF;
	chunk.Data[0x102] = 0x01;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x204] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.X = 0x05;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xFF);
}

////

TEST(EorTests, EOR_AbsoluteY_FF)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x59;
	chunk.Data[0x101] = 0x01;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x204] = 0xFF;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.Y = 0x03;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xAA);
}

TEST(EorTests, EOR_AbsoluteY_Overflow_FF)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x59;
	chunk.Data[0x101] = 0xFF;
	chunk.Data[0x102] = 0x01;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x204] = 0xFF;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.Y = 0x05;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xAA);
}

TEST(EorTests, EOR_AbsoluteY_AA)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x59;
	chunk.Data[0x101] = 0x01;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x204] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.Y = 0x03;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xFF);
}

TEST(EorTests, EOR_AbsoluteY_Overflow_AA)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x59;
	chunk.Data[0x101] = 0xFF;
	chunk.Data[0x102] = 0x01;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x204] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.Y = 0x05;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xFF);
}

////

TEST(EorTests, EOR_IndirectX_FF)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x41;
	chunk.Data[0x101] = 0x01;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x04] = 0x04;
	chunk.Data[0x05] = 0x02;

	chunk.Data[0x204] = 0xFF;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.X = 0x03;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xAA);
}

TEST(EorTests, EOR_IndirectX_AA)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x41;
	chunk.Data[0x101] = 0x01;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x04] = 0x04;
	chunk.Data[0x05] = 0x02;

	chunk.Data[0x204] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.X = 0x03;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xFF);
}

////

TEST(EorTests, EOR_IndirectY_FF)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x51;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x04] = 0x01;
	chunk.Data[0x05] = 0x02;

	chunk.Data[0x204] = 0xFF;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.Y = 0x03;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xAA);
}

TEST(EorTests, EOR_IndirectY_Overflow_FF)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x51;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x04] = 0xFF;
	chunk.Data[0x05] = 0x01;

	chunk.Data[0x204] = 0xFF;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.Y = 0x05;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xAA);
}

TEST(EorTests, EOR_IndirectY_AA)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x51;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x04] = 0x01;
	chunk.Data[0x05] = 0x02;

	chunk.Data[0x204] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.Y = 0x03;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xFF);
}

TEST(EorTests, EOR_IndirectY_Overflow_AA)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x51;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x04] = 0xFF;
	chunk.Data[0x05] = 0x01;

	chunk.Data[0x204] = 0xAA;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x55;
	registers.Y = 0x05;

	while (cpu.Execute());

	ASSERT_EQ(cpu.GetRegisters().A, 0xFF);
}
