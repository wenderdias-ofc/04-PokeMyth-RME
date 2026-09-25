//////////////////////////////////////////////////////////////////////
// CategoryDefinition registry for native PokeMyth 3.33 (K-full, 74 leaves)
//////////////////////////////////////////////////////////////////////

#include "main.h"

#include "thing_category.h"

#include <cctype>

namespace {

std::string toLowerAscii(std::string_view view) {
	std::string out;
	out.reserve(view.size());
	for (char ch : view) {
		out.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(ch))));
	}
	return out;
}

constexpr auto ItemR = CategoryRenderMode::Item;
constexpr auto OutfitR = CategoryRenderMode::OutfitColorized;
constexpr auto CreatureR = CategoryRenderMode::CreatureLook;
constexpr auto EffectR = CategoryRenderMode::Effect;
constexpr auto MissileR = CategoryRenderMode::Missile;
constexpr auto MapP = CategoryPaletteType::MapItem;
constexpr auto NpcP = CategoryPaletteType::CreatureNpc;
constexpr auto PokeP = CategoryPaletteType::CreaturePokemon;
constexpr auto BrowseP = CategoryPaletteType::BrowseOnly;

const std::vector<CategoryDefinition>& buildNativeCategories() {
	static const std::vector<CategoryDefinition> kNative = {
		{0, "Uncategorized", 100, false, false, true, ItemR, MapP, "item", "Items/Uncategorized"},
		{1, "Poke Balls", 1, false, true, true, ItemR, MapP, "pokeball", "Items/Pokemon/Poke Balls"},
		{2, "Evo. Stones", 1, false, true, true, ItemR, MapP, "evolveStone", "Items/Pokemon/Evo Items/Evo Stones"},
		{3, "Shiny Stones", 1, false, true, true, ItemR, MapP, "evolveStoneShiny", "Items/Pokemon/Evo Items/Shiny Stones"},
		{4, "Mega Stones", 1, false, true, true, ItemR, MapP, "megaStone", "Items/Pokemon/Evo Items/Mega Stones"},
		{5, "Potions", 1, false, true, true, ItemR, MapP, "potion", "Items/Pokemon/Potions"},
		{6, "Held X", 1, false, true, true, ItemR, MapP, "heldX", "Items/Pokemon/Held Items/HeldX"},
		{7, "Held Y", 1, false, true, true, ItemR, MapP, "heldY", "Items/Pokemon/Held Items/HeldY"},
		{8, "Held Z", 1, false, true, true, ItemR, MapP, "heldZ", "Items/Pokemon/Held Items/HeldZ"},
		{9, "Containers", 1, false, true, true, ItemR, MapP, "container", "Items/Pokemon/Containers"},
		{10, "Base", 1, false, true, true, ItemR, MapP, "corpseBase", "Items/Pokemon/Corpses/Base"},
		{11, "Shiny", 1, false, true, true, ItemR, MapP, "corpseShiny", "Items/Pokemon/Corpses/Shiny"},
		{12, "Original", 1, false, true, true, ItemR, MapP, "corpseOriginal", "Items/Pokemon/Corpses/Original"},
		{13, "Alolan", 1, false, true, true, ItemR, MapP, "corpseAlolan", "Items/Pokemon/Corpses/Alolan"},
		{14, "Galarian", 1, false, true, true, ItemR, MapP, "corpseGalarian", "Items/Pokemon/Corpses/Galarian"},
		{15, "Hisuian", 1, false, true, true, ItemR, MapP, "corpseHisuian", "Items/Pokemon/Corpses/Hisuian"},
		{16, "Paldean", 1, false, true, true, ItemR, MapP, "corpsePaldean", "Items/Pokemon/Corpses/Paldean"},
		{17, "Alive", 1, false, true, true, ItemR, MapP, "pokemonIconAlive", "Items/Pokemon/Icons/Alive/Base"},
		{18, "Alive Shiny", 1, false, true, true, ItemR, MapP, "pokemonIconAliveShiny", "Items/Pokemon/Icons/Alive/Shiny"},
		{19, "Alive Mega", 1, false, true, true, ItemR, MapP, "pokemonIconAliveMega", "Items/Pokemon/Icons/Alive/Mega"},
		{20, "Alive Alolan", 1, false, true, true, ItemR, MapP, "pokemonIconAliveAlolan", "Items/Pokemon/Icons/Alive/Alolan"},
		{21, "Alive Galarian", 1, false, true, true, ItemR, MapP, "pokemonIconAliveGalarian", "Items/Pokemon/Icons/Alive/Galarian"},
		{22, "Alive Hisuian", 1, false, true, true, ItemR, MapP, "pokemonIconAliveHisuian", "Items/Pokemon/Icons/Alive/Hisuian"},
		{23, "Alive Paldean", 1, false, true, true, ItemR, MapP, "pokemonIconAlivePaldean", "Items/Pokemon/Icons/Alive/Paldean"},
		{24, "Alive Original", 1, false, true, true, ItemR, MapP, "pokemonIconAliveOriginal", "Items/Pokemon/Icons/Alive/Original"},
		{25, "Fainted", 1, false, true, true, ItemR, MapP, "pokemonIconFainted", "Items/Pokemon/Icons/Fainted/Base"},
		{26, "Fainted Shiny", 1, false, true, true, ItemR, MapP, "pokemonIconFaintedShiny", "Items/Pokemon/Icons/Fainted/Shiny"},
		{27, "Fainted Mega", 1, false, true, true, ItemR, MapP, "pokemonIconFaintedMega", "Items/Pokemon/Icons/Fainted/Mega"},
		{28, "Fainted Alolan", 1, false, true, true, ItemR, MapP, "pokemonIconFaintedAlolan", "Items/Pokemon/Icons/Fainted/Alolan"},
		{29, "Fainted Galarian", 1, false, true, true, ItemR, MapP, "pokemonIconFaintedGalarian", "Items/Pokemon/Icons/Fainted/Galarian"},
		{30, "Fainted Hisuian", 1, false, true, true, ItemR, MapP, "pokemonIconFaintedHisuian", "Items/Pokemon/Icons/Fainted/Hisuian"},
		{31, "Fainted Paldean", 1, false, true, true, ItemR, MapP, "pokemonIconFaintedPaldean", "Items/Pokemon/Icons/Fainted/Paldean"},
		{32, "Fainted Original", 1, false, true, true, ItemR, MapP, "pokemonIconFaintedOriginal", "Items/Pokemon/Icons/Fainted/Original"},
		{33, "Vegetation", 1, false, true, true, ItemR, MapP, "natureVegetation", "Items/World/Nature/Vegetation"},
		{34, "Water", 1, false, true, true, ItemR, MapP, "natureWater", "Items/World/Nature/Water"},
		{35, "Terrain", 1, false, true, true, ItemR, MapP, "natureTerrain", "Items/World/Nature/Terrain"},
		{36, "Floors", 1, false, true, true, ItemR, MapP, "floor", "Items/World/Architecture/Floors"},
		{37, "Walls", 1, false, true, true, ItemR, MapP, "wall", "Items/World/Architecture/Walls"},
		{38, "Doors", 1, false, true, true, ItemR, MapP, "door", "Items/World/Architecture/Doors"},
		{39, "Windows", 1, false, true, true, ItemR, MapP, "window", "Items/World/Architecture/Windows"},
		{40, "Decorations", 1, false, true, true, ItemR, MapP, "decoration", "Items/World/Decorations"},
		{41, "Food", 1, false, true, true, ItemR, MapP, "food", "Items/World/Food"},
		{42, "Trainers", 1, true, true, false, OutfitR, BrowseP, "outfit", "Outfits/Trainers"},
		{43, "NPCs", 1, true, true, false, CreatureR, NpcP, "npc", "Outfits/NPCs"},
		{44, "Base", 1, true, true, false, CreatureR, PokeP, "pokemon", "Pokemon/Sprites/Base"},
		{45, "Shiny", 1, true, true, false, CreatureR, PokeP, "pokemonShiny", "Pokemon/Sprites/Shiny"},
		{46, "Mega", 1, true, true, false, CreatureR, PokeP, "pokemonMega", "Pokemon/Sprites/Mega"},
		{47, "Alolan", 1, true, true, false, CreatureR, PokeP, "pokemonAlolan", "Pokemon/Sprites/Alolan"},
		{48, "Galarian", 1, true, true, false, CreatureR, PokeP, "pokemonGalarian", "Pokemon/Sprites/Galarian"},
		{49, "Hisuian", 1, true, true, false, CreatureR, PokeP, "pokemonHisuian", "Pokemon/Sprites/Hisuian"},
		{50, "Paldean", 1, true, true, false, CreatureR, PokeP, "pokemonPaldean", "Pokemon/Sprites/Paldean"},
		{51, "Original", 1, true, true, false, CreatureR, PokeP, "pokemonOriginal", "Pokemon/Sprites/Original"},
		{52, "Base", 1, true, true, false, CreatureR, BrowseP, "pokemonAddon", "Pokemon/Addons/Base"},
		{53, "Shiny", 1, true, true, false, CreatureR, BrowseP, "pokemonAddonShiny", "Pokemon/Addons/Shiny"},
		{54, "Mega", 1, true, true, false, CreatureR, BrowseP, "pokemonAddonMega", "Pokemon/Addons/Mega"},
		{55, "Alolan", 1, true, true, false, CreatureR, BrowseP, "pokemonAddonAlolan", "Pokemon/Addons/Alolan"},
		{56, "Galarian", 1, true, true, false, CreatureR, BrowseP, "pokemonAddonGalarian", "Pokemon/Addons/Galarian"},
		{57, "Hisuian", 1, true, true, false, CreatureR, BrowseP, "pokemonAddonHisuian", "Pokemon/Addons/Hisuian"},
		{58, "Paldean", 1, true, true, false, CreatureR, BrowseP, "pokemonAddonPaldean", "Pokemon/Addons/Paldean"},
		{59, "Original", 1, true, true, false, CreatureR, BrowseP, "pokemonAddonOriginal", "Pokemon/Addons/Original"},
		{60, "Fly", 1, true, true, false, CreatureR, BrowseP, "pokemonFly", "Pokemon/Actions/Movement/Fly"},
		{61, "Surf", 1, true, true, false, CreatureR, BrowseP, "pokemonSurf", "Pokemon/Actions/Movement/Surf"},
		{62, "Ride", 1, true, true, false, CreatureR, BrowseP, "pokemonRide", "Pokemon/Actions/Movement/Ride"},
		{63, "Combat", 1, true, true, false, CreatureR, BrowseP, "pokemonCombat", "Pokemon/Actions/Combat"},
		{64, "Move Effects", 1, false, true, false, EffectR, BrowseP, "visualEffect", "Effects/Move Effects"},
		{65, "Poke Ball Effects", 1, false, true, false, EffectR, BrowseP, "effectPokeball", "Effects/Poke Ball Effects"},
		{66, "General", 1, false, true, false, MissileR, BrowseP, "missile", "Missiles/General"},
		{67, "Poke Balls", 1, false, true, false, MissileR, BrowseP, "missilePokeball", "Missiles/Poke Balls"},
		{68, "Pokemon Loots", 1, false, true, true, ItemR, MapP, "pokemonLoots", "Items/Pokemon/Pokemon Loots"},
		{69, "Economy", 1, false, true, true, ItemR, MapP, "economy", "Items/Pokemon/Economy"},
		{70, "Berries", 1, false, true, true, ItemR, MapP, "berries", "Items/Pokemon/Berries"},
		{71, "Pokemon Items", 1, false, true, true, ItemR, MapP, "pokemonItems", "Items/Pokemon/Pokemon Items"},
		{72, "Floor Borders", 1, false, true, true, ItemR, MapP, "floorBorders", "Items/World/Floor Borders"},
		{73, "Structures", 1, false, true, true, ItemR, MapP, "structures", "Items/World/Structures"},
	};
	return kNative;
}

} // namespace

