#include <gtest/gtest.h>

#include "cpu/CPU.h"
#include "cpu/Flags.h"
#include "cpu/Signals.h"
#include "memory/Memory.h"

using namespace nvic;


TEST(BitTests, BIT_Zeropage)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x24;
	chunk.Data[0x101] = 0x0A;
	chunk.Data[0x102] = 0xF7;

	chunk.Data[0x0A] = 0xD5;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0xFF;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0x80);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0x40);
}

////

TEST(BitTests, BIT_Absolute)
{
	nvic::Signals signals{};
	nvic::CPU cpu{ signals };
	nvic::PLA pla{ signals };

	signals.Control |= Signal_AddressEnableControl;

	nvic::Memory memory{ pla, signals, cpu.GetRegisters() };
	nvic::MemoryChunk chunk{};
	memory.SetChunk(0, 0, chunk);

	chunk.Data[0x100] = 0x2C;
	chunk.Data[0x101] = 0x04;
	chunk.Data[0x102] = 0x02;
	chunk.Data[0x103] = 0xF7;

	chunk.Data[0x0204] = 0xD5;

	auto& registers = cpu.GetRegisters();

	cpu.SetMemory(&memory);
	cpu.SetRunMode(nvic::CPU::RunMode::Continuous);

	registers.PC = 0x0100;
	registers.A = 0xFF;

	while (cpu.Execute());

	ASSERT_EQ(registers.Flags & Flag_Zero, 0);
	ASSERT_EQ(registers.Flags & Flag_Negative, 0x80);
	ASSERT_EQ(registers.Flags & Flag_Overflow, 0x40);
}
