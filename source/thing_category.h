//////////////////////////////////////////////////////////////////////
// Native DAT thing categories (wire-compatible with OTClient/server)
// Data-driven CategoryDefinition registry — CategoryNode K-full (74 leaves).
//////////////////////////////////////////////////////////////////////

#ifndef RME_THING_CATEGORY_H_
#define RME_THING_CATEGORY_H_

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

// Wire order matches ObjectBuilder CategoryNode K-full / DAT_WIRE.md.
// UI groups are folders only; ids 0-73 are DAT leaves. Id 0 stays item.
enum class ThingCategory : uint8_t {
	Item = 0,
	Pokeball = 1,
	EvolveStone = 2,
	EvolveStoneShiny = 3,
	MegaStone = 4,
	Potion = 5,
	HeldX = 6,
	HeldY = 7,
	HeldZ = 8,
	Container = 9,
	CorpseBase = 10,
	CorpseShiny = 11,
	CorpseOriginal = 12,
	CorpseAlolan = 13,
	CorpseGalarian = 14,
	CorpseHisuian = 15,
	CorpsePaldean = 16,
	PokemonIconAlive = 17,
	PokemonIconAliveShiny = 18,
	PokemonIconAliveMega = 19,
	PokemonIconAliveAlolan = 20,
	PokemonIconAliveGalarian = 21,
	PokemonIconAliveHisuian = 22,
	PokemonIconAlivePaldean = 23,
	PokemonIconAliveOriginal = 24,
	PokemonIconFainted = 25,
	PokemonIconFaintedShiny = 26,
	PokemonIconFaintedMega = 27,
	PokemonIconFaintedAlolan = 28,
	PokemonIconFaintedGalarian = 29,
	PokemonIconFaintedHisuian = 30,
	PokemonIconFaintedPaldean = 31,
	PokemonIconFaintedOriginal = 32,
	NatureVegetation = 33,
	NatureWater = 34,
	NatureTerrain = 35,
	Floor = 36,
	Wall = 37,
	Door = 38,
	Window = 39,
	Decoration = 40,
	Food = 41,
	Outfit = 42,
	Npc = 43,
	Pokemon = 44,
	PokemonShiny = 45,
	PokemonMega = 46,
	PokemonAlolan = 47,
	PokemonGalarian = 48,
	PokemonHisuian = 49,
	PokemonPaldean = 50,
	PokemonOriginal = 51,
	PokemonAddon = 52,
	PokemonAddonShiny = 53,
	PokemonAddonMega = 54,
	PokemonAddonAlolan = 55,
	PokemonAddonGalarian = 56,
	PokemonAddonHisuian = 57,
	PokemonAddonPaldean = 58,
	PokemonAddonOriginal = 59,
	PokemonFly = 60,
	PokemonSurf = 61,
	PokemonRide = 62,
	PokemonCombat = 63,
	VisualEffect = 64,
	EffectPokeball = 65,
	Missile = 66,
	MissilePokeball = 67,
	PokemonLoots = 68,
	Economy = 69,
	Berries = 70,
	PokemonItems = 71,
	FloorBorders = 72,
	Structures = 73,
	Invalid = 74,
	Last = 74,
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
	uint8_t id = 0;
	const char* name = "Invalid";
	uint16_t firstClientId = 1;
	bool hasDirection = false;
	bool usesSpriteIdPacking = true;
	bool isItemFamily = false;
	CategoryRenderMode renderMode = CategoryRenderMode::None;
	CategoryPaletteType paletteType = CategoryPaletteType::None;
	const char* key = "";
	const char* uiPath = "";
};

const std::vector<CategoryDefinition>& nativeCategories();
const CategoryDefinition* findCategory(uint8_t id);
const CategoryDefinition* findCategory(ThingCategory category);
const CategoryDefinition* findCategoryByName(std::string_view name);
int nativeDatSectionCount();

inline bool isItemFamilyCategory(ThingCategory category) {
	const CategoryDefinition* def = findCategory(category);
	return def && def->isItemFamily;
}

inline bool isItemFamilyLeaf(ThingCategory category) {
	return isItemFamilyCategory(category) && category != ThingCategory::Item;
}

inline ThingCategory resolveThingCategory(uint8_t id) {
	const CategoryDefinition* def = findCategory(id);
	return def ? static_cast<ThingCategory>(def->id) : ThingCategory::Item;
}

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

inline const char* thingCategoryUiPath(ThingCategory category) {
	const CategoryDefinition* def = findCategory(category);
	return def && def->uiPath ? def->uiPath : "";
}

namespace rme_wire {
	static constexpr uint16_t ClientVersionId = 333;
	static constexpr uint32_t DatSignature = 0x504D4A33u;
	static constexpr uint32_t SprSignature = 0x504D5350u;
	static constexpr uint32_t OtbMajor = 3;
	static constexpr uint32_t OtbMinor = 59;
	static constexpr uint32_t OtbmHeaderVersion = 2;
	static constexpr int DatSectionCount = static_cast<int>(ThingCategory::Last);
	static constexpr uint8_t ItemAttrDatCategory = 0x2E;
	static constexpr const char* DefaultAssetStem = "PokeMyth";
	static constexpr uint32_t MaxSpritesPerThing = 4096;
}

static_assert(static_cast<uint8_t>(ThingCategory::Item) == 0, "ITEM must be category 0");
static_assert(static_cast<uint8_t>(ThingCategory::Pokeball) == 1, "id 1 is pokeball");
static_assert(static_cast<uint8_t>(ThingCategory::HeldX) == 6, "ids 6-8 are heldX/Y/Z");
static_assert(static_cast<uint8_t>(ThingCategory::HeldZ) == 8, "ids 6-8 are heldX/Y/Z");
static_assert(static_cast<uint8_t>(ThingCategory::Food) == 41, "id 41 is food");
static_assert(static_cast<uint8_t>(ThingCategory::Outfit) == 42, "id 42 is outfit");
static_assert(static_cast<uint8_t>(ThingCategory::Npc) == 43, "id 43 is npc");
static_assert(static_cast<uint8_t>(ThingCategory::Pokemon) == 44, "ids 44-51 pokemon sprites");
static_assert(static_cast<uint8_t>(ThingCategory::PokemonFly) == 60, "ids 60-62 fly/surf/ride");
static_assert(static_cast<uint8_t>(ThingCategory::PokemonCombat) == 63, "id 63 pokemonCombat");
static_assert(static_cast<uint8_t>(ThingCategory::MissilePokeball) == 67, "missilePokeball stays 67");
static_assert(static_cast<uint8_t>(ThingCategory::PokemonLoots) == 68, "new leaves start at 68");
static_assert(static_cast<uint8_t>(ThingCategory::Structures) == 73, "last leaf is 73");
static_assert(static_cast<uint8_t>(ThingCategory::Last) == 74, "native registry is 74 categories");
static_assert(rme_wire::DatSignature == 0x504D4A33u, "native DAT signature");
static_assert(rme_wire::DatSectionCount == 74, "native DAT has 74 header sections");
static_assert(rme_wire::ItemAttrDatCategory == 0x2E, "OTB ITEM_ATTR_DATCATEGORY");

#endif
