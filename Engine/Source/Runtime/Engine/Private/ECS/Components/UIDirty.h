#ifndef MANGO_UIDIRTY_H
#define MANGO_UIDIRTY_H

#include <cstdint>
#include "Utils/BitmaskOperators.h"

namespace tomato
{
	enum class UI::Dirty : uint8_t
	{
		None = 0,
		Layout = 1 << 0,
		Matrix = 1 << 1,
		All = Layout | Matrix,
	};

    template<> struct is_bitmask<UI::Dirty> : std::true_type {};
}

#endif //MANGO_UIDIRTY_H