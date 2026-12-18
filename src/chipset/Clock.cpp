#include "chipset/Clock.h"
#include "cpu/Signals.h"
#include "devices/Datassette.h"
#include "devices/Joystick.h"
#include "devices/Keyboard.h"

#include <chrono>
#include <print>
#include <string>



namespace nvic
{
	std::uint8_t writeCounter{};
	constexpr std::uint64_t CrystalFrequencyNTSC = 14'318'180;
	constexpr std::uint64_t CrystalFrequencyPAL = 17'734'475;

	constexpr std::uint64_t DualVoltageFrequencyNTSC = 8'180'000;
	constexpr std::uint64_t DualVoltageFrequencyPAL = 7'880'000;

	std::chrono::steady_clock::time_point CPU_Clock_StartTime{};
	std::uint64_t TicksPerSecond{};

	std::uint64_t TODTicks{};


	Clock::Clock(FrequencyMode mode, Signals& signals, CPU& cpu, VIC_II& vic2, CIA& cia1, CIA& cia2, Keyboard& keyboard, Joystick& joystick, Datassette& datassette)
		: m_FrequencyMode(mode), m_Signals(signals), m_CPU(cpu), m_VIC2(vic2), m_CIA1(cia1), m_CIA2(cia2), m_Keyboard(keyboard), m_Joystick(joystick), m_Datassette(datassette)
	{
		std::uint64_t currentPerformanceCount{};

		auto performanceCounterStart = _Query_perf_counter();
		auto wait = _Query_perf_frequency();
		auto startCount = __rdtsc();

		do
		{
			currentPerformanceCount = _Query_perf_counter();
		} while ((currentPerformanceCount - performanceCounterStart) < wait);

		m_HostProcessorFrequency = __rdtsc() - startCount;	

		if (m_FrequencyMode == FrequencyMode::PAL)
		{
			m_ColorClockDelay = m_HostProcessorFrequency / CrystalFrequencyPAL;
			m_DotClockDelay = m_HostProcessorFrequency / DualVoltageFrequencyPAL;
			m_CPUClockDelay = m_DotClockDelay * 8;
		}
		else
		{
			m_ColorClockDelay = m_HostProcessorFrequency / CrystalFrequencyNTSC;
			m_DotClockDelay = m_HostProcessorFrequency / DualVoltageFrequencyNTSC;
			m_CPUClockDelay = m_DotClockDelay * 8;
		}

		std::println("Host processor frequency         : {} MHz", static_cast<double>(m_HostProcessorFrequency) / 1'000'000);
		std::println("Host cycles per oscillator cycle : {}", m_ColorClockDelay);
		std::println("Host cycles per clock cycle      : {}", m_DotClockDelay);
		std::println("Host cycles per CPU cycle        : {}", m_CPUClockDelay);
//		std::println("Host cycles per oscillator cycle (NTSC) : {}", m_ProcessorFrequency / CrystalFrequencyNTSC);
//		std::println("Host cycles per clock cycle (NTSC) : {}", m_ProcessorFrequency / DualVoltageFrequencyNTSC);

	}

	auto Clock::Start() -> void
	{
		m_ClockThread = std::jthread(&Clock::ClockThread, this);

		m_Running.store(true);
	}

	auto Clock::Stop() -> void
	{
		m_Running.store(false);

		m_ClockThread.join();
	}

