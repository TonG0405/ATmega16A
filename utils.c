#include "utils.h"

void u8_to_2digits(uint8_t v, char out[3])
{
	out[0] = (char)('0' + (v/10));
	out[1] = (char)('0' + (v%10));
	out[2] = '\0';
}
