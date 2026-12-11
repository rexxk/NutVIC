#include "ui/VICPanel.h"


#include <imgui.h>


namespace nvic
{

	VICPanel::VICPanel(VIC_II& vic)
		: m_VIC(vic)
	{

	}

	auto VICPanel::Draw() -> void
	{
		ImGui::Begin("VIC-II");

		ImGui::Text("Memory bank: %02x", m_VIC.GetRAMSelect());
		ImGui::Text("Base address: %02x", m_VIC.GetBaseAddress());

		ImGui::Text("Screen mode: %d", m_VIC.m_ScreenMode);

		ImGui::SliderInt("Row adjust", &m_VIC.m_RowAdjust, 50, 70);
		ImGui::SliderInt("Raster adjust", &m_VIC.m_RasterAdjust, -7, 7);
		ImGui::SliderInt("Raster off", &m_VIC.m_RasterInterruptOffset, -10, 10);
		ImGui::Text("Raster interrupt: %04x", m_VIC.m_RasterInterruptLine);

		ImGui::Text("Bad line cycles: %d", m_VIC.m_Signals.DebugCounter);
		ImGui::Text("YScroll: %d", m_VIC.m_YScroll);
		ImGui::SliderInt("Scroll adjust", &m_VIC.m_ScrollAdjust, -7, 7);

		ImGui::End();
	}

}
