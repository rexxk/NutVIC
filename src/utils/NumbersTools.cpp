#include "utils/NumbersTools.h"



namespace nvic
{


	auto ToBCD(std::uint8_t number) -> const std::uint8_t
	{
		std::uint8_t highNibble = ((number / 10) << 4) & 0xF0;
		std::uint8_t lowNibble = (number % 10) & 0x0F;

		return highNibble + lowNibble;
	}

}
