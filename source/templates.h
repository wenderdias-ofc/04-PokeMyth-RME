//////////////////////////////////////////////////////////////////////
// Optional local conversion map support (unused; retained struct only for Map API linkage)
//////////////////////////////////////////////////////////////////////

#ifndef RME_MAP_TEMPLATES_H_
#define RME_MAP_TEMPLATES_H_

#include "common.h"

struct ConversionMap {
	// Many to Many
	typedef std::map<std::vector<uint16_t>, std::vector<uint16_t>> MTM;
	// Single to Many
	typedef std::map<uint16_t, std::vector<uint16_t>> STM;

	MTM mtm;
	STM stm;
};

#endif
