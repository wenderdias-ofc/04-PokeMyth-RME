//////////////////////////////////////////////////////////////////////
// This file is part of Remere's Map Editor
//////////////////////////////////////////////////////////////////////
// Remere's Map Editor is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// Remere's Map Editor is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program. If not, see <http://www.gnu.org/licenses/>.
//////////////////////////////////////////////////////////////////////

#include "main.h"

#include "graphics.h"

#include "client_assets.h"
#include "client_version.h"
#include "thing_category.h"
#include "artprovider.h"
#include "filehandle.h"
#include "settings.h"
#include "gui.h"
#include "otml.h"
#include "sprites.h"
#include "pngfiles.h"

#include "gl_compat.h"

#include "gl_renderer.h"

#include <wx/rawbmp.h>

#ifndef GL_CLAMP_TO_EDGE
	#define GL_CLAMP_TO_EDGE 0x812F
#endif

GameSprite g_gameSprite;

// All 133 template colors
static uint32_t TemplateOutfitLookupTable[] = {
	0xFFFFFF,
	0xFFD4BF,
	0xFFE9BF,
	0xFFFFBF,
	0xE9FFBF,
	0xD4FFBF,
	0xBFFFBF,
	0xBFFFD4,
	0xBFFFE9,
	0xBFFFFF,
	0xBFE9FF,
	0xBFD4FF,
	0xBFBFFF,
	0xD4BFFF,
	0xE9BFFF,
	0xFFBFFF,
	0xFFBFE9,
	0xFFBFD4,
	0xFFBFBF,
	0xDADADA,
	0xBF9F8F,
	0xBFAF8F,
	0xBFBF8F,
	0xAFBF8F,
	0x9FBF8F,
	0x8FBF8F,
	0x8FBF9F,
	0x8FBFAF,
	0x8FBFBF,
	0x8FAFBF,
	0x8F9FBF,
	0x8F8FBF,
	0x9F8FBF,
	0xAF8FBF,
	0xBF8FBF,
	0xBF8FAF,
	0xBF8F9F,
	0xBF8F8F,
	0xB6B6B6,
	0xBF7F5F,
	0xBFAF8F,
	0xBFBF5F,
	0x9FBF5F,
	0x7FBF5F,
	0x5FBF5F,
	0x5FBF7F,
	0x5FBF9F,
	0x5FBFBF,
	0x5F9FBF,
	0x5F7FBF,
	0x5F5FBF,
	0x7F5FBF,
	0x9F5FBF,
	0xBF5FBF,
	0xBF5F9F,
	0xBF5F7F,
	0xBF5F5F,
	0x919191,
	0xBF6A3F,
	0xBF943F,
	0xBFBF3F,
	0x94BF3F,
	0x6ABF3F,
	0x3FBF3F,
	0x3FBF6A,
	0x3FBF94,
	0x3FBFBF,
	0x3F94BF,
	0x3F6ABF,
	0x3F3FBF,
	0x6A3FBF,
	0x943FBF,
	0xBF3FBF,
	0xBF3F94,
	0xBF3F6A,
	0xBF3F3F,
	0x6D6D6D,
	0xFF5500,
	0xFFAA00,
	0xFFFF00,
	0xAAFF00,
	0x54FF00,
	0x00FF00,
	0x00FF54,
	0x00FFAA,
	0x00FFFF,
	0x00A9FF,
	0x0055FF,
	0x0000FF,
	0x5500FF,
	0xA900FF,
	0xFE00FF,
	0xFF00AA,
	0xFF0055,
	0xFF0000,
	0x484848,
	0xBF3F00,
	0xBF7F00,
	0xBFBF00,
	0x7FBF00,
	0x3FBF00,
	0x00BF00,
	0x00BF3F,
	0x00BF7F,
	0x00BFBF,
	0x007FBF,
	0x003FBF,
	0x0000BF,
	0x3F00BF,
	0x7F00BF,
	0xBF00BF,
	0xBF007F,
	0xBF003F,
	0xBF0000,
	0x242424,
	0x7F2A00,
	0x7F5500,
	0x7F7F00,
	0x557F00,
	0x2A7F00,
	0x007F00,
	0x007F2A,
	0x007F55,
	0x007F7F,
	0x00547F,
	0x002A7F,
	0x00007F,
	0x2A007F,
	0x54007F,
	0x7F007F,
	0x7F0055,
	0x7F002A,
	0x7F0000,
};

GraphicManager::GraphicManager() :
	otfi_found(false),
	is_extended(false),
	has_frame_durations(false),
	has_frame_groups(false),
	loaded_textures(0),
	lastclean {} {
	animation_timer = newd wxStopWatch();
	animation_timer->Start();
}

GraphicManager::~GraphicManager() {
	for (SpriteMap::iterator iter = sprite_space.begin(); iter != sprite_space.end(); ++iter) {
		delete iter->second;
		iter->second = nullptr;
	}

	for (ImageMap::iterator iter = image_space.begin(); iter != image_space.end(); ++iter) {
		delete iter->second;
		iter->second = nullptr;
	}

	sprite_space.clear();
	image_space.clear();

	delete animation_timer;
	animation_timer = nullptr;
}

GLuint GraphicManager::getFreeTextureID() {
	GLuint id = 0;
	glGenTextures(1, &id);
	return id;
}

void GraphicManager::clear() {
	SpriteMap new_sprite_space;
	for (SpriteMap::iterator iter = sprite_space.begin(); iter != sprite_space.end(); ++iter) {
		if (iter->first >= 0) { // Don't clean internal sprites
			delete iter->second;
			iter->second = nullptr;
		} else {
			new_sprite_space.insert(std::make_pair(iter->first, iter->second));
		}
	}

	for (ImageMap::iterator iter = image_space.begin(); iter != image_space.end(); ++iter) {
		delete iter->second;
		iter->second = nullptr;
	}

	sprite_space.swap(new_sprite_space);
	image_space.clear();
	cleanup_list.clear();

	sprite_file_handle.reset();
	spritefile.clear();

	thing_counts.fill(0);
	dat_format = DAT_FORMAT_UNKNOWN;
	loaded_textures = 0;
	lastclean = std::chrono::steady_clock::now();
}

void GraphicManager::cleanSoftwareSprites() {
	for (SpriteMap::iterator iter = sprite_space.begin(); iter != sprite_space.end(); ++iter) {
		if (iter->first >= 0) { // Don't clean internal sprites
			iter->second->unloadDC();
		}
	}
}

GameSprite* GraphicManager::getCreatureSprite(int lookType, ThingCategory category) {
	return getThingSprite(static_cast<uint16_t>(lookType), category);
}

int GraphicManager::packThingKey(ThingCategory category, uint16_t localId) const {
	return thingSpriteSpaceKey(category, localId);
}

int GraphicManager::spriteSpaceKey(ThingCategory category, uint16_t localId) const {
	return thingSpriteSpaceKey(category, localId);
}

GameSprite* GraphicManager::getThingSprite(uint16_t id, ThingCategory category) {
	if (id == 0 || category == ThingCategory::Invalid) {
		return nullptr;
	}
	const CategoryDefinition* def = findCategory(category);
	if (!def) {
		return nullptr;
	}
	const int key = thingSpriteSpaceKey(def, id);
	SpriteMap::iterator it = sprite_space.find(key);
	if (it != sprite_space.end()) {
		return static_cast<GameSprite*>(it->second);
	}
	return nullptr;
}

uint16_t GraphicManager::getThingCount(ThingCategory category) const {
	const auto index = static_cast<size_t>(category);
	if (index >= thing_counts.size()) {
		return 0;
	}
	return thing_counts[index];
}

void GraphicManager::setThingCount(ThingCategory category, uint16_t count) {
	const auto index = static_cast<size_t>(category);
	if (index >= thing_counts.size()) {
		return;
	}
	thing_counts[index] = count;
}

uint16_t GraphicManager::getItemSpriteMaxID() const {
	return getThingCount(ThingCategory::Item);
}

uint16_t GraphicManager::getCreatureSpriteMaxID() const {
	// Prefer pokemon section size; palette uses this as max lookType estimate.
	const uint16_t pokemon = getThingCount(ThingCategory::Pokemon);
	if (pokemon > 0) {
		return pokemon;
	}
	const uint16_t npc = getThingCount(ThingCategory::Npc);
	if (npc > 0) {
		return npc;
	}
	return getThingCount(ThingCategory::Outfit);
}

