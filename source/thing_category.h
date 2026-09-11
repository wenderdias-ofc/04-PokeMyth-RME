//////////////////////////////////////////////////////////////////////
// Native DAT thing categories (wire-compatible with OTClient/server)
// Data-driven CategoryDefinition registry — behavior-preserving over wire.
//////////////////////////////////////////////////////////////////////

#ifndef RME_THING_CATEGORY_H_
#define RME_THING_CATEGORY_H_

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

// Wire order matches ObjectBuilder / OTClient ThingCategory / server LookCategory.
// Values stay fixed for protocol compatibility; prefer CategoryDefinition for logic.
enum class ThingCategory : uint8_t {
	Item = 0,              // lua/OTB: item
	Outfit = 1,            // lua/OTB: outfit
	Npc = 2,               // lua/OTB: npc
	Pokemon = 3,           // lua/OTB: pokemon
	PokemonAddon = 4,      // lua/OTB: pokemonAddon
	PokemonAbility = 5,    // lua/OTB: pokemonAbility
	VisualEffect = 6,      // lua/OTB: visualEffect
	Missile = 7,           // lua/OTB: missile
	CorpseBase = 8,        // lua/OTB: corpseBase
	CorpseShiny = 9,       // lua/OTB: corpseShiny
	CorpseRegional = 10,   // lua/OTB: corpseRegional
	CorpsePokeMyth = 11,   // lua/OTB: corpsePokeMyth
	Pokeball = 12,         // lua/OTB: pokeball
	PokemonIconAlive = 13, // lua/OTB: pokemonIconAlive
	PokemonIconFainted = 14, // lua/OTB: pokemonIconFainted
	EvolveStone = 15,      // lua/OTB: evolveStone
	MegaStone = 16,        // lua/OTB: megaStone
	Invalid = 17,
	Last = 17,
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
	bool isDatSection = true;
	bool hasSprites = true;
	bool hasAnimation = true;
	bool hasDirection = false;
	bool usesOtbClientId = false;
	bool usesSpriteIdPacking = true;
	bool isPokemonFamily = false; // Pokemon / PokemonAddon / PokemonAbility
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
// Count of DAT header U16 sections (all isDatSection entries).
int nativeDatSectionCount();

inline bool isPokemonFamilyCategory(ThingCategory category) {
	const CategoryDefinition* def = findCategory(category);
	return def && def->isPokemonFamily;
}

inline bool isItemFamilyCategory(ThingCategory category) {
	const CategoryDefinition* def = findCategory(category);
	return def && def->isItemFamily;
}

inline bool isItemFamilyLeaf(ThingCategory category) {
	return isItemFamilyCategory(category) && category != ThingCategory::Item;
}

inline ThingCategory thingCategoryFromName(std::string_view name) {
	const CategoryDefinition* def = findCategoryByName(name);
	return def ? static_cast<ThingCategory>(def->id) : ThingCategory::Item;
}

// Missing / unknown datCategory is ITEM (0). Maps and OTB entries without
// ITEM_ATTR_DATCATEGORY stay on the unpacked item clientId space.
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

// Single native wire protocol constants (OTBM header 2, OTB 3.59, 17-section DAT/SPR).
namespace rme_wire {
	static constexpr uint16_t ClientVersionId = 333;
	static constexpr uint32_t DatSignature = 0x504D1333u; // 17-section DAT
	static constexpr uint32_t DatSignatureLegacy = 0x504D0333u; // rejected; never loaded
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
static_assert(static_cast<uint8_t>(ThingCategory::MegaStone) == 16, "item-family leaves end at 16");
static_assert(static_cast<uint8_t>(ThingCategory::Last) == 17, "native registry is 17 categories");
static_assert(rme_wire::DatSignature == 0x504D1333u, "native DAT signature");
static_assert(rme_wire::DatSectionCount == 17, "native DAT has 17 header sections");
static_assert(rme_wire::ItemAttrDatCategory == 0x2E, "OTB ITEM_ATTR_DATCATEGORY");

#endif
