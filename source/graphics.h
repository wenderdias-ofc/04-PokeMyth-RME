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

#ifndef RME_GRAPHICS_H_
#define RME_GRAPHICS_H_

#include "outfit.h"
#include "common.h"
#include "enums.h"
#include "dat_format.h"
#include "filehandle.h"
#include "thing_category.h"

#include <wx/artprov.h>
#include <array>
#include <chrono>
#include <memory>

class ClientVersion;

enum SpriteSize {
	SPRITE_SIZE_16x16,
	// SPRITE_SIZE_24x24,
	SPRITE_SIZE_32x32,
	SPRITE_SIZE_64x64,
	SPRITE_SIZE_COUNT
};

enum AnimationDirection {
	ANIMATION_FORWARD = 0,
	ANIMATION_BACKWARD = 1
};

enum ItemAnimationDuration {
	ITEM_FRAME_DURATION = 500
};

class MapCanvas;
class GraphicManager;
class FileReadHandle;
class Animator;

struct SpriteLight {
	uint8_t intensity = 0;
	uint8_t color = 0;
};

struct SpriteUV {
	float u0;
	float v0;
	float u1;
	float v1;
};

class Sprite {
public:
	Sprite() { }
	virtual ~Sprite() { }

	virtual void DrawTo(wxDC* dc, SpriteSize sz, int start_x, int start_y, int width = -1, int height = -1) = 0;
	virtual void unloadDC() = 0;

private:
	Sprite(const Sprite &);
};

class EditorSprite : public Sprite {
public:
	EditorSprite(wxBitmap* b16x16, wxBitmap* b32x32);
	virtual ~EditorSprite();

	virtual void DrawTo(wxDC* dc, SpriteSize sz, int start_x, int start_y, int width = -1, int height = -1);
	virtual void unloadDC();

protected:
	wxBitmap* bm[SPRITE_SIZE_COUNT];
};

class GameSprite : public Sprite {
public:
	GameSprite();
	virtual ~GameSprite();

	// Classic DAT packing: (... patterns ... * layers + layer) * height + h) * width + w
	int getIndex(int part_x, int part_y, int layer, int pattern_x, int pattern_y, int pattern_z, int frame) const;
	// part_x/part_y = multi-tile slice indices; _count used for 1x1 stackables/fluids when >= 0
	GLuint getHardwareID(int part_x, int part_y, int layer, int count, int pattern_x, int pattern_y, int pattern_z, int frame);
	SpriteUV getAtlasUVs(int part_x, int part_y, int layer, int count, int pattern_x, int pattern_y, int pattern_z, int frame);
	uint32_t getSpriteID(int part_x, int part_y, int layer, int count, int pattern_x, int pattern_y, int pattern_z, int frame);

	virtual void DrawTo(wxDC* dc, SpriteSize sz, int start_x, int start_y, int width = -1, int height = -1);

	virtual void unloadDC();

	uint16_t getDrawHeight() const;
	wxPoint getDrawOffset();
	uint8_t getWidth();
	uint8_t getHeight();
	uint8_t getMiniMapColor() const;

	bool hasLight() const noexcept {
		return has_light;
	}
	const SpriteLight &getLight() const noexcept {
		return light;
	}

	static GameSprite* createFromBitmap(const wxArtID &bitmapId);

protected:
	class Image;
	class NormalImage;
	class OutfitImage;

	wxMemoryDC* getDC(SpriteSize spriteSize);

	class Image {
	public:
		Image() = default;
		virtual ~Image();

		bool isGLLoaded = false;
		std::chrono::steady_clock::time_point lastaccess {};

		void visit();
		virtual void clean(std::chrono::steady_clock::time_point now);

		virtual GLuint getHardwareID() = 0;
		virtual uint8_t* getRGBData() {
			return nullptr;
		}
		virtual uint8_t* getRGBAData() = 0;

	protected:
		virtual void createGLTexture(GLuint textureId);
		virtual void unloadGLTexture(GLuint textureId);
	};

	class NormalImage : public Image {
	public:
		NormalImage() = default;
		virtual ~NormalImage();

		uint32_t id = 0;
		GLuint glTextureId = 0; // used by EditorImage (which inherits from NormalImage)

		float atlasU0 = 0;
		float atlasV0 = 0;
		float atlasU1 = 1;
		float atlasV1 = 1;
		GLuint atlasTextureId = 0;

