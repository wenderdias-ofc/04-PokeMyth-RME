//////////////////////////////////////////////////////////////////////
// Native DAT thing categories (wire-compatible with OTClient/server)
// Data-driven CategoryDefinition registry — CategoryNode K-full (68 leaves).
//////////////////////////////////////////////////////////////////////

#ifndef RME_THING_CATEGORY_H_
#define RME_THING_CATEGORY_H_

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

// Wire order matches ObjectBuilder CategoryNode K-full / DAT_WIRE.md.
// UI groups are folders only; ids 0–67 are DAT leaves. Id 0 stays item.
enum class ThingCategory : uint8_t {
	Item = 0, // lua/OTB: item (Uncategorized)
	HeldX = 1,
	HeldY = 2,
	HeldZ = 3,
	CorpseBase = 4,
	CorpseShiny = 5,
	CorpseOriginal = 6,
	CorpseAlolan = 7,
	CorpseGalarian = 8,
	CorpseHisuian = 9,
	CorpsePaldean = 10,
	CorpseMega = 11,
	PokemonIconAlive = 12,
	PokemonIconAliveShiny = 13,
	PokemonIconAliveAlolan = 14,
	PokemonIconAliveGalarian = 15,
	PokemonIconAliveHisuian = 16,
	PokemonIconAlivePaldean = 17,
	PokemonIconAliveMega = 18,
	PokemonIconAliveRegional = 19,
	PokemonIconFainted = 20,
	PokemonIconFaintedShiny = 21,
	PokemonIconFaintedAlolan = 22,
	PokemonIconFaintedGalarian = 23,
	PokemonIconFaintedHisuian = 24,
	PokemonIconFaintedPaldean = 25,
	PokemonIconFaintedMega = 26,
	PokemonIconFaintedRegional = 27,
	NatureVegetation = 28,
	NatureWater = 29,
	NatureTerrain = 30,
	NatureRock = 31,
	NatureTree = 32,
	NatureFlower = 33,
	NatureCave = 34,
	Floor = 35,
	Wall = 36,
	Door = 37,
	Window = 38,
	Decoration = 39,
	Container = 40,
	Roof = 41,
	Stairs = 42,
	Fence = 43,
	Food = 44,
	Potion = 45,
	Berry = 46,
	Pokeball = 47,
	EvolveStone = 48,
	EvolveStoneShiny = 49,
	MegaStone = 50,
	Outfit = 51, // trainers
	OutfitAddon = 52,
	Npc = 53,
	Pokemon = 54, // sprites
	PokemonAddon = 55,
	PokemonAbility = 56,
	PokemonFly = 57,
	PokemonSurf = 58,
	PokemonRide = 59,
	PokemonCombat = 60,
	VisualEffect = 61,
	EffectPokeball = 62,
	EffectMove = 63,
	EffectStatus = 64,
	Missile = 65, // General
	MissileMove = 66,
	MissilePokeball = 67, // Poké Balls
	Invalid = 68,
	Last = 68,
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
	const char* key = ""; // lua / OTB string ("item", "heldX", ...)
	const char* uiPath = ""; // CategoryNode folders; not a DAT section
};

// Profile 333 — single canonical list for RME (order must match wire).
const std::vector<CategoryDefinition>& nativeCategories();
const CategoryDefinition* findCategory(uint8_t id);
const CategoryDefinition* findCategory(ThingCategory category);
const CategoryDefinition* findCategoryByName(std::string_view name);
// Count of DAT header U16 sections (every K-full leaf is a section).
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
// Known ids 0–67 resolve to themselves (no remap onto Item).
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

inline const char* thingCategoryUiPath(ThingCategory category) {
	const CategoryDefinition* def = findCategory(category);
	return def && def->uiPath ? def->uiPath : "";
}

// Native wire protocol (OTBM header 2, OTB 3.59, 68-section DAT/SPR).
// DAT magic: 0x504D ('PM') | section-count byte | 0x33 (client 3.33).
// Only DatSignature is readable. Any other DAT magic is rejected.
namespace rme_wire {
	static constexpr uint16_t ClientVersionId = 333;
	static constexpr uint32_t DatSignature = 0x504D4433u; // 68-section DAT (K-full)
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
static_assert(static_cast<uint8_t>(ThingCategory::HeldX) == 1, "K-full id 1 is heldX");
static_assert(static_cast<uint8_t>(ThingCategory::CorpseBase) == 4, "corpses start at 4");
static_assert(static_cast<uint8_t>(ThingCategory::PokemonIconAlive) == 12, "icon alive×8 starts at 12");
static_assert(static_cast<uint8_t>(ThingCategory::PokemonIconFainted) == 20, "icon fainted×8 starts at 20");
static_assert(static_cast<uint8_t>(ThingCategory::Outfit) == 51, "K-full trainers leaf is outfit");
static_assert(static_cast<uint8_t>(ThingCategory::Npc) == 53, "K-full npc leaf");
static_assert(static_cast<uint8_t>(ThingCategory::Pokemon) == 54, "K-full pokemon sprites leaf");
static_assert(static_cast<uint8_t>(ThingCategory::PokemonFly) == 57, "K-full fly leaf");
static_assert(static_cast<uint8_t>(ThingCategory::PokemonCombat) == 60, "K-full combat leaf");
static_assert(static_cast<uint8_t>(ThingCategory::Missile) == 65, "K-full missiles General");
static_assert(static_cast<uint8_t>(ThingCategory::MissilePokeball) == 67, "K-full leaves end at 67");
static_assert(static_cast<uint8_t>(ThingCategory::Last) == 68, "native registry is 68 categories");
static_assert(rme_wire::DatSignature == 0x504D4433u, "native DAT signature");
static_assert(rme_wire::DatSectionCount == 68, "native DAT has 68 header sections");
static_assert(rme_wire::ItemAttrDatCategory == 0x2E, "OTB ITEM_ATTR_DATCATEGORY");

#endif
