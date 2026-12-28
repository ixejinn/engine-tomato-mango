#ifndef MANGO_INPUTFIELD_H
#define MANGO_INPUTFIELD_H

#include <string>

namespace tomato
{
	struct InputFieldComponent
	{
		bool isFocused{ false };
		size_t maxLength{ 12 };
	};
}

#endif //MANGO_INPUTFIELD_H