		uint16_t size = 0;
		uint8_t* m_cachedData = nullptr;
		bool ownsCachedData = false;

		void clean(std::chrono::steady_clock::time_point now) override;

		virtual GLuint getHardwareID();
		SpriteUV getAtlasUVs() const {
			return { atlasU0, atlasV0, atlasU1, atlasV1 };
		}
		uint8_t* getRGBData() override;
		virtual uint8_t* getRGBAData();

	protected:
		virtual void createGLTexture(GLuint textureId = 0);
		virtual void unloadGLTexture(GLuint textureId = 0);
	};

	class EditorImage : public NormalImage {
	public:
		EditorImage(const wxArtID &bitmapId);

		GLuint getHardwareID() override;

	protected:
		void createGLTexture(GLuint textureId) override;
		void unloadGLTexture(GLuint textureId) override;

	private:
		wxArtID bitmapId;
	};

	class OutfitImage : public Image {
	public:
		OutfitImage(GameSprite* initParent, int initSpriteIndex, GLuint initSpriteId, const Outfit &initOutfit);
		~OutfitImage();

		virtual GLuint getHardwareID();
		virtual uint8_t* getRGBAData();

		GLuint m_textureId = 0;
		GLuint m_spriteId = 0;
		GameSprite* m_parent = 0;
		int m_spriteIndex = 0;
		bool m_isGLLoaded = false;
		uint8_t* m_cachedOutfitData = nullptr;

		Outfit m_outfit;

		void colorizePixel(uint8_t color, uint8_t &r, uint8_t &b, uint8_t &g);
		uint8_t* getOutfitData(int spriteId);

		virtual void createGLTexture(GLuint, GLuint);
		virtual void unloadGLTexture(GLuint);
	};

	uint32_t id;
	wxMemoryDC* m_wxMemoryDc[SPRITE_SIZE_COUNT];

public:
	std::shared_ptr<GameSprite::OutfitImage> getOutfitImage(int spriteId, int spriteIndex, const Outfit &outfit);

	uint32_t getID() const {
		return id;
	}

	bool isDrawOffsetLoaded = false;

	// GameSprite info
	uint8_t height;
	uint8_t width;
	uint8_t layers;
	uint8_t pattern_x;
	uint8_t pattern_y;
	uint8_t pattern_z;
	uint8_t sprite_phase_size;
	uint32_t numsprites;

	Animator* animator;

	uint16_t ground_speed;
	uint16_t draw_height;
	wxPoint draw_offset;

	uint16_t minimap_color;

	bool has_light = false;
	SpriteLight light;

	std::vector<NormalImage*> spriteList;
	std::list<std::shared_ptr<GameSprite::OutfitImage>> instanced_templates; // Templates that use this sprite

	friend class GraphicManager;
};

extern GameSprite g_gameSprite;

struct FrameDuration {
	int min;
	int max;

	FrameDuration(int min, int max) :
		min(min), max(max) {
		ASSERT(min <= max);
	}

	int getDuration() const {
		if (min == max) {
			return min;
		}
		return uniform_random(min, max);
	};

	void setValues(int min, int max) {
		ASSERT(min <= max);
		this->min = min;
		this->max = max;
	}
};

class Animator {
public:
	Animator(int frames, int start_frame, int loop_count, bool async);
	~Animator();

	int getStartFrame() const;

	FrameDuration* getFrameDuration(int frame);

	int getFrame();
	void setFrame(int frame);

	void reset();

private:
	int getDuration(int frame) const;
	int getPingPongFrame();
	int getLoopFrame();
	void calculateSynchronous();

	int frame_count;
	int start_frame;
	int loop_count;
	bool async;
	std::vector<FrameDuration*> durations;
	int current_frame;
	int current_loop;
	int current_duration;
	int total_duration;
	AnimationDirection direction;
	long last_time;
	bool is_complete;
};

class GraphicManager {
public:
	GraphicManager();
	~GraphicManager();

	void clear();
	void cleanSoftwareSprites();

	Sprite* getSprite(int id);
	GameSprite* getCreatureSprite(int lookType, ThingCategory category = ThingCategory::Outfit);
	GameSprite* getThingSprite(uint16_t id, ThingCategory category);
	GameSprite* getEditorSprite(int id);
	// CPU-side decode of classic SPR pixels for cyclopedia/export (RGBA 32x32).
	// Caller owns returned buffer via unique_ptr; empty on failure.
	bool getSpriteRGBAImage(uint32_t spriteId, wxImage &outImage);

