//////////////////////////////////////////////////////////////////////
// CategoryDefinition registry for native PokeMyth 3.33 (K-full, 68 leaves)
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

// Wire table — 68 CategoryNode leaves. UI groups are uiPath folders only.
const std::vector<CategoryDefinition>& buildNativeCategories() {
	static const std::vector<CategoryDefinition> kNative = {
		// id, name, first, dir, packing, itemFamily, render, palette, key, uiPath
		{0, "Uncategorized", 100, false, false, true, ItemR, MapP, "item", "Items/Uncategorized"},
		{1, "Held X", 1, false, true, true, ItemR, MapP, "heldX", "Items/Held/X"},
		{2, "Held Y", 1, false, true, true, ItemR, MapP, "heldY", "Items/Held/Y"},
		{3, "Held Z", 1, false, true, true, ItemR, MapP, "heldZ", "Items/Held/Z"},
		{4, "Base", 1, false, true, true, ItemR, MapP, "corpseBase", "Items/Corpses/Base"},
		{5, "Shiny", 1, false, true, true, ItemR, MapP, "corpseShiny", "Items/Corpses/Shiny"},
		{6, "Original", 1, false, true, true, ItemR, MapP, "corpseOriginal", "Items/Corpses/Original"},
		{7, "Alolan", 1, false, true, true, ItemR, MapP, "corpseAlolan", "Items/Corpses/Alolan"},
		{8, "Galarian", 1, false, true, true, ItemR, MapP, "corpseGalarian", "Items/Corpses/Galarian"},
		{9, "Hisuian", 1, false, true, true, ItemR, MapP, "corpseHisuian", "Items/Corpses/Hisuian"},
		{10, "Paldean", 1, false, true, true, ItemR, MapP, "corpsePaldean", "Items/Corpses/Paldean"},
		{11, "Mega", 1, false, true, true, ItemR, MapP, "corpseMega", "Items/Corpses/Mega"},
		{12, "Alive", 1, false, true, true, ItemR, MapP, "pokemonIconAlive", "Items/Icons/Alive/Original"},
		{13, "Alive Shiny", 1, false, true, true, ItemR, MapP, "pokemonIconAliveShiny", "Items/Icons/Alive/Shiny"},
		{14, "Alive Alolan", 1, false, true, true, ItemR, MapP, "pokemonIconAliveAlolan", "Items/Icons/Alive/Alolan"},
		{15, "Alive Galarian", 1, false, true, true, ItemR, MapP, "pokemonIconAliveGalarian", "Items/Icons/Alive/Galarian"},
		{16, "Alive Hisuian", 1, false, true, true, ItemR, MapP, "pokemonIconAliveHisuian", "Items/Icons/Alive/Hisuian"},
		{17, "Alive Paldean", 1, false, true, true, ItemR, MapP, "pokemonIconAlivePaldean", "Items/Icons/Alive/Paldean"},
		{18, "Alive Mega", 1, false, true, true, ItemR, MapP, "pokemonIconAliveMega", "Items/Icons/Alive/Mega"},
		{19, "Alive Regional", 1, false, true, true, ItemR, MapP, "pokemonIconAliveRegional", "Items/Icons/Alive/Regional"},
		{20, "Fainted", 1, false, true, true, ItemR, MapP, "pokemonIconFainted", "Items/Icons/Fainted/Original"},
		{21, "Fainted Shiny", 1, false, true, true, ItemR, MapP, "pokemonIconFaintedShiny", "Items/Icons/Fainted/Shiny"},
		{22, "Fainted Alolan", 1, false, true, true, ItemR, MapP, "pokemonIconFaintedAlolan", "Items/Icons/Fainted/Alolan"},
		{23, "Fainted Galarian", 1, false, true, true, ItemR, MapP, "pokemonIconFaintedGalarian", "Items/Icons/Fainted/Galarian"},
		{24, "Fainted Hisuian", 1, false, true, true, ItemR, MapP, "pokemonIconFaintedHisuian", "Items/Icons/Fainted/Hisuian"},
		{25, "Fainted Paldean", 1, false, true, true, ItemR, MapP, "pokemonIconFaintedPaldean", "Items/Icons/Fainted/Paldean"},
		{26, "Fainted Mega", 1, false, true, true, ItemR, MapP, "pokemonIconFaintedMega", "Items/Icons/Fainted/Mega"},
		{27, "Fainted Regional", 1, false, true, true, ItemR, MapP, "pokemonIconFaintedRegional", "Items/Icons/Fainted/Regional"},
		{28, "Vegetation", 1, false, true, true, ItemR, MapP, "natureVegetation", "Items/World/Nature/Vegetation"},
		{29, "Water", 1, false, true, true, ItemR, MapP, "natureWater", "Items/World/Nature/Water"},
		{30, "Terrain", 1, false, true, true, ItemR, MapP, "natureTerrain", "Items/World/Nature/Terrain"},
		{31, "Rock", 1, false, true, true, ItemR, MapP, "natureRock", "Items/World/Nature/Rock"},
		{32, "Tree", 1, false, true, true, ItemR, MapP, "natureTree", "Items/World/Nature/Tree"},
		{33, "Flower", 1, false, true, true, ItemR, MapP, "natureFlower", "Items/World/Nature/Flower"},
		{34, "Cave", 1, false, true, true, ItemR, MapP, "natureCave", "Items/World/Nature/Cave"},
		{35, "Floor", 1, false, true, true, ItemR, MapP, "floor", "Items/World/Architecture/Floor"},
		{36, "Wall", 1, false, true, true, ItemR, MapP, "wall", "Items/World/Architecture/Wall"},
		{37, "Door", 1, false, true, true, ItemR, MapP, "door", "Items/World/Architecture/Door"},
		{38, "Window", 1, false, true, true, ItemR, MapP, "window", "Items/World/Architecture/Window"},
		{39, "Decoration", 1, false, true, true, ItemR, MapP, "decoration", "Items/World/Architecture/Decoration"},
		{40, "Container", 1, false, true, true, ItemR, MapP, "container", "Items/World/Architecture/Container"},
		{41, "Roof", 1, false, true, true, ItemR, MapP, "roof", "Items/World/Architecture/Roof"},
		{42, "Stairs", 1, false, true, true, ItemR, MapP, "stairs", "Items/World/Architecture/Stairs"},
		{43, "Fence", 1, false, true, true, ItemR, MapP, "fence", "Items/World/Architecture/Fence"},
		{44, "Food", 1, false, true, true, ItemR, MapP, "food", "Items/World/Food/Food"},
		{45, "Potion", 1, false, true, true, ItemR, MapP, "potion", "Items/World/Food/Potion"},
		{46, "Berry", 1, false, true, true, ItemR, MapP, "berry", "Items/World/Food/Berry"},
		{47, "Pokeball", 1, false, true, true, ItemR, MapP, "pokeball", "Items/Poké Balls"},
		{48, "Evolve Stone", 1, false, true, true, ItemR, MapP, "evolveStone", "Items/Stones/Evolve"},
		{49, "Evolve Stone Shiny", 1, false, true, true, ItemR, MapP, "evolveStoneShiny", "Items/Stones/Evolve Shiny"},
		{50, "Mega Stone", 1, false, true, true, ItemR, MapP, "megaStone", "Items/Stones/Mega"},
		{51, "Trainers", 1, true, true, false, OutfitR, BrowseP, "outfit", "Outfits/Trainers"},
		{52, "Trainer Addon", 1, true, true, false, OutfitR, BrowseP, "outfitAddon", "Outfits/Trainers/Addon"},
		{53, "Npc", 1, true, true, false, CreatureR, NpcP, "npc", "Outfits/NPC"},
		{54, "Sprites", 1, true, true, false, CreatureR, PokeP, "pokemon", "Pokémon/Sprites"},
		{55, "Addons", 1, true, true, false, CreatureR, BrowseP, "pokemonAddon", "Pokémon/Addons"},
		{56, "Ability", 1, true, true, false, CreatureR, BrowseP, "pokemonAbility", "Pokémon/Ability"},
		{57, "Fly", 1, true, true, false, CreatureR, BrowseP, "pokemonFly", "Pokémon/Fly"},
		{58, "Surf", 1, true, true, false, CreatureR, BrowseP, "pokemonSurf", "Pokémon/Surf"},
		{59, "Ride", 1, true, true, false, CreatureR, BrowseP, "pokemonRide", "Pokémon/Ride"},
		{60, "Combat", 1, true, true, false, CreatureR, BrowseP, "pokemonCombat", "Pokémon/Combat"},
		{61, "General", 1, false, true, false, EffectR, BrowseP, "visualEffect", "Effects/General"},
		{62, "Poké Balls", 1, false, true, false, EffectR, BrowseP, "effectPokeball", "Effects/Poké Balls"},
		{63, "Move", 1, false, true, false, EffectR, BrowseP, "effectMove", "Effects/Move"},
		{64, "Status", 1, false, true, false, EffectR, BrowseP, "effectStatus", "Effects/Status"},
		{65, "General", 1, false, true, false, MissileR, BrowseP, "missile", "Missiles/General"},
		{66, "Move", 1, false, true, false, MissileR, BrowseP, "missileMove", "Missiles/Move"},
		{67, "Poké Balls", 1, false, true, false, MissileR, BrowseP, "missilePokeball", "Missiles/Poké Balls"},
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
	// v1.1 lua key "held" → K-full heldX (split leaf, not a rematerialized OTB row).
	if (compact == "held") {
		return findCategory(ThingCategory::HeldX);
	}
	return nullptr;
}

int nativeDatSectionCount() {
	return static_cast<int>(nativeCategories().size());
}
