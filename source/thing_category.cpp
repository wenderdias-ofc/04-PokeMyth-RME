//////////////////////////////////////////////////////////////////////
// CategoryDefinition registry for native PokeMyth 3.33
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

// Wire table — ids 0–16 are frozen; 17–37 are empty DAT leaves (hierarchy v1).
const std::vector<CategoryDefinition>& buildNativeCategories() {
	static const std::vector<CategoryDefinition> kNative = {
		// id, name, first, isDat, sprites, anim, dir, otb, packing, pokemonFamily, itemFamily, render, palette, key
		{0, "Item", 100, true, true, true, false, true, false, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "item"},
		{1, "Outfit", 1, true, true, true, true, false, true, false, false, CategoryRenderMode::OutfitColorized, CategoryPaletteType::BrowseOnly, "outfit"},
		{2, "Npc", 1, true, true, true, true, false, true, false, false, CategoryRenderMode::CreatureLook, CategoryPaletteType::CreatureNpc, "npc"},
		{3, "Pokemon", 1, true, true, true, true, false, true, true, false, CategoryRenderMode::CreatureLook, CategoryPaletteType::CreaturePokemon, "pokemon"},
		{4, "PokemonAddon", 1, true, true, true, true, false, true, true, false, CategoryRenderMode::CreatureLook, CategoryPaletteType::BrowseOnly, "pokemonAddon"},
		{5, "PokemonAbility", 1, true, true, true, true, false, true, true, false, CategoryRenderMode::CreatureLook, CategoryPaletteType::BrowseOnly, "pokemonAbility"},
		{6, "VisualEffect", 1, true, true, true, false, false, true, false, false, CategoryRenderMode::Effect, CategoryPaletteType::BrowseOnly, "visualEffect"},
		{7, "Missile", 1, true, true, true, false, false, true, false, false, CategoryRenderMode::Missile, CategoryPaletteType::BrowseOnly, "missile"},
		{8, "Base", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "corpseBase"},
		{9, "Shiny", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "corpseShiny"},
		{10, "Regional", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "corpseRegional"},
		{11, "PokeMyth", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "corpsePokeMyth"},
		{12, "Pokeball", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "pokeball"},
		{13, "Alive", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "pokemonIconAlive"},
		{14, "Fainted", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "pokemonIconFainted"},
		{15, "Stone", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "evolveStone"},
		{16, "Mega Stone", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "megaStone"},
		{17, "CorpseMega", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "corpseMega"},
		{18, "CorpseAlolan", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "corpseAlolan"},
		{19, "CorpseGalarian", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "corpseGalarian"},
		{20, "CorpseHisuian", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "corpseHisuian"},
		{21, "CorpsePaldean", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "corpsePaldean"},
		{22, "EvolveStoneShiny", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "evolveStoneShiny"},
		{23, "NatureVegetation", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "natureVegetation"},
		{24, "NatureWater", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "natureWater"},
		{25, "NatureTerrain", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "natureTerrain"},
		{26, "Floor", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "floor"},
		{27, "Wall", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "wall"},
		{28, "Door", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "door"},
		{29, "Window", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "window"},
		{30, "Decoration", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "decoration"},
		{31, "Container", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "container"},
		{32, "Food", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "food"},
		{33, "Potion", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "potion"},
		{34, "Held", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "held"},
		{35, "EffectPokeball", 1, true, true, true, false, false, true, false, false, CategoryRenderMode::Effect, CategoryPaletteType::BrowseOnly, "effectPokeball"},
		{36, "MissileMove", 1, true, true, true, false, false, true, false, false, CategoryRenderMode::Missile, CategoryPaletteType::BrowseOnly, "missileMove"},
		{37, "MissilePokeball", 1, true, true, true, false, false, true, false, false, CategoryRenderMode::Missile, CategoryPaletteType::BrowseOnly, "missilePokeball"},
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
		ASSERT(cats[i].isDatSection);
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
	// Accept lua/OTB camelCase keys (corpseBase) and display names (Base).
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
	// Accept optional separators (pokemon_addon / pokemonaddon / corpseBase)
	for (const auto& def : nativeCategories()) {
		if (compactAscii(def.name) == compact) {
			return &def;
		}
		if (def.key && def.key[0] != '\0' && compactAscii(def.key) == compact) {
			return &def;
		}
	}
	return nullptr;
}

int nativeDatSectionCount() {
	int count = 0;
	for (const auto& def : nativeCategories()) {
		if (def.isDatSection) {
			++count;
		}
	}
	return count;
}