	// sprite_space index for a DAT local id (Item unpacked; other sections packed).
	int spriteSpaceKey(ThingCategory category, uint16_t localId) const;

	long getElapsedTime() const {
		return (animation_timer->TimeInMicro() / 1000).ToLong();
	}

	uint16_t getItemSpriteMinID() const noexcept {
		return 100;
	}
	uint16_t getItemSpriteMaxID() const;
	uint16_t getCreatureSpriteMaxID() const;

	// Get an unused texture id (this is acquired by simply increasing a value starting from 0x10000000)
	GLuint getFreeTextureID();

	// This is part of the binary
	bool loadEditorSprites();
	// Metadata should be loaded first
	// This fills the item / creature adress space
	bool loadOTFI(const FileName &filename, wxString &error, wxArrayString &warnings);
	bool loadSpriteMetadata(const FileName &datafile, wxString &error, wxArrayString &warnings);
	bool loadSpriteMetadataFlags(FileReadHandle &file, GameSprite* sType, wxString &error, wxArrayString &warnings, ThingCategory category = ThingCategory::Item);
	bool loadThingFrameGroups(FileReadHandle &file, GameSprite* sType, ThingCategory category, wxString &error, wxArrayString &warnings);
	bool loadSpriteData(const FileName &datafile, wxString &error, wxArrayString &warnings);

	bool loadItemSpriteMetadata(const std::shared_ptr<ItemType> &t, wxString &error, wxArrayString &warnings);

	uint16_t getThingCount(ThingCategory category) const;
	uint16_t getOutfitCount() const { return getThingCount(ThingCategory::Outfit); }
	uint16_t getNpcCount() const { return getThingCount(ThingCategory::Npc); }
	uint16_t getPokemonCount() const { return getThingCount(ThingCategory::Pokemon); }
	uint16_t getPokemonAddonCount() const { return getThingCount(ThingCategory::PokemonAddon); }
	uint16_t getPokemonAbilityCount() const { return getThingCount(ThingCategory::PokemonAbility); }
	uint16_t getEffectCount() const { return getThingCount(ThingCategory::VisualEffect); }
	uint16_t getMissileCount() const { return getThingCount(ThingCategory::Missile); }

	// Cleans old & unused textures according to config settings
	void garbageCollection();
	void addSpriteToCleanup(GameSprite* spr);

	wxFileName getMetadataFileName() const {
		return metadata_file;
	}
	wxFileName getSpritesFileName() const {
		return sprites_file;
	}
	bool usingClassicSprites() const {
		return !spritefile.empty();
	}
	bool hasSpriteTransparency() const {
		return has_transparency;
	}
	void setClientVersion(ClientVersion* version) {
		client_version = version;
	}

private:
	bool unloaded;
	// This is used if memcaching is NOT on
	std::string spritefile;
	// Persistent SPR handle for classic path (avoid fopen per sprite).
	std::unique_ptr<FileReadHandle> sprite_file_handle;
	bool loadSpriteDump(uint8_t*&target, uint16_t &size, int sprite_id);

	typedef std::map<int, Sprite*> SpriteMap;
	SpriteMap sprite_space;
	typedef std::map<int, GameSprite::Image*> ImageMap;
	ImageMap image_space;
	std::deque<GameSprite*> cleanup_list;

	std::array<uint16_t, static_cast<size_t>(ThingCategory::Last)> thing_counts {};
	// Local look ids keyed as (category * 1000000) + local_id for packed sections.
	// Item keeps sprite_space[clientId] for OTB binding; item-family leaves are packed.
	int packThingKey(ThingCategory category, uint16_t localId) const;
	void setThingCount(ThingCategory category, uint16_t count);
	bool otfi_found;
	bool is_extended;
	bool has_transparency;
	bool has_frame_durations;
	bool has_frame_groups;
	DatFormat dat_format = DAT_FORMAT_UNKNOWN;
	ClientVersion* client_version = nullptr;
	wxFileName metadata_file;
	wxFileName sprites_file;

	int loaded_textures;
	std::chrono::steady_clock::time_point lastclean;

	wxStopWatch* animation_timer;

	friend class GameSprite::Image;
	friend class GameSprite::NormalImage;
	friend class GameSprite::EditorImage;
	friend class GameSprite::OutfitImage;
};

#endif
