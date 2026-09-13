//////////////////////////////////////////////////////////////////////
// Native DAT thing categories (wire-compatible with OTClient/server)
// Data-driven CategoryDefinition registry — CategoryNode hierarchy v1.1.
//////////////////////////////////////////////////////////////////////

#ifndef RME_THING_CATEGORY_H_
#define RME_THING_CATEGORY_H_

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

// Wire order matches ObjectBuilder / OTClient ThingCategory / server LookCategory.
// Values 0–9 stay fixed; 10–35 are the locked v1.1 table.
enum class ThingCategory : uint8_t {
	Item = 0, // lua/OTB: item
	Outfit = 1, // lua/OTB: outfit
	Npc = 2, // lua/OTB: npc
	Pokemon = 3, // lua/OTB: pokemon
	PokemonAddon = 4, // lua/OTB: pokemonAddon
	PokemonAbility = 5, // lua/OTB: pokemonAbility
	VisualEffect = 6, // lua/OTB: visualEffect
	Missile = 7, // lua/OTB: missile
	CorpseBase = 8, // lua/OTB: corpseBase
	CorpseShiny = 9, // lua/OTB: corpseShiny
	CorpsePokeMyth = 10, // lua/OTB: corpsePokeMyth
	Pokeball = 11, // lua/OTB: pokeball
	PokemonIconAlive = 12, // lua/OTB: pokemonIconAlive
	PokemonIconFainted = 13, // lua/OTB: pokemonIconFainted
	EvolveStone = 14, // lua/OTB: evolveStone
	MegaStone = 15, // lua/OTB: megaStone
	CorpseAlolan = 16, // lua/OTB: corpseAlolan
	CorpseGalarian = 17, // lua/OTB: corpseGalarian
	CorpseHisuian = 18, // lua/OTB: corpseHisuian
	CorpsePaldean = 19, // lua/OTB: corpsePaldean
	EvolveStoneShiny = 20, // lua/OTB: evolveStoneShiny
	NatureVegetation = 21, // lua/OTB: natureVegetation
	NatureWater = 22, // lua/OTB: natureWater
	NatureTerrain = 23, // lua/OTB: natureTerrain
	Floor = 24, // lua/OTB: floor
	Wall = 25, // lua/OTB: wall
	Door = 26, // lua/OTB: door
	Window = 27, // lua/OTB: window
	Decoration = 28, // lua/OTB: decoration
	Container = 29, // lua/OTB: container
	Food = 30, // lua/OTB: food
	Potion = 31, // lua/OTB: potion
	Held = 32, // lua/OTB: held
	EffectPokeball = 33, // lua/OTB: effectPokeball
	MissileMove = 34, // lua/OTB: missileMove
	MissilePokeball = 35, // lua/OTB: missilePokeball
	Invalid = 36,
	Last = 36,
};

enum class CategoryRenderMode : uint8_t {
	None = 0,
	Item,
	OutfitColorized,
	CreatureLook,
	Effect,
	Missile,
};

enum class CategoryPaletteType : uint8_t {
	None = 0,
	MapItem,
	CreatureNpc,
	CreaturePokemon,
	BrowseOnly,
};

struct CategoryDefinition {
	uint8_t id = 0; // wire index = DAT header order
	const char* name = "Invalid";
	uint16_t firstClientId = 1;
	bool hasDirection = false;
	bool usesSpriteIdPacking = true;
	bool isItemFamily = false; // Item section or item-family DAT leaf (map-placeable)
	CategoryRenderMode renderMode = CategoryRenderMode::None;
	CategoryPaletteType paletteType = CategoryPaletteType::None;
	const char* key = ""; // lua / OTB string ("item", "corpseBase", ...)
};

// Profile 333 — single canonical list for RME (order must match wire).
const std::vector<CategoryDefinition>& nativeCategories();
const CategoryDefinition* findCategory(uint8_t id);
const CategoryDefinition* findCategory(ThingCategory category);
const CategoryDefinition* findCategoryByName(std::string_view name);
// Count of DAT header U16 sections (every v1.1 leaf is a section).
int nativeDatSectionCount();

inline bool isItemFamilyCategory(ThingCategory category) {
	const CategoryDefinition* def = findCategory(category);
	return def && def->isItemFamily;
}

inline bool isItemFamilyLeaf(ThingCategory category) {
	return isItemFamilyCategory(category) && category != ThingCategory::Item;
}

