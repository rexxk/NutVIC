#include "utils/NumbersTools.h"



namespace nvic
{


	auto ToBCD(std::uint8_t number) -> const std::uint8_t
	{
		std::uint8_t carry{};

		if ((number & 0x0F) > 9)
		{
			number += 6;
		}
		if (((number & 0xF0) >> 4) > 9)
		{
			number += 0x60;
		}

		return number;
	}

}