bool GraphicManager::getSpriteRGBAImage(uint32_t spriteId, wxImage &outImage) {
	if (spriteId == 0) {
		return false;
	}
	ImageMap::iterator it = image_space.find(static_cast<int>(spriteId));
	GameSprite::NormalImage* image = nullptr;
	if (it != image_space.end()) {
		image = dynamic_cast<GameSprite::NormalImage*>(it->second);
	}
	if (!image) {
		// Lazy entry so loadSpriteDump can still resolve by raw SPR offset table.
		image = newd GameSprite::NormalImage();
		image->id = spriteId;
		image_space[static_cast<int>(spriteId)] = image;
	}
	uint8_t* rgba = image->getRGBAData();
	if (!rgba) {
		return false;
	}
	const int pixels = rme::SpritePixels; // 32
	const size_t size = static_cast<size_t>(pixels) * static_cast<size_t>(pixels);
	outImage.Create(pixels, pixels, false);
	if (!outImage.HasAlpha()) {
		outImage.InitAlpha();
	}
	unsigned char* rgb = outImage.GetData();
	unsigned char* alpha = outImage.GetAlpha();
	for (size_t i = 0; i < size; ++i) {
		rgb[i * 3 + 0] = rgba[i * 4 + 0];
		rgb[i * 3 + 1] = rgba[i * 4 + 1];
		rgb[i * 3 + 2] = rgba[i * 4 + 2];
		alpha[i] = rgba[i * 4 + 3];
	}
	return outImage.IsOk();
}

GameSprite* GraphicManager::getEditorSprite(int id) {
	if (id >= 0) {
		return nullptr;
	}

	SpriteMap::iterator it = sprite_space.find(id);
	if (it != sprite_space.end()) {
		return dynamic_cast<GameSprite*>(it->second);
	}
	return nullptr;
}

Sprite* GraphicManager::getSprite(int id) {
	SpriteMap::iterator it = sprite_space.find(id);
	if (it != sprite_space.end()) {
		return it->second;
	}
	return nullptr;
}

#define loadPNGFile(name) _wxGetBitmapFromMemory(name, sizeof(name))
inline wxBitmap* _wxGetBitmapFromMemory(const unsigned char* data, int length) {
	wxMemoryInputStream is(data, length);
	wxImage img(is, "image/png");
	if (!img.IsOk()) {
		return nullptr;
	}
	return newd wxBitmap(img, -1);
}

bool GraphicManager::loadEditorSprites() {
	// Unused graphics MIGHT be loaded here, but it's a neglectable loss
	sprite_space[EDITOR_SPRITE_SELECTION_MARKER] = newd EditorSprite(
		newd wxBitmap(selection_marker_xpm16x16),
		newd wxBitmap(selection_marker_xpm32x32)
	);
	sprite_space[EDITOR_SPRITE_BRUSH_CD_1x1] = newd EditorSprite(
		loadPNGFile(circular_1_small_png),
		loadPNGFile(circular_1_png)
	);
	sprite_space[EDITOR_SPRITE_BRUSH_CD_3x3] = newd EditorSprite(
		loadPNGFile(circular_2_small_png),
		loadPNGFile(circular_2_png)
	);
	sprite_space[EDITOR_SPRITE_BRUSH_CD_5x5] = newd EditorSprite(
		loadPNGFile(circular_3_small_png),
		loadPNGFile(circular_3_png)
	);
	sprite_space[EDITOR_SPRITE_BRUSH_CD_7x7] = newd EditorSprite(
		loadPNGFile(circular_4_small_png),
		loadPNGFile(circular_4_png)
	);
	sprite_space[EDITOR_SPRITE_BRUSH_CD_9x9] = newd EditorSprite(
		loadPNGFile(circular_5_small_png),
		loadPNGFile(circular_5_png)
	);
	sprite_space[EDITOR_SPRITE_BRUSH_CD_15x15] = newd EditorSprite(
		loadPNGFile(circular_6_small_png),
		loadPNGFile(circular_6_png)
	);
	sprite_space[EDITOR_SPRITE_BRUSH_CD_19x19] = newd EditorSprite(
		loadPNGFile(circular_7_small_png),
		loadPNGFile(circular_7_png)
	);
	sprite_space[EDITOR_SPRITE_BRUSH_SD_1x1] = newd EditorSprite(
		loadPNGFile(rectangular_1_small_png),
		loadPNGFile(rectangular_1_png)
	);
	sprite_space[EDITOR_SPRITE_BRUSH_SD_3x3] = newd EditorSprite(
		loadPNGFile(rectangular_2_small_png),
		loadPNGFile(rectangular_2_png)
	);
	sprite_space[EDITOR_SPRITE_BRUSH_SD_5x5] = newd EditorSprite(
		loadPNGFile(rectangular_3_small_png),
		loadPNGFile(rectangular_3_png)
	);
	sprite_space[EDITOR_SPRITE_BRUSH_SD_7x7] = newd EditorSprite(
		loadPNGFile(rectangular_4_small_png),
		loadPNGFile(rectangular_4_png)
	);
	sprite_space[EDITOR_SPRITE_BRUSH_SD_9x9] = newd EditorSprite(
		loadPNGFile(rectangular_5_small_png),
		loadPNGFile(rectangular_5_png)
	);
	sprite_space[EDITOR_SPRITE_BRUSH_SD_15x15] = newd EditorSprite(
		loadPNGFile(rectangular_6_small_png),
		loadPNGFile(rectangular_6_png)
	);
	sprite_space[EDITOR_SPRITE_BRUSH_SD_19x19] = newd EditorSprite(
		loadPNGFile(rectangular_7_small_png),
		loadPNGFile(rectangular_7_png)
	);

	sprite_space[EDITOR_SPRITE_OPTIONAL_BORDER_TOOL] = newd EditorSprite(
		loadPNGFile(optional_border_small_png),
		loadPNGFile(optional_border_png)
	);
	sprite_space[EDITOR_SPRITE_ERASER] = newd EditorSprite(
		loadPNGFile(eraser_small_png),
		loadPNGFile(eraser_png)
	);
	sprite_space[EDITOR_SPRITE_PZ_TOOL] = newd EditorSprite(
		loadPNGFile(protection_zone_small_png),
		loadPNGFile(protection_zone_png)
	);
	sprite_space[EDITOR_SPRITE_PVPZ_TOOL] = newd EditorSprite(
		loadPNGFile(pvp_zone_small_png),
		loadPNGFile(pvp_zone_png)
	);
	sprite_space[EDITOR_SPRITE_NOLOG_TOOL] = newd EditorSprite(
		loadPNGFile(no_logout_small_png),
		loadPNGFile(no_logout_png)
	);
	sprite_space[EDITOR_SPRITE_NOPVP_TOOL] = newd EditorSprite(
		loadPNGFile(no_pvp_small_png),
		loadPNGFile(no_pvp_png)
	);

	sprite_space[EDITOR_SPRITE_DOOR_NORMAL] = newd EditorSprite(
		loadPNGFile(door_normal_small_png),
		loadPNGFile(door_normal_png)
	);
	sprite_space[EDITOR_SPRITE_DOOR_LOCKED] = newd EditorSprite(
		loadPNGFile(door_locked_small_png),
		loadPNGFile(door_locked_png)
	);
	sprite_space[EDITOR_SPRITE_DOOR_MAGIC] = newd EditorSprite(
		loadPNGFile(door_magic_small_png),
		loadPNGFile(door_magic_png)
	);
	sprite_space[EDITOR_SPRITE_DOOR_QUEST] = newd EditorSprite(
		loadPNGFile(door_quest_small_png),
		loadPNGFile(door_quest_png)
	);
	sprite_space[EDITOR_SPRITE_WINDOW_NORMAL] = newd EditorSprite(
		loadPNGFile(window_normal_small_png),
		loadPNGFile(window_normal_png)
	);
	sprite_space[EDITOR_SPRITE_WINDOW_HATCH] = newd EditorSprite(
		loadPNGFile(window_hatch_small_png),
		loadPNGFile(window_hatch_png)
	);

	sprite_space[EDITOR_SPRITE_SELECTION_GEM] = newd EditorSprite(
		loadPNGFile(gem_edit_png),
		nullptr
	);
	sprite_space[EDITOR_SPRITE_DRAWING_GEM] = newd EditorSprite(
		loadPNGFile(gem_move_png),
		nullptr
	);

	sprite_space[EDITOR_SPRITE_MONSTERS] = GameSprite::createFromBitmap(ART_MONSTERS);
	sprite_space[EDITOR_SPRITE_NPCS] = GameSprite::createFromBitmap(ART_NPCS);
	sprite_space[EDITOR_SPRITE_HOUSE_EXIT] = GameSprite::createFromBitmap(ART_HOUSE_EXIT);
	sprite_space[EDITOR_SPRITE_PICKUPABLE_ITEM] = GameSprite::createFromBitmap(ART_PICKUPABLE);
	sprite_space[EDITOR_SPRITE_MOVEABLE_ITEM] = GameSprite::createFromBitmap(ART_MOVEABLE);
	sprite_space[EDITOR_SPRITE_PICKUPABLE_MOVEABLE_ITEM] = GameSprite::createFromBitmap(ART_PICKUPABLE_MOVEABLE);
	sprite_space[EDITOR_SPRITE_AVOIDABLE_ITEM] = GameSprite::createFromBitmap(ART_AVOIDABLE);

	return true;
}