// Missing / unknown datCategory is ITEM (0). Maps and OTB entries without
// ITEM_ATTR_DATCATEGORY stay on the unpacked item clientId space.
// Known ids 0–35 resolve to themselves (no remap onto Item).
inline ThingCategory resolveThingCategory(uint8_t id) {
	const CategoryDefinition* def = findCategory(id);
	return def ? static_cast<ThingCategory>(def->id) : ThingCategory::Item;
}

// sprite_space key: Item stays unpacked (clientId); other sections pack (category * base + localId).
inline int thingSpriteSpaceKey(const CategoryDefinition* def, uint16_t localId) {
	if (!def || !def->usesSpriteIdPacking) {
		return static_cast<int>(localId);
	}
	return static_cast<int>(def->id) * 1000000 + static_cast<int>(localId);
}

inline int thingSpriteSpaceKey(ThingCategory category, uint16_t localId) {
	return thingSpriteSpaceKey(findCategory(category), localId);
}

inline bool isDirectionalSpriteCategory(ThingCategory category) {
	const CategoryDefinition* def = findCategory(category);
	return def && def->hasDirection;
}

inline bool usesTrainerOutfitColorization(ThingCategory category) {
	const CategoryDefinition* def = findCategory(category);
	return def && def->renderMode == CategoryRenderMode::OutfitColorized;
}

inline uint16_t firstThingId(ThingCategory category) {
	const CategoryDefinition* def = findCategory(category);
	return def ? def->firstClientId : 1u;
}

inline const char* thingCategoryName(ThingCategory category) {
	const CategoryDefinition* def = findCategory(category);
	return def ? def->name : "Invalid";
}

// Native wire protocol (OTBM header 2, OTB 3.59, 36-section DAT/SPR).
// DAT magic: 0x504D ('PM') | section-count byte | 0x33 (client 3.33).
// Only DatSignature is readable. Other historical PokeMyth magics are rejected.
namespace rme_wire {
	static constexpr uint16_t ClientVersionId = 333;
	static constexpr uint32_t DatSignature = 0x504D2433u; // 36-section DAT (hierarchy v1.1)
	static constexpr uint32_t RejectedDatSignatures[] = {
		0x504D2533u,
		0x504D1333u,
		0x504D0333u,
	};
	static constexpr uint32_t SprSignature = 0x504D5350u;
	static constexpr uint32_t OtbMajor = 3;
	static constexpr uint32_t OtbMinor = 59;
	static constexpr uint32_t OtbmHeaderVersion = 2;
	static constexpr int DatSectionCount = static_cast<int>(ThingCategory::Last);
	static constexpr uint8_t ItemAttrDatCategory = 0x2E;
	// Disk filename stem for DAT/SPR when OTFI is absent (not a product label).
	static constexpr const char* DefaultAssetStem = "PokeMyth";
	static constexpr uint32_t MaxSpritesPerThing = 4096;
}

static_assert(static_cast<uint8_t>(ThingCategory::Item) == 0, "ITEM must be category 0 so missing datCategory stays map-safe");
static_assert(static_cast<uint8_t>(ThingCategory::CorpseBase) == 8, "item-family leaves start at 8");
static_assert(static_cast<uint8_t>(ThingCategory::CorpsePokeMyth) == 10, "v1.1 id 10 is corpsePokeMyth");
static_assert(static_cast<uint8_t>(ThingCategory::MegaStone) == 15, "v1.1 id 15 is megaStone");
static_assert(static_cast<uint8_t>(ThingCategory::CorpseAlolan) == 16, "hierarchy v1.1 empty leaves start at 16");
static_assert(static_cast<uint8_t>(ThingCategory::MissilePokeball) == 35, "hierarchy v1.1 leaves end at 35");
static_assert(static_cast<uint8_t>(ThingCategory::Last) == 36, "native registry is 36 categories");

inline bool isRejectedDatSignature(uint32_t signature) {
	for (uint32_t rejected : rme_wire::RejectedDatSignatures) {
		if (signature == rejected) {
			return true;
		}
	}
	return false;
}

static_assert(rme_wire::DatSignature == 0x504D2433u, "native DAT signature");
static_assert(rme_wire::DatSectionCount == 36, "native DAT has 36 header sections");
static_assert(rme_wire::ItemAttrDatCategory == 0x2E, "OTB ITEM_ATTR_DATCATEGORY");
static_assert(!isRejectedDatSignature(rme_wire::DatSignature), "native signature must not be rejected");

#endif