const std::vector<CategoryDefinition>& nativeCategories() {
	const auto& cats = buildNativeCategories();
	ASSERT(cats.size() == static_cast<size_t>(ThingCategory::Last));
	ASSERT(cats[0].id == 0 && cats[0].firstClientId == 100 && !cats[0].usesSpriteIdPacking);
	ASSERT(cats[0].isItemFamily);
	for (size_t i = 0; i < cats.size(); ++i) {
		ASSERT(cats[i].id == static_cast<uint8_t>(i));
	}
	return cats;
}

const CategoryDefinition* findCategory(uint8_t id) {
	const auto& cats = nativeCategories();
	if (id >= cats.size() || cats[id].id != id) {
		return nullptr;
	}
	return &cats[id];
}

const CategoryDefinition* findCategory(ThingCategory category) {
	if (category == ThingCategory::Invalid || category == ThingCategory::Last) {
		return nullptr;
	}
	return findCategory(static_cast<uint8_t>(category));
}

const CategoryDefinition* findCategoryByName(std::string_view name) {
	if (name.empty()) {
		return nullptr;
	}
	auto compactAscii = [](std::string_view view) {
		std::string compact;
		compact.reserve(view.size());
		for (char ch : view) {
			if (ch != '_' && ch != ' ' && ch != '-') {
				compact.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(ch))));
			}
		}
		return compact;
	};

	const std::string key = toLowerAscii(name);
	const std::string compact = compactAscii(name);
	for (const auto& def : nativeCategories()) {
		if (toLowerAscii(def.name) == key) {
			return &def;
		}
		if (def.key && def.key[0] != '\0' && toLowerAscii(def.key) == key) {
			return &def;
		}
	}
	for (const auto& def : nativeCategories()) {
		if (compactAscii(def.name) == compact) {
			return &def;
		}
		if (def.key && def.key[0] != '\0' && compactAscii(def.key) == compact) {
			return &def;
		}
	}
	if (compact == "held") {
		return findCategory(ThingCategory::HeldX);
	}
	return nullptr;
}

int nativeDatSectionCount() {
	return static_cast<int>(nativeCategories().size());
}