// Native DAT/SPR asset path (OTFI + 8-section DAT + SPR).
bool GraphicManager::loadOTFI(const FileName &filename, wxString &error, wxArrayString &warnings) {
	wxDir dir(filename.GetFullPath());
	wxString otfi_file;

	otfi_found = false;

	if (dir.GetFirst(&otfi_file, "*.otfi", wxDIR_FILES)) {
		wxFileName otfi(filename.GetFullPath(), otfi_file);
		OTMLDocumentPtr doc = OTMLDocument::parse(otfi.GetFullPath().ToStdString());
		if (doc->size() == 0 || !doc->hasChildAt("DatSpr")) {
			error += "'DatSpr' tag not found";
			return false;
		}

		OTMLNodePtr node = doc->get("DatSpr");
		is_extended = node->valueAt<bool>("extended");
		has_transparency = node->valueAt<bool>("transparency");
		has_frame_durations = node->valueAt<bool>("frame-durations");
		has_frame_groups = node->valueAt<bool>("frame-groups");
		std::string metadata = node->valueAt<std::string>("metadata-file", std::string(rme_wire::DefaultAssetStem) + ".dat");
		std::string sprites = node->valueAt<std::string>("sprites-file", std::string(rme_wire::DefaultAssetStem) + ".spr");
		metadata_file = wxFileName(filename.GetFullPath(), wxString(metadata));
		sprites_file = wxFileName(filename.GetFullPath(), wxString(sprites));
		otfi_found = true;
	}

	if (!otfi_found) {
		is_extended = false;
		has_transparency = false;
		has_frame_durations = false;
		has_frame_groups = false;
		metadata_file = wxFileName(filename.GetFullPath(), wxString(rme_wire::DefaultAssetStem) + ".dat");
		sprites_file = wxFileName(filename.GetFullPath(), wxString(rme_wire::DefaultAssetStem) + ".spr");
	}

	return true;
}

bool GraphicManager::loadSpriteMetadata(const FileName &datafile, wxString &error, wxArrayString &warnings) {
	// Native DAT: 17 category sections with independent local ids.
	FileReadHandle file(nstr(datafile.GetFullPath()));

	if (!file.isOk()) {
		error += "Failed to open " + datafile.GetFullPath() + " for reading\nThe error reported was:" + wxstr(file.getErrorMessage());
		return false;
	}

	uint32_t datSignature = 0;
	if (!file.getU32(datSignature)) {
		error += "Failed to read DAT signature from " + datafile.GetFullPath();
		return false;
	}

	if (datSignature == rme_wire::DatSignatureLegacy) {
		error += wxString::Format(
			"DAT signature 0x%08X is the old 8-section PokeMyth format. Compile a 17-section DAT in Object Builder first (signature 0x%08X). File: %s",
			rme_wire::DatSignatureLegacy,
			rme_wire::DatSignature,
			datafile.GetFullPath()
		);
		return false;
	}

	if (datSignature != rme_wire::DatSignature) {
		error += wxString::Format(
			"DAT signature mismatch for native 3.33: got 0x%08X, expected 0x%08X (17 sections). File: %s",
			datSignature,
			rme_wire::DatSignature,
			datafile.GetFullPath()
		);
		return false;
	}

	if (!client_version) {
		client_version = ClientVersion::fromSettings();
	}
	dat_format = DAT_FORMAT_333;

	// Header: one U16 count per dat-section definition, in registry order (17).
	for (const auto& def : nativeCategories()) {
		if (!def.isDatSection) {
			continue;
		}
		uint16_t sectionMax = 0;
		if (!file.getU16(sectionMax)) {
			error += wxString::Format("Failed to read DAT section count for category %u (%s)", def.id, def.name);
			return false;
		}
		setThingCount(static_cast<ThingCategory>(def.id), sectionMax);
	}

	if (!otfi_found) {
		is_extended = true;
		has_frame_durations = true;
		has_frame_groups = true;
		has_transparency = true;
	} else {
		is_extended = true;
		has_transparency = true;
	}

	for (const auto& def : nativeCategories()) {
		if (!def.isDatSection) {
			continue;
		}
		const auto category = static_cast<ThingCategory>(def.id);
		const uint16_t maxId = getThingCount(category);
		const uint16_t firstId = def.firstClientId;

		// Empty section (count 0) or max below first id: skip body.
		if (maxId == 0 || maxId < firstId) {
			continue;
		}

		for (uint16_t localId = firstId; localId <= maxId; ++localId) {
			GameSprite* sType = newd GameSprite();
			sType->id = localId;

			sprite_space[thingSpriteSpaceKey(&def, localId)] = sType;

			if (!loadSpriteMetadataFlags(file, sType, error, warnings, category)) {
				error += wxString::Format("Failed to load flags for %s id %u", def.name, localId);
				return false;
			}

			if (!loadThingFrameGroups(file, sType, category, error, warnings)) {
				error += wxString::Format("Failed to load frame groups for %s id %u", def.name, localId);
				return false;
			}
		}
	}

	if (file.tell() != file.size()) {
		wxString counts;
		for (const auto& def : nativeCategories()) {
			if (!def.isDatSection) {
				continue;
			}
			if (!counts.empty()) {
				counts += " / ";
			}
			counts += wxString::Format("%u %s", getThingCount(static_cast<ThingCategory>(def.id)), def.name);
		}
		error += wxString::Format(
			"DAT EOF mismatch for %s: read %u of %u bytes after %s.",
			datafile.GetFullPath(),
			static_cast<unsigned>(file.tell()),
			static_cast<unsigned>(file.size()),
			counts
		);
		return false;
	}

	return true;
}

