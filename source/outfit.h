//////////////////////////////////////////////////////////////////////
// This file is part of Remere's Map Editor
//////////////////////////////////////////////////////////////////////

#ifndef RME_OUTFIT_H_
#define RME_OUTFIT_H_

#include "thing_category.h"

struct Outfit {
	Outfit() :
		lookType(0), lookItem(0), lookMount(0), lookAddon(0), lookHead(0), lookBody(0), lookLegs(0), lookFeet(0),
		lookCategory(ThingCategory::Outfit) { }
	~Outfit() { }
	std::string name;
	int lookType;
	int lookItem;
	int lookMount;
	int lookAddon;
	int lookHead;
	int lookBody;
	int lookLegs;
	int lookFeet;
	ThingCategory lookCategory;

	uint32_t getColorHash() const {
		return static_cast<uint32_t>(lookHead) << 24 | static_cast<uint32_t>(lookBody) << 16 | static_cast<uint32_t>(lookLegs) << 8 | static_cast<uint32_t>(lookFeet);
	}
};

#endif
