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

// Wire table — ids 0–9 are frozen; 10–35 are the locked v1.1 keys.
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
		{10, "PokeMyth", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "corpsePokeMyth"},
		{11, "Pokeball", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "pokeball"},
		{12, "Alive", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "pokemonIconAlive"},
		{13, "Fainted", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "pokemonIconFainted"},
		{14, "Stone", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "evolveStone"},
		{15, "Mega Stone", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "megaStone"},
		{16, "CorpseAlolan", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "corpseAlolan"},
		{17, "CorpseGalarian", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "corpseGalarian"},
		{18, "CorpseHisuian", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "corpseHisuian"},
		{19, "CorpsePaldean", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "corpsePaldean"},
		{20, "EvolveStoneShiny", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "evolveStoneShiny"},
		{21, "NatureVegetation", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "natureVegetation"},
		{22, "NatureWater", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "natureWater"},
		{23, "NatureTerrain", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "natureTerrain"},
		{24, "Floor", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "floor"},
		{25, "Wall", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "wall"},
		{26, "Door", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "door"},
		{27, "Window", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "window"},
		{28, "Decoration", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "decoration"},
		{29, "Container", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "container"},
		{30, "Food", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "food"},
		{31, "Potion", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "potion"},
		{32, "Held", 1, true, true, true, false, true, true, false, true, CategoryRenderMode::Item, CategoryPaletteType::MapItem, "held"},
		{33, "EffectPokeball", 1, true, true, true, false, false, true, false, false, CategoryRenderMode::Effect, CategoryPaletteType::BrowseOnly, "effectPokeball"},
		{34, "MissileMove", 1, true, true, true, false, false, true, false, false, CategoryRenderMode::Missile, CategoryPaletteType::BrowseOnly, "missileMove"},
		{35, "MissilePokeball", 1, true, true, true, false, false, true, false, false, CategoryRenderMode::Missile, CategoryPaletteType::BrowseOnly, "missilePokeball"},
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
