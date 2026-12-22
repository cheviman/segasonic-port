/**
 *    Name:        synth_designs.c
 *    Description: the synthesizer's samples' designs, for the first run (extract_synth.c)
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Written by tools/make_pack.py --layout from tools/fm_designs.json: no byte of the ROM.
 */
#include "game/extract.h"

const synth_design synth_designs[] = {
	{ 0x03, 6, 407u, 1677u, 3749576u },
	{ 0x09, 6, 407u, 3355u, 3749576u },
	{ 0x0F, 6, 407u, 6711u, 3749576u },
	{ 0x11, 8, 168u, 6711u, 3749576u },
	{ 0x13, 7, 291u, 13982u, 3749576u },
	{ 0x14, 8, 106u, 3355u, 3749576u },
	{ 0x17, 6, 204u, 1677u, 7274u },
	{ 0x17, 6, 51u, 1677u, 3749576u },
	{ 0x2B, 6, 102u, 3355u, 3749576u },
	{ 0x2C, 6, 407u, 3355u, 3749576u },
	{ 0x2E, 6, 407u, 6711u, 7274u },
	{ 0x2E, 6, 102u, 6711u, 3749576u },
	{ 0x31, 6, 407u, 3355u, 3749576u },
	{ 0x36, 6, 407u, 6711u, 3749576u },
	{ 0x38, 6, 407u, 27965u, 3749576u },
	{ 0x39, 8, 168u, 13982u, 3749576u },
	{ 0x3D, 6, 407u, 3355u, 3749576u },
	{ 0x3E, 7, 407u, 13982u, 3749576u },
	{ 0x40, 6, 505u, 1677u, 3749576u },
	{ 0x42, 6, 159u, 3355u, 3749576u },
	{ 0x74, 9, 401u, 13982u, 3749576u },
	{ 0x81, 8, 212u, 13982u, 44357u },
	{ 0x81, 8, 95u, 13982u, 3749576u },
	{ 0x93, 6, 270u, 3355u, 3749576u },
	{ 0xAA, 6, 291u, 1677u, 3749576u },
	{ 0xBA, 9, 407u, 3355u, 7274u },
	{ 0xBA, 9, 102u, 3355u, 3749576u },
	{ 0xBB, 6, 407u, 6711u, 3749576u },
	{ 0xBD, 6, 407u, 3355u, 3749576u },
	{ 0xD4, 9, 953u, 6711u, 3749576u },
	{ 0xDB, 8, 212u, 13982u, 3749576u },
	{ 0xE6, 9, 270u, 3355u, 3749576u },
};

const uint32_t synth_design_count = 32u;