bool GraphicManager::loadThingFrameGroups(FileReadHandle &file, GameSprite* sType, ThingCategory category, wxString &error, wxArrayString &warnings) {
	const bool hasGroups = isDirectionalSpriteCategory(category);
	uint8_t group_count = 1;
	if (hasGroups) {
		if (!file.getU8(group_count) || group_count == 0) {
			error = "Invalid frame group count";
			return false;
		}
	}

	sType->spriteList.clear();
	sType->numsprites = 0;
	sType->sprite_phase_size = 0;

	for (uint32_t k = 0; k < group_count; ++k) {
		if (hasGroups) {
			uint8_t groupType = 0;
			file.getU8(groupType);
		}

		file.getByte(sType->width);
		file.getByte(sType->height);

		if ((sType->width > 1) || (sType->height > 1)) {
			file.skip(1);
		}

		file.getU8(sType->layers);
		file.getU8(sType->pattern_x);
		file.getU8(sType->pattern_y);
		file.getU8(sType->pattern_z);
		uint8_t group_phases = 0;
		file.getU8(group_phases);

		if (group_phases > 1) {
			uint8_t async = 0;
			int loop_count = 0;
			int8_t start_frame = 0;
			if (has_frame_durations) {
				file.getByte(async);
				file.get32(loop_count);
				file.getSByte(start_frame);
			}
			if (sType->animator) {
				delete sType->animator;
				sType->animator = nullptr;
			}
			sType->animator = newd Animator(group_phases, start_frame, loop_count, async == 1);
			if (has_frame_durations) {
				for (int i = 0; i < group_phases; i++) {
					uint32_t min = 0;
					uint32_t max = 0;
					file.getU32(min);
					file.getU32(max);
					FrameDuration* frame_duration = sType->animator->getFrameDuration(i);
					frame_duration->setValues(int(min), int(max));
				}
				sType->animator->reset();
			}
		}

		const uint32_t groupSprites = static_cast<uint32_t>(sType->width)
			* static_cast<uint32_t>(sType->height)
			* static_cast<uint32_t>(sType->layers)
			* static_cast<uint32_t>(sType->pattern_x)
			* static_cast<uint32_t>(sType->pattern_y)
			* static_cast<uint32_t>(sType->pattern_z)
			* static_cast<uint32_t>(std::max<uint8_t>(1, group_phases));

		if (sType->numsprites + groupSprites > rme_wire::MaxSpritesPerThing) {
			error = wxString::Format("Thing exceeds %u sprites", rme_wire::MaxSpritesPerThing);
			return false;
		}

		if (k == 0) {
			sType->spriteList.clear();
			sType->numsprites = 0;
			sType->sprite_phase_size = group_phases;
		} else {
			sType->sprite_phase_size = static_cast<uint8_t>(sType->sprite_phase_size + group_phases);
		}

		for (uint32_t i = 0; i < groupSprites; ++i) {
			uint32_t sprite_id = 0;
			if (is_extended) {
				file.getU32(sprite_id);
			} else {
				uint16_t u16 = 0;
				file.getU16(u16);
				sprite_id = u16;
			}

			if (image_space[sprite_id] == nullptr) {
				GameSprite::NormalImage* img = newd GameSprite::NormalImage();
				img->id = sprite_id;
				image_space[sprite_id] = img;
			}
			sType->spriteList.push_back(static_cast<GameSprite::NormalImage*>(image_space[sprite_id]));
		}
		sType->numsprites += groupSprites;
	}

	return true;
}

bool GraphicManager::loadSpriteMetadataFlags(FileReadHandle &file, GameSprite* sType, wxString &error, wxArrayString &warnings, ThingCategory category) {
	uint8_t prev_flag = 0;
	uint8_t flag = DatFlagLast;

	for (int i = 0; i < DatFlagLast; ++i) {
		prev_flag = flag;
		if (!file.getU8(flag)) {
			error = wxString::Format(
				"Unexpected EOF reading %s flags (local id %u, previous flag %u)",
				thingCategoryName(category),
				sType->id,
				prev_flag
			);
			return false;
		}

		if (flag == DatFlagLast) {
			return true;
		}

		if (flag == 16) {
			flag = DatFlagNoMoveAnimation;
		} else if (flag > 16) {
			flag -= 1;
		}

		switch (flag) {
			case DatFlagGroundBorder:
			case DatFlagOnBottom:
			case DatFlagOnTop:
			case DatFlagContainer:
			case DatFlagStackable:
			case DatFlagForceUse:
			case DatFlagMultiUse:
			case DatFlagFluidContainer:
			case DatFlagSplash:
			case DatFlagNotWalkable:
			case DatFlagNotMoveable:
			case DatFlagBlockProjectile:
			case DatFlagNotPathable:
			case DatFlagPickupable:
			case DatFlagHangable:
			case DatFlagHookSouth:
			case DatFlagHookEast:
			case DatFlagRotateable:
			case DatFlagDontHide:
			case DatFlagTranslucent:
			case DatFlagLyingCorpse:
			case DatFlagAnimateAlways:
			case DatFlagFullGround:
			case DatFlagLook:
			case DatFlagWrappable:
			case DatFlagUnwrappable:
			case DatFlagTopEffect:
			case DatFlagFloorChange:
			case DatFlagNoMoveAnimation:
			case DatFlagChargeable:
				break;

			case DatFlagWritable:
			case DatFlagWritableOnce:
			case DatFlagCloth:
			case DatFlagLensHelp:
			case DatFlagUsable:
				file.skip(2);
				break;

			case DatFlagGround: {
				uint16_t speed = 0;
				file.getU16(speed);
				sType->ground_speed = speed;
				break;
			}

			case DatFlagLight: {
				uint16_t intensity = 0;
				uint16_t color = 0;
				file.getU16(intensity);
				file.getU16(color);
				sType->has_light = true;
				sType->light = SpriteLight { static_cast<uint8_t>(intensity), static_cast<uint8_t>(color) };
				break;
			}

			case DatFlagDisplacement: {
				uint16_t offset_x = 0;
				uint16_t offset_y = 0;
				file.getU16(offset_x);
				file.getU16(offset_y);
				sType->draw_offset = wxPoint(offset_x, offset_y);
				break;
			}

			case DatFlagElevation: {
				uint16_t draw_height = 0;
				file.getU16(draw_height);
				sType->draw_height = draw_height;
				break;
			}

			case DatFlagMinimapColor: {
				uint16_t minimap_color = 0;
				file.getU16(minimap_color);
				sType->minimap_color = minimap_color;
				break;
			}

			case DatFlagMarket: {
				file.skip(6);
				std::string marketName;
				file.getString(marketName);
				file.skip(4);
				break;
			}

			case DatFlagBones: {
				file.skip(16);
				break;
			}

			default: {
				error = wxString::Format(
					"Metadata: Unknown DAT flag %u for %s id %u (previous flag %u). Stream stopped to prevent desync.",
					flag,
					thingCategoryName(category),
					sType->id,
					prev_flag
				);
				return false;
			}
		}
	}

	error = wxString::Format(
		"Metadata: Flag stream did not terminate for %s id %u",
		thingCategoryName(category),
		sType->id
	);
	return false;
}

bool GraphicManager::loadSpriteData(const FileName &datafile, wxString &error, wxArrayString &warnings) {
	FileReadHandle fh(nstr(datafile.GetFullPath()));

	if (!fh.isOk()) {
		error = "Failed to open file for reading";
		return false;
	}

	#define safe_get(func, ...)                      \
		do {                                         \
			if (!fh.get##func(__VA_ARGS__)) {        \
				error = wxstr(fh.getErrorMessage()); \
				return false;                        \
			}                                        \
		} while (false)

	uint32_t sprSignature;
	safe_get(U32, sprSignature);
	if (sprSignature != rme_wire::SprSignature) {
		error = wxString::Format(
			"SPR signature mismatch for native 3.33: got 0x%08X, expected 0x%08X",
			sprSignature,
			rme_wire::SprSignature
		);
		return false;
	}

	uint32_t total_pics = 0;
	if (is_extended) {
		safe_get(U32, total_pics);
	} else {
		uint16_t u16 = 0;
		safe_get(U16, u16);
		total_pics = u16;
	}

	if (!g_settings.getInteger(Config::USE_MEMCACHED_SPRITES)) {
		spritefile = nstr(datafile.GetFullPath());
		sprite_file_handle = std::make_unique<FileReadHandle>(spritefile);
		if (!sprite_file_handle || !sprite_file_handle->isOk()) {
			error = "Failed to keep open classic sprite file: " + wxstr(spritefile);
			sprite_file_handle.reset();
			spritefile.clear();
			return false;
		}
		unloaded = false;
		return true;
	}

	std::vector<uint32_t> sprite_indexes;
	for (uint32_t i = 0; i < total_pics; ++i) {
		uint32_t index;
		safe_get(U32, index);
		sprite_indexes.push_back(index);
	}

	// Now read individual sprites
	int id = 1;
	for (std::vector<uint32_t>::iterator sprite_iter = sprite_indexes.begin(); sprite_iter != sprite_indexes.end(); ++sprite_iter, ++id) {
		uint32_t index = *sprite_iter + 3;
		fh.seek(index);
		uint16_t size;
		safe_get(U16, size);

		ImageMap::iterator it = image_space.find(id);
		if (it != image_space.end()) {
			GameSprite::NormalImage* spr = dynamic_cast<GameSprite::NormalImage*>(it->second);
			if (spr && size > 0) {
				if (spr->size > 0) {
					wxString ss;
					ss << "items.spr: Duplicate GameSprite id " << id;
					warnings.push_back(ss);
					fh.skip(size);
				} else {
					spr->id = id;
					spr->size = size;
					spr->m_cachedData = newd uint8_t[size];
					if (!fh.getRAW(spr->m_cachedData, size)) {
						error = wxstr(fh.getErrorMessage());
						return false;
					}
				}
			}
		} else {
			fh.skip(size);
		}
	}
	#undef safe_get
	unloaded = false;
	return true;
}