	auto Clock::ClockThread() -> void
	{
		std::string mode{};
		if (m_FrequencyMode == FrequencyMode::PAL) mode = "PAL";
		else if (m_FrequencyMode == FrequencyMode::NTSC) mode = "NTSC";

		std::println("Starting {} clock thread", mode);

		std::uint64_t colorClockStart{};
		std::uint64_t colorClockElapsed{};

		std::uint64_t dotClockStart{};
		std::uint64_t dotClockElapsed{};

		std::uint64_t cpuClockStart{};
		std::uint64_t cpuClockElapsed{};

		std::uint64_t todStart{};
		std::uint64_t todElapsed{};

		cpuClockStart = dotClockStart = colorClockStart = todStart = __rdtsc();

		std::uint32_t cpuClockHalfPhaseDelay = m_CPUClockDelay / 2;
		std::uint64_t cpuHalfClockTicks{};

		long long performanceCounterStart{};
		long long currentPerformanceCount{};
		long long wait{};
		long long startCount = __rdtsc();

		performanceCounterStart = _Query_perf_counter();

		while (m_Running.load())
		{
			auto now = __rdtsc();

			// Adjust CPU frequency due to variable frequencies
			wait = _Query_perf_frequency();

			currentPerformanceCount = _Query_perf_counter();

			if ((currentPerformanceCount - performanceCounterStart) > wait)
			{
				m_HostProcessorFrequency = __rdtsc() - startCount;
				startCount = __rdtsc();
				performanceCounterStart = _Query_perf_counter();

				if (m_FrequencyMode == FrequencyMode::PAL)
				{
					m_ColorClockDelay = m_HostProcessorFrequency / CrystalFrequencyPAL;
					m_DotClockDelay = m_HostProcessorFrequency / DualVoltageFrequencyPAL;
					m_CPUClockDelay = m_DotClockDelay * 8;
					cpuClockHalfPhaseDelay = m_CPUClockDelay / 2;
				}
				else
				{
					m_ColorClockDelay = m_HostProcessorFrequency / CrystalFrequencyNTSC;
					m_DotClockDelay = m_HostProcessorFrequency / DualVoltageFrequencyNTSC;
					m_CPUClockDelay = m_DotClockDelay * 8;
					cpuClockHalfPhaseDelay = m_CPUClockDelay / 2;
				}

			}

			TODTicks = m_HostProcessorFrequency / 60;

			colorClockElapsed = now - colorClockStart;

			if (colorClockElapsed > m_ColorClockDelay)
			{
				m_ColorClockTicks++;
				colorClockStart = now;
			}

			dotClockElapsed = now - dotClockStart;

			if (dotClockElapsed > m_DotClockDelay)
			{
				m_DotClockTicks++;
				dotClockStart = now;
			}

			cpuClockElapsed = now - cpuClockStart;

			todElapsed = now - todStart;

			if (todElapsed > TODTicks)
			{
				if (m_CIA1.TODRunning()) m_CIA1.Tick();
				if (m_CIA2.TODRunning()) m_CIA2.Tick();
				todStart = now;
			}

//			if (cpuClockElapsed > m_CPUClockDelay)
			if (cpuClockElapsed > cpuClockHalfPhaseDelay)
			{
				cpuHalfClockTicks++;

				if ((cpuHalfClockTicks & 0x1) == 0)
				{
					m_Signals.Control |= Signal_ClockPhase1;

					// Execute CPU in phase2, or finalize if VIC takes control
					bool busAvailable = m_Signals.Control & Signal_BusAvailable;
					bool addressEnable = m_Signals.Control & Signal_AddressEnableControl;

					if ((busAvailable && addressEnable) || (!(busAvailable) && m_Signals.CPU_IsWriting))
//					if ((busAvailable && addressEnable) || (!(addressEnable) && m_Signals.CPU_IsWriting))
					{
						m_CPU.Update();
						m_CPU.Execute();

						if (writeCounter != 0)
						{
							m_Signals.DebugCounter = writeCounter;
						}

						writeCounter = 0;

					}
					else
					{
						m_VIC2.Update();
						m_VIC2.Execute(VICPhase::Phase2);

						writeCounter++;
					}

					if (!m_Signals.Datassette_SENSE && m_Signals.Datassette_PLAY && !m_Signals.Datassette_MOTOR)
					{
						m_Datassette.Read(m_CPUClockTicks);
					}

					m_Keyboard.Update();
					m_Joystick.Update();

					m_CIA1.Update();
					m_CIA2.Update();

					m_CPUClockTicks++;
					TicksPerSecond++;
				}
				else
				{
					m_Signals.Control &= ~Signal_ClockPhase1;

					m_VIC2.Update();
					m_VIC2.Execute(VICPhase::Phase1);
				}

				while (cpuClockElapsed < cpuClockHalfPhaseDelay)
				{
					cpuClockElapsed = __rdtsc() - cpuClockStart;
				}

				cpuClockStart = now;
			}

			m_Signals.InterruptRequest = m_CIA1.PendingInterrupt() || m_VIC2.PendingInterrupt();
			m_Signals.NMIRequest = m_CIA2.PendingNMI();

			auto endTime = std::chrono::steady_clock::now();
		

			if (std::chrono::duration_cast<std::chrono::milliseconds>(endTime - CPU_Clock_StartTime).count() / 1000.0 > 1.0)
			{
				CPU_Clock_StartTime = endTime;
				m_TicksPerSecond = TicksPerSecond;

				TicksPerSecond = 0;

				m_Utilization = (static_cast<double>(m_TicksPerSecond) / (static_cast<double>(DualVoltageFrequencyNTSC) / 8.0)) * 100.0;
			}
		}

		std::println("Stopping clock thread");

		std::println("Total ticks:");
		std::println(" - Color: {}", m_ColorClockTicks.load());
		std::println(" - Dot:   {}", m_DotClockTicks.load());
		std::println(" - CPU:   {}", m_CPUClockTicks.load());
	}


}
