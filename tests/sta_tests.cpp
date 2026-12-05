#include <gtest/gtest.h>

#include "cpu/CPU.h"
#include "cpu/Flags.h"
#include "cpu/Signals.h"
#include "memory/Memory.h"

using namespace nvic;


TEST(StaTests, STA_Zeropage)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x85;
	chunk.Data[0x101] = 0x0A;
	chunk.Data[0x102] = 0xF7;

	auto& registers = cpu.GetRegisters();
	
	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x2F;

	while (cpu.Execute());

	ASSERT_EQ(chunk.Data[0x0A] , 0x2F);
}

////

TEST(StaTests, STA_ZeropageX)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x95;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x2F;
	registers.X = 0x02;

	while (cpu.Execute());

	ASSERT_EQ(chunk.Data[0x0A], 0x2F);
}

TEST(StaTests, STA_ZeropageX_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x95;
	chunk.Data[0x101] = 0x08;
	chunk.Data[0x102] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x2F;
	registers.X = 0xFF;

	while (cpu.Execute());

	ASSERT_EQ(chunk.Data[0x07], 0x2F);
}

////

TEST(StaTests, STA_Absolute)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x8D;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x2F;

	while (cpu.Execute());

	ASSERT_EQ(chunk.Data[0x204], 0x2F);
}

////

TEST(StaTests, STA_AbsoluteX)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x9D;
	chunk.Data[0x101] = 0x01;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x2F;
	registers.X = 0x03;

	while (cpu.Execute());

	ASSERT_EQ(chunk.Data[0x204], 0x2F);
}

TEST(StaTests, STA_AbsoluteX_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x9D;
	chunk.Data[0x101] = 0xFF;
	chunk.Data[0x102] = 0x01;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x2FE] = 0x8C;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x2F;
	registers.X = 0xFF;

	while (cpu.Execute());

	ASSERT_EQ(chunk.Data[0x2FE], 0x2F);
}


////

TEST(StaTests, STA_AbsoluteY)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x99;
	chunk.Data[0x101] = 0x01;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x2F;
	registers.Y = 0x03;

	while (cpu.Execute());

	ASSERT_EQ(chunk.Data[0x204], 0x2F);
}

TEST(StaTests, STA_AbsoluteY_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x99;
	chunk.Data[0x101] = 0xFF;
	chunk.Data[0x102] = 0x01;
	chunk.Data[0x103] = 0xF7;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x2F;
	registers.Y = 0xFF;

	while (cpu.Execute());

	ASSERT_EQ(chunk.Data[0x2FE], 0x2F);
}

////

TEST(StaTests, STA_IndirectX)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x81;
	chunk.Data[0x101] = 0x01;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x04] = 0x04;
	chunk.Data[0x05] = 0x02;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x2F;
	registers.X = 0x03;

	while (cpu.Execute());

	ASSERT_EQ(chunk.Data[0x204], 0x2F);
}

TEST(StaTests, STA_IndirectX_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x81;
	chunk.Data[0x101] = 0x01;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x00] = 0x04;
	chunk.Data[0x01] = 0x02;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x2F;
	registers.X = 0xFF;

	while (cpu.Execute());

	ASSERT_EQ(chunk.Data[0x204], 0x2F);
}

////

TEST(StaTests, STA_IndirectY)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x91;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x04] = 0x01;
	chunk.Data[0x05] = 0x02;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x2F;
	registers.Y = 0x03;

	while (cpu.Execute());

	ASSERT_EQ(chunk.Data[0x204], 0x2F);
}

TEST(StaTests, STA_IndirectY_Overflow)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x91;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x04] = 0xFF;
	chunk.Data[0x05] = 0x01;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0x2F;
	registers.Y = 0xFF;

	while (cpu.Execute());

	ASSERT_EQ(chunk.Data[0x2FE], 0x2F);
}