namespace {

uint8_t* decodeClassicSpriteRLE(const uint8_t* buffer, uint16_t bufferSize, bool useAlpha) {
	const int spriteDataSize = rme::SpritePixelsSize * 4;
	uint8_t* pixels = newd uint8_t[spriteDataSize];
	memset(pixels, 0, spriteDataSize);

	int writePos = 0;
	int read = 0;
	while (read + 4 <= static_cast<int>(bufferSize) && writePos < spriteDataSize) {
		const uint16_t transparentPixels = static_cast<uint16_t>(buffer[read] | (buffer[read + 1] << 8));
		const uint16_t coloredPixels = static_cast<uint16_t>(buffer[read + 2] | (buffer[read + 3] << 8));
		read += 4;

		writePos += transparentPixels * 4;
		if (writePos >= spriteDataSize) {
			break;
		}

		if (useAlpha) {
			const int bytes = coloredPixels * 4;
			const int available = static_cast<int>(bufferSize) - read;
			const int copyBytes = std::min(bytes, std::min(available, spriteDataSize - writePos));
			if (copyBytes > 0) {
				memcpy(pixels + writePos, buffer + read, copyBytes);
			}
			writePos += coloredPixels * 4;
			read += bytes;
		} else {
			for (int i = 0; i < coloredPixels && writePos + 3 < spriteDataSize; ++i) {
				if (read + 3 > static_cast<int>(bufferSize)) {
					break;
				}
				pixels[writePos + 0] = buffer[read++];
				pixels[writePos + 1] = buffer[read++];
				pixels[writePos + 2] = buffer[read++];
				pixels[writePos + 3] = 0xFF;
				writePos += 4;
			}
		}
	}
	return pixels;
}

} // namespace

bool GraphicManager::loadSpriteDump(uint8_t*&target, uint16_t &size, int sprite_id) {
	if (sprite_id == 0) {
		size = 0;
		target = nullptr;
		return true;
	}

	// Classic DAT/SPR path: on-demand read from .spr when spritefile is set.
	if (!spritefile.empty()) {
		if (g_settings.getInteger(Config::USE_MEMCACHED_SPRITES)) {
			return false;
		}

		if (!sprite_file_handle || !sprite_file_handle->isOk()) {
			sprite_file_handle = std::make_unique<FileReadHandle>(spritefile);
			if (!sprite_file_handle || !sprite_file_handle->isOk()) {
				return false;
			}
		}

		FileReadHandle &fh = *sprite_file_handle;
		unloaded = false;

		if (!fh.seek((is_extended ? 4 : 2) + sprite_id * sizeof(uint32_t))) {
			return false;
		}

		uint32_t to_seek = 0;
		if (fh.getU32(to_seek)) {
			if (to_seek == 0) {
				size = 0;
				target = nullptr;
				return true;
			}
			fh.seek(to_seek + 3);
			uint16_t sprite_size = 0;
			if (fh.getU16(sprite_size) && sprite_size > 0) {
				uint8_t* compressed = newd uint8_t[sprite_size];
				if (fh.getRAW(compressed, sprite_size)) {
					target = decodeClassicSpriteRLE(compressed, sprite_size, has_transparency);
					size = static_cast<uint16_t>(rme::SpritePixelsSize * 4);
					delete[] compressed;
					return target != nullptr;
				}
				delete[] compressed;
			}
		}
		return false;
	}

	return false;
}

bool GraphicManager::loadItemSpriteMetadata(const std::shared_ptr<ItemType> &t, wxString &error, wxArrayString &warnings) {
	GameSprite* sType = newd GameSprite();
	sType->id = t->id;
	sprite_space[t->id] = sType;
	setThingCount(ThingCategory::Item, std::max<uint16_t>(getThingCount(ThingCategory::Item), t->id));

	// Number of blendframes (some sprites consist of several merged sprites
	sType->layers = t->layers;
	sType->pattern_x = t->pattern_width;
	sType->pattern_y = t->pattern_height;
	sType->pattern_z = t->pattern_depth;

	// Length of animation
	sType->sprite_phase_size = t->m_animationPhases.size();
	has_frame_durations = t->m_animationPhases.size() > 0;

	if (sType->sprite_phase_size > 0) {
		sType->animator = newd Animator(sType->sprite_phase_size, static_cast<int>(t->start_frame), t->loop_count, t->async_animation);
		if (has_frame_durations) {
			int frameIndex = 0;
			for (const auto phase : t->m_animationPhases) {
				FrameDuration* frame_duration = sType->animator->getFrameDuration(frameIndex);
				frame_duration->setValues(phase.first, phase.second);
				frameIndex++;
			}
			sType->animator->reset();
		}
	}

	sType->numsprites = (int)sType->layers * (int)sType->pattern_x * (int)sType->pattern_y * sType->pattern_z * std::max<int>(1, sType->sprite_phase_size);

	// Read the sprite ids
	for (uint32_t i = 0; i < sType->numsprites; ++i) {
		uint32_t sprite_id = t->m_sprites[i];

		if (image_space[sprite_id] == nullptr) {
			GameSprite::NormalImage* img = newd GameSprite::NormalImage();
			img->id = sprite_id;
			image_space[sprite_id] = img;
		}
		sType->spriteList.push_back(static_cast<GameSprite::NormalImage*>(image_space[sprite_id]));
	}
	return true;
}

void GraphicManager::addSpriteToCleanup(GameSprite* spr) {
	cleanup_list.push_back(spr);
	// Clean if needed
	if (cleanup_list.size() > std::max<uint32_t>(100, g_settings.getInteger(Config::SOFTWARE_CLEAN_THRESHOLD))) {
		for (int i = 0; i < g_settings.getInteger(Config::SOFTWARE_CLEAN_SIZE) && static_cast<uint32_t>(i) < cleanup_list.size(); ++i) {
			cleanup_list.front()->unloadDC();
			cleanup_list.pop_front();
		}
	}
}

void GraphicManager::garbageCollection() {
	if (!g_settings.getInteger(Config::TEXTURE_MANAGEMENT)) {
		return;
	}

	auto now = std::chrono::steady_clock::now();
	if (now - lastclean <= std::chrono::seconds(g_settings.getInteger(Config::TEXTURE_CLEAN_PULSE))) {
		return;
	}

	// Per-sprite image GC only runs when threshold is exceeded
	if (loaded_textures > g_settings.getInteger(Config::TEXTURE_CLEAN_THRESHOLD)) {
		for (auto iit = image_space.begin(); iit != image_space.end(); ++iit) {
			iit->second->clean(now);
		}
	}

	lastclean = now;
}

EditorSprite::EditorSprite(wxBitmap* b16x16, wxBitmap* b32x32) {
	bm[SPRITE_SIZE_16x16] = b16x16;
	bm[SPRITE_SIZE_32x32] = b32x32;
}

EditorSprite::~EditorSprite() {
	unloadDC();
}

void EditorSprite::DrawTo(wxDC* dc, SpriteSize sz, int start_x, int start_y, int width, int height) {
	wxBitmap* sp = bm[sz];
	if (sp) {
		dc->DrawBitmap(*sp, start_x, start_y, true);
	}
}

void EditorSprite::unloadDC() {
	delete bm[SPRITE_SIZE_16x16];
	delete bm[SPRITE_SIZE_32x32];
	bm[SPRITE_SIZE_16x16] = nullptr;
	bm[SPRITE_SIZE_32x32] = nullptr;
}

