"""
Name:        register_rules.py
Description: the last uses of a CPU register in the C that no core setting takes out: convert_64_to_bcd's stack
             bytes as a local array (memory.STATE_REWRITES' form: old text, new text)
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

The V60 writes the 12 bytes backwards below its stack pointer and reads them back as three big-endian longs; the
stack pointer ends where it started.
"""


def _long(at):
    return (f"(uint32_t)digits[{at}] << 24 | (uint32_t)digits[{at + 1}] << 16 | (uint32_t)digits[{at + 2}] << 8 | "
            f"digits[{at + 3}]")


BCD_REWRITES = (
    ("uint32_t cursor = 0, dividend = 0,", "uint8_t digits[12];\n\tuint32_t at = 12u, dividend = 0,"),
    ("\tcursor = stack_pointer;\n", ""),
    ("cursor--;\n\t\tmem_write8(cursor, ((uint32_t)digit_pair << 4) | (digit_pair >> 4));",
     "at--;\n\t\tdigits[at] = (uint8_t)(((uint32_t)digit_pair << 4) | (digit_pair >> 4));"),
    ("cursor--;\n\t\tmem_write8(cursor, dividend);", "at--;\n\t\tdigits[at] = (uint8_t)dividend;"),
    ("""	*p_bcd_high = byte_swap32(mem_read32(cursor));
	cursor += 4u;
	*p_number_high = byte_swap32(mem_read32(cursor));
	cursor += 4u;
	*p_number_low = byte_swap32(mem_read32(cursor));
	stack_pointer = cursor + 4u;
""", f"""	*p_bcd_high = {_long(0)};
	*p_number_high = {_long(4)};
	*p_number_low = {_long(8)};
"""),
)