GameSprite::GameSprite() :
	id(0),
	height(0),
	width(0),
	layers(0),
	pattern_x(0),
	pattern_y(0),
	pattern_z(0),
	sprite_phase_size(0),
	numsprites(0),
	animator(nullptr),
	draw_height(0),
	minimap_color(0) {
	m_wxMemoryDc[SPRITE_SIZE_16x16] = nullptr;
	m_wxMemoryDc[SPRITE_SIZE_32x32] = nullptr;
}

GameSprite::~GameSprite() {
	unloadDC();
	delete animator;
	animator = nullptr;
}

uint16_t GameSprite::getDrawHeight() const {
	return draw_height;
}

wxPoint GameSprite::getDrawOffset() {
	return draw_offset;
}

uint8_t GameSprite::getWidth() {
	return width > 0 ? width : 1;
}

uint8_t GameSprite::getHeight() {
	return height > 0 ? height : 1;
}

void GameSprite::unloadDC() {
	delete m_wxMemoryDc[SPRITE_SIZE_16x16];
	delete m_wxMemoryDc[SPRITE_SIZE_32x32];
	m_wxMemoryDc[SPRITE_SIZE_16x16] = nullptr;
	m_wxMemoryDc[SPRITE_SIZE_32x32] = nullptr;
}

uint8_t GameSprite::getMiniMapColor() const {
	return minimap_color;
}

int GameSprite::getIndex(int part_x, int part_y, int layer, int pattern_x, int pattern_y, int pattern_z, int frame) const {
	const int phase_count = std::max<int>(1, static_cast<int>(sprite_phase_size));
	const int tile_w = std::max(1, static_cast<int>(width));
	const int tile_h = std::max(1, static_cast<int>(height));
	const int layers_count = std::max(1, static_cast<int>(layers));
	const int pattern_count_x = std::max(1, static_cast<int>(this->pattern_x));
	const int pattern_count_y = std::max(1, static_cast<int>(this->pattern_y));
	const int pattern_count_z = std::max(1, static_cast<int>(this->pattern_z));
	// DAT spritelist order matches OTClient: w innermost, then h, layer, patterns, animation.
	return (((((((frame % phase_count) * pattern_count_z + pattern_z)
		* pattern_count_y + pattern_y)
		* pattern_count_x + pattern_x)
		* layers_count + layer)
		* tile_h + part_y)
		* tile_w + part_x);
}

namespace {

uint32_t resolveGameSpriteListIndex(const GameSprite* self, int part_x, int part_y, int layer, int count, int pattern_x, int pattern_y, int pattern_z, int frame) {
	const auto spriteCount = std::min<uint32_t>(self->numsprites, static_cast<uint32_t>(self->spriteList.size()));
	if (spriteCount == 0) {
		return 0;
	}

	const int tile_w = std::max(1, static_cast<int>(self->width));
	const int tile_h = std::max(1, static_cast<int>(self->height));
	uint32_t v;
	// 1x1 stackables/fluids use subtype as direct spritelist index when count >= 0
	if (count >= 0 && tile_w <= 1 && tile_h <= 1) {
		v = static_cast<uint32_t>(count);
	} else {
		v = static_cast<uint32_t>(self->getIndex(part_x, part_y, layer, pattern_x, pattern_y, pattern_z, frame));
	}

	if (v >= spriteCount) {
		if (spriteCount == 1) {
			v = 0;
		} else {
			v %= spriteCount;
		}
	}
	return v;
}

} // namespace

GLuint GameSprite::getHardwareID(int part_x, int part_y, int layer, int count, int pattern_x, int pattern_y, int pattern_z, int frame) {
	if (numsprites == 0 || spriteList.empty()) {
		return 0;
	}

	const uint32_t v = resolveGameSpriteListIndex(this, part_x, part_y, layer, count, pattern_x, pattern_y, pattern_z, frame);
	if (v >= spriteList.size() || !spriteList[v]) {
		return 0;
	}
	return spriteList[v]->getHardwareID();
}

SpriteUV GameSprite::getAtlasUVs(int part_x, int part_y, int layer, int count, int pattern_x, int pattern_y, int pattern_z, int frame) {
	if (numsprites == 0 || spriteList.empty()) {
		return { 0, 0, 1, 1 };
	}

	const uint32_t v = resolveGameSpriteListIndex(this, part_x, part_y, layer, count, pattern_x, pattern_y, pattern_z, frame);
	if (const auto* img = spriteList[v]; img) {
		return img->getAtlasUVs();
	}
	return { 0, 0, 1, 1 };
}

std::shared_ptr<GameSprite::OutfitImage> GameSprite::getOutfitImage(int spriteId, int spriteIndex, const Outfit &outfit) {
	if (layers > 1 && (uint32_t)spriteIndex >= numsprites) {
		if (numsprites == 1) {
			spriteIndex = 0;
		} else {
			spriteIndex %= numsprites;
		}
	}

	for (auto &img : instanced_templates) {
		if (img->m_spriteId == spriteId && img->m_spriteIndex == spriteIndex) {
			if (img->m_outfit.getColorHash() == outfit.getColorHash()) {
				return img;
			}
		}
	}

	auto img = std::make_shared<GameSprite::OutfitImage>(this, spriteIndex, spriteId, outfit);
	instanced_templates.push_back(img);
	return img;
}

wxMemoryDC* GameSprite::getDC(SpriteSize spriteSize) {
	ASSERT(spriteSize == SPRITE_SIZE_16x16 || spriteSize == SPRITE_SIZE_32x32);

	const int tile_w = std::max(1, static_cast<int>(width));
	const int tile_h = std::max(1, static_cast<int>(height));
	const int layers_count = std::max(1, static_cast<int>(layers));

	if (!m_wxMemoryDc[spriteSize]) {
		const int bgshade = g_settings.getInteger(Config::ICON_BACKGROUND);
		const int image_size = std::max(tile_w, tile_h) * rme::SpritePixels;
		wxImage image(image_size, image_size);
		image.Clear(static_cast<unsigned char>(bgshade));
		if (!image.HasAlpha()) {
			image.InitAlpha();
		}

		for (int l = 0; l < layers_count; ++l) {
			for (int w = 0; w < tile_w; ++w) {
				for (int h = 0; h < tile_h; ++h) {
					const int i = getIndex(w, h, l, 0, 0, 0, 0);
					if (i < 0 || static_cast<size_t>(i) >= spriteList.size() || !spriteList[i]) {
						continue;
					}
					uint8_t* data = spriteList[i]->getRGBAData();
					if (!data) {
						continue;
					}
					unsigned char rgb[rme::SpritePixelsSize * 3];
					for (int p = 0; p < rme::SpritePixelsSize; ++p) {
						const uint8_t* src = data + p * 4;
						if (src[3] == 0) {
							rgb[p * 3 + 0] = 0xFF;
							rgb[p * 3 + 1] = 0x00;
							rgb[p * 3 + 2] = 0xFF;
						} else {
							rgb[p * 3 + 0] = src[0];
							rgb[p * 3 + 1] = src[1];
							rgb[p * 3 + 2] = src[2];
						}
					}
					wxImage img(rme::SpritePixels, rme::SpritePixels, rgb, true);
					img.SetMaskColour(0xFF, 0x00, 0xFF);
					const int paste_x = (tile_w - w - 1) * rme::SpritePixels;
					const int paste_y = (tile_h - h - 1) * rme::SpritePixels;
					image.Paste(img, paste_x, paste_y);
				}
			}
		}

		if (spriteSize == SPRITE_SIZE_16x16 || image.GetWidth() > rme::SpritePixels || image.GetHeight() > rme::SpritePixels) {
			const int new_size = (spriteSize == SPRITE_SIZE_16x16) ? 16 : 32;
			image.Rescale(new_size, new_size);
		}

		wxBitmap bmp(image);
		m_wxMemoryDc[spriteSize] = newd wxMemoryDC(bmp);
		g_gui.gfx.addSpriteToCleanup(this);
	}

	return m_wxMemoryDc[spriteSize];
}

void GameSprite::DrawTo(wxDC* dcWindow, SpriteSize spriteSize, int start_x, int start_y, int sizeWidth, int sizeHeight) {
	if (sizeWidth == -1 || sizeHeight == -1) {
		if (spriteList.empty()) {
			return;
		}
		sizeWidth = (spriteSize == SPRITE_SIZE_16x16) ? 16 : rme::SpritePixels;
		sizeHeight = sizeWidth;
	}
	wxMemoryDC* sdc = getDC(spriteSize);
	if (sdc) {
		dcWindow->Blit(start_x, start_y, sizeWidth, sizeHeight, sdc, 0, 0, wxCOPY, true);
	} else {
		const wxBrush &b = dcWindow->GetBrush();
		dcWindow->SetBrush(*wxRED_BRUSH);
		dcWindow->DrawRectangle(start_x, start_y, sizeWidth, sizeHeight);
		dcWindow->SetBrush(b);
	}
}

GameSprite::Image::~Image() {
	unloadGLTexture(0);
}

void GameSprite::Image::createGLTexture(GLuint textureId) {
	// No-op: base class texture creation no longer used (subclasses override)
}

void GameSprite::Image::unloadGLTexture(GLuint textureId) {
	isGLLoaded = false;
	g_gui.gfx.loaded_textures -= 1;
	GLRenderer::invalidateTexture(textureId);
	glDeleteTextures(1, &textureId);
}

void GameSprite::Image::visit() {
	lastaccess = std::chrono::steady_clock::now();
}

void GameSprite::Image::clean(std::chrono::steady_clock::time_point now) {
	if (isGLLoaded && now - lastaccess > std::chrono::seconds(g_settings.getInteger(Config::TEXTURE_LONGEVITY))) {
		unloadGLTexture(0);
	}
}

void GameSprite::NormalImage::clean(std::chrono::steady_clock::time_point now) {
	Image::clean(now);
}

GameSprite::NormalImage::~NormalImage() {
	if (ownsCachedData) {
		delete[] m_cachedData;
	}
	m_cachedData = nullptr;
}

uint8_t* GameSprite::NormalImage::getRGBData() {
	return nullptr;
}

uint8_t* GameSprite::NormalImage::getRGBAData() {
	if (!m_cachedData) {
		if (!g_gui.gfx.loadSpriteDump(m_cachedData, size, id)) {
			spdlog::error("[GameSprite::NormalImage::getRGBAData] - Failed when parsing sprite id {}", id);
			return nullptr;
		}
		ownsCachedData = g_gui.gfx.usingClassicSprites() && m_cachedData != nullptr;
	}

	return m_cachedData;
}

GLuint GameSprite::NormalImage::getHardwareID() {
	if (!isGLLoaded) {
		createGLTexture(0);
	}
	visit();
	return glTextureId;
}

uint32_t GameSprite::getSpriteID(int part_x, int part_y, int layer, int count, int pattern_x, int pattern_y, int pattern_z, int frame) {
	if (numsprites == 0 || spriteList.empty()) {
		return 0;
	}

	const uint32_t v = resolveGameSpriteListIndex(this, part_x, part_y, layer, count, pattern_x, pattern_y, pattern_z, frame);
	if (v >= spriteList.size() || !spriteList[v]) {
		return 0;
	}
	return spriteList[v]->id;
}

void GameSprite::NormalImage::createGLTexture(GLuint) {
	ASSERT(!isGLLoaded);
	uint8_t* rgba = getRGBAData();
	if (!rgba) {
		return;
	}

	isGLLoaded = true;
	glTextureId = g_gui.gfx.getFreeTextureID();
	g_gui.gfx.loaded_textures += 1;

	glBindTexture(GL_TEXTURE_2D, glTextureId);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, rme::SpritePixels, rme::SpritePixels, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);

	atlasU0 = 0.f;
	atlasV0 = 0.f;
	atlasU1 = 1.f;
	atlasV1 = 1.f;
}

void GameSprite::NormalImage::unloadGLTexture(GLuint) {
	if (glTextureId != 0) {
		Image::unloadGLTexture(glTextureId);
		glTextureId = 0;
	}
}

GameSprite::EditorImage::EditorImage(const wxArtID &bitmapId) :
	NormalImage(),
	bitmapId(bitmapId) { }

GLuint GameSprite::EditorImage::getHardwareID() {
	if (!isGLLoaded) {
		createGLTexture(0);
	}
	visit();
	return glTextureId;
}

void GameSprite::EditorImage::createGLTexture(GLuint textureId) {
	ASSERT(!isGLLoaded);

	wxSize size(rme::SpritePixels, rme::SpritePixels);
	wxBitmap bitmap = wxArtProvider::GetBitmap(bitmapId, wxART_OTHER, size);

	wxNativePixelData data(bitmap);
	if (!data) {
		return;
	}

	const int imageSize = rme::SpritePixelsSize * 4;
	GLubyte* imageData = new GLubyte[imageSize];
	int write = 0;

	wxNativePixelData::Iterator it(data);
	it.Offset(data, 0, 0);

	for (size_t y = 0; y < rme::SpritePixels; ++y) {
		wxNativePixelData::Iterator row_start = it;

		for (size_t x = 0; x < rme::SpritePixels; ++x, it++) {
			uint8_t red = it.Red();
			uint8_t green = it.Green();
			uint8_t blue = it.Blue();
			bool transparent = red == 0xFF && green == 0x00 && blue == 0xFF;

			imageData[write + 0] = red;
			imageData[write + 1] = green;
			imageData[write + 2] = blue;
			imageData[write + 3] = transparent ? 0x00 : 0xFF;
			write += 4;
		}

		it = row_start;
		it.OffsetY(data, 1);
	}

	isGLLoaded = true;
	glTextureId = g_gui.gfx.getFreeTextureID();
	g_gui.gfx.loaded_textures += 1;

	glBindTexture(GL_TEXTURE_2D, glTextureId);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); // Nearest Filtering
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST); // Nearest Filtering
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, rme::SpritePixels, rme::SpritePixels, 0, GL_RGBA, GL_UNSIGNED_BYTE, imageData);
	delete[] imageData;
}

void GameSprite::EditorImage::unloadGLTexture(GLuint textureId) {
	Image::unloadGLTexture(glTextureId);
}

// OutfitImage
GameSprite::OutfitImage::OutfitImage(GameSprite* initParent, int initSpriteIndex, GLuint initSpriteId, const Outfit &initOutfit) :
	m_spriteId(initSpriteId),
	m_spriteIndex(initSpriteIndex),
	m_parent(initParent),
	m_outfit(initOutfit) { }

GameSprite::OutfitImage::~OutfitImage() {
	delete[] m_cachedOutfitData;
	m_cachedOutfitData = nullptr;
}

void GameSprite::OutfitImage::unloadGLTexture(GLuint) {
	if (m_textureId != 0) {
		isGLLoaded = false;
		m_isGLLoaded = false;
		g_gui.gfx.loaded_textures -= 1;
		GLRenderer::invalidateTexture(m_textureId);
		glDeleteTextures(1, &m_textureId);
		m_textureId = 0;
	}
}

void GameSprite::OutfitImage::colorizePixel(uint8_t color, uint8_t &red, uint8_t &green, uint8_t &blue) {
	uint8_t ro = (TemplateOutfitLookupTable[color] & 0xFF0000) >> 16; // rgb outfit
	uint8_t go = (TemplateOutfitLookupTable[color] & 0xFF00) >> 8;
	uint8_t bo = (TemplateOutfitLookupTable[color] & 0xFF);

	red = (uint8_t)(red * ((float)ro / 255.f));
	green = (uint8_t)(green * ((float)go / 255.f));
	blue = (uint8_t)(blue * ((float)bo / 255.f));
}

uint8_t* GameSprite::OutfitImage::getRGBAData() {
	if (m_cachedOutfitData) {
		return m_cachedOutfitData;
	}

	if (m_spriteIndex < 0 || static_cast<size_t>(m_spriteIndex) >= m_parent->spriteList.size() || !m_parent->spriteList[m_spriteIndex]) {
		return nullptr;
	}

	const int tile_w = std::max(1, static_cast<int>(m_parent->width));
	const int tile_h = std::max(1, static_cast<int>(m_parent->height));
	const int layerStride = tile_w * tile_h;

	uint8_t* baseRgba = m_parent->spriteList[m_spriteIndex]->getRGBAData();
	if (!baseRgba) {
		return nullptr;
	}

	const int totalSize = rme::SpritePixelsSize * 4;
	auto rgbadata = std::make_unique<uint8_t[]>(totalSize);
	std::memcpy(rgbadata.get(), baseRgba, totalSize);

	// Colorize only when a template layer exists (layers > 1) and category is a trainer outfit.
	if (m_parent->layers > 1 && usesTrainerOutfitColorization(m_outfit.lookCategory)) {
		const size_t templateIndex = static_cast<size_t>(m_spriteIndex) + static_cast<size_t>(layerStride);
		if (templateIndex < m_parent->spriteList.size() && m_parent->spriteList[templateIndex]) {
			uint8_t* templateRgba = m_parent->spriteList[templateIndex]->getRGBAData();
			if (templateRgba) {
				if (m_outfit.lookHead > (sizeof(TemplateOutfitLookupTable) / sizeof(TemplateOutfitLookupTable[0]))) {
					m_outfit.lookHead = 0;
				}
				if (m_outfit.lookBody > (sizeof(TemplateOutfitLookupTable) / sizeof(TemplateOutfitLookupTable[0]))) {
					m_outfit.lookBody = 0;
				}
				if (m_outfit.lookLegs > (sizeof(TemplateOutfitLookupTable) / sizeof(TemplateOutfitLookupTable[0]))) {
					m_outfit.lookLegs = 0;
				}
				if (m_outfit.lookFeet > (sizeof(TemplateOutfitLookupTable) / sizeof(TemplateOutfitLookupTable[0]))) {
					m_outfit.lookFeet = 0;
				}

				for (int p = 0; p < rme::SpritePixelsSize; ++p) {
					const int index = p * 4;
					uint8_t &red = rgbadata[index + 0];
					uint8_t &green = rgbadata[index + 1];
					uint8_t &blue = rgbadata[index + 2];
					const uint8_t tred = templateRgba[index + 0];
					const uint8_t tgreen = templateRgba[index + 1];
					const uint8_t tblue = templateRgba[index + 2];

					if (tred && tgreen && !tblue) {
						colorizePixel(m_outfit.lookHead, red, green, blue);
					} else if (tred && !tgreen && !tblue) {
						colorizePixel(m_outfit.lookBody, red, green, blue);
					} else if (!tred && tgreen && !tblue) {
						colorizePixel(m_outfit.lookLegs, red, green, blue);
					} else if (!tred && !tgreen && tblue) {
						colorizePixel(m_outfit.lookFeet, red, green, blue);
					}
				}
			}
		}
	}

	m_cachedOutfitData = rgbadata.release();
	return m_cachedOutfitData;
}

GLuint GameSprite::OutfitImage::getHardwareID() {
	if (!m_isGLLoaded) {
		if (m_textureId == 0) {
			m_textureId = g_gui.gfx.getFreeTextureID();
		}
		createGLTexture(m_spriteId, m_textureId);
		if (!m_isGLLoaded) {
			return 0;
		}
	}

	return m_textureId;
}

void GameSprite::OutfitImage::createGLTexture(GLuint spriteId, GLuint textureId) {
	ASSERT(!m_isGLLoaded);

	uint8_t* rgba = getRGBAData();
	if (!rgba) {
		return;
	}

	m_isGLLoaded = true;
	g_gui.gfx.loaded_textures += 1;
	glBindTexture(GL_TEXTURE_2D, textureId > 0 ? textureId : spriteId);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, rme::SpritePixels, rme::SpritePixels, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
}

GameSprite* GameSprite::createFromBitmap(const wxArtID &bitmapId) {
	GameSprite::EditorImage* image = new GameSprite::EditorImage(bitmapId);

	GameSprite* sprite = new GameSprite();
	sprite->width = 1;
	sprite->height = 1;
	sprite->layers = 1;
	sprite->pattern_x = 1;
	sprite->pattern_y = 1;
	sprite->pattern_z = 1;
	sprite->sprite_phase_size = 1;
	sprite->numsprites = 1;
	sprite->spriteList.push_back(image);
	return sprite;
}

// ============================================================================
// Animator
// ============================================================================

Animator::Animator(int frame_count, int start_frame, int loop_count, bool async) :
	frame_count(frame_count),
	start_frame(start_frame),
	loop_count(loop_count),
	async(async),
	current_frame(0),
	current_loop(0),
	current_duration(0),
	total_duration(0),
	direction(ANIMATION_FORWARD),
	last_time(0),
	is_complete(false) {
	ASSERT(start_frame >= -1 && start_frame < frame_count);

	for (int i = 0; i < frame_count; i++) {
		durations.push_back(newd FrameDuration(ITEM_FRAME_DURATION, ITEM_FRAME_DURATION));
	}

	reset();
}

Animator::~Animator() {
	for (int i = 0; i < frame_count; i++) {
		delete durations[i];
		durations[i] = nullptr;
	}
	durations.clear();
}

int Animator::getStartFrame() const {
	if (start_frame > -1) {
		return start_frame;
	}
	return uniform_random(0, frame_count - 1);
}

FrameDuration* Animator::getFrameDuration(int frame) {
	ASSERT(frame >= 0 && frame < frame_count);
	return durations[frame];
}

int Animator::getFrame() {
	long time = g_gui.gfx.getElapsedTime();
	if (time != last_time && !is_complete) {
		long elapsed = time - last_time;
		if (elapsed >= current_duration) {
			int frame = 0;
			if (loop_count < 0) {
				frame = getPingPongFrame();
			} else {
				frame = getLoopFrame();
			}

			if (current_frame != frame) {
				int duration = getDuration(frame) - (elapsed - current_duration);
				if (duration < 0 && !async) {
					calculateSynchronous();
				} else {
					current_frame = frame;
					current_duration = std::max<int>(0, duration);
				}
			} else {
				is_complete = true;
			}
		} else {
			current_duration -= elapsed;
		}

		last_time = time;
	}
	return current_frame;
}

void Animator::setFrame(int frame) {
	ASSERT(frame == -1 || frame == 255 || frame == 254 || (frame >= 0 && frame < frame_count));

	if (current_frame == frame) {
		return;
	}

	if (async) {
		if (frame == 255) { // Async mode
			current_frame = 0;
		} else if (frame == 254) { // Random mode
			current_frame = uniform_random(0, frame_count - 1);
		} else if (frame >= 0 && frame < frame_count) {
			current_frame = frame;
		} else {
			current_frame = getStartFrame();
		}

		is_complete = false;
		last_time = g_gui.gfx.getElapsedTime();
		current_duration = getDuration(current_frame);
		current_loop = 0;
	} else {
		calculateSynchronous();
	}
}

void Animator::reset() {
	total_duration = 0;
	for (int i = 0; i < frame_count; i++) {
		total_duration += durations[i]->max;
	}

	is_complete = false;
	direction = ANIMATION_FORWARD;
	current_loop = 0;
	async = false;
	setFrame(-1);
}

int Animator::getDuration(int frame) const {
	ASSERT(frame >= 0 && frame < frame_count);
	return durations[frame]->getDuration();
}

int Animator::getPingPongFrame() {
	int count = direction == ANIMATION_FORWARD ? 1 : -1;
	int next_frame = current_frame + count;
	if (next_frame < 0 || next_frame >= frame_count) {
		direction = direction == ANIMATION_FORWARD ? ANIMATION_BACKWARD : ANIMATION_FORWARD;
		count *= -1;
	}
	return current_frame + count;
}

int Animator::getLoopFrame() {
	int next_phase = current_frame + 1;
	if (next_phase < frame_count) {
		return next_phase;
	}

	if (loop_count == 0) {
		return 0;
	}

	if (current_loop < (loop_count - 1)) {
		current_loop++;
		return 0;
	}
	return current_frame;
}

void Animator::calculateSynchronous() {
	long time = g_gui.gfx.getElapsedTime();
	if (time > 0 && total_duration > 0) {
		long elapsed = time % total_duration;
		int total_time = 0;
		for (int i = 0; i < frame_count; i++) {
			int duration = getDuration(i);
			if (elapsed >= total_time && elapsed < total_time + duration) {
				current_frame = i;
				current_duration = duration - (elapsed - total_time);
				break;
			}
			total_time += duration;
		}
		last_time = time;
	}
}
