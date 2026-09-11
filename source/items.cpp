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

#include "materials.h"
#include "gui.h"

#include "items.h"
#include "item.h"
#include "lua_parser.h"
#include "thing_category.h"

ItemDatabase g_items;

bool ItemType::isFloorChange() const noexcept {
	return floorChange
		|| floorChangeDown
		|| floorChangeNorth
		|| floorChangeSouth
		|| floorChangeEast
		|| floorChangeWest;
}

int ItemType::spriteSpaceKey() const {
	const uint16_t localId = clientID != 0 ? clientID : id;
	return thingSpriteSpaceKey(static_cast<ThingCategory>(datCategory), localId);
}

ItemDatabase::~ItemDatabase() {
	clear();
}

ItemType &ItemDatabase::operator[](uint16_t id) {
	return getItemType(id);
}

void ItemDatabase::clear() {
	for (size_t i = 0; i < items.size(); i++) {
		items[i].reset();
		items.set(i, nullptr);
	}
	reverseItemMap.clear();
}

// Native assets (OTB flags for wire OTB 3.59).
bool ItemDatabase::loadGroupByOtbVersion(const std::shared_ptr<ItemType> &item, wxArrayString &warnings) const {
	switch (item->group) {
		case ITEM_GROUP_NONE:
		case ITEM_GROUP_GROUND:
		case ITEM_GROUP_SPLASH:
		case ITEM_GROUP_FLUID:
		case ITEM_GROUP_WEAPON:
		case ITEM_GROUP_AMMUNITION:
		case ITEM_GROUP_ARMOR:
		case ITEM_GROUP_WRITEABLE:
		case ITEM_GROUP_KEY:
			break;
		case ITEM_GROUP_DOOR:
			if (MajorVersion < 3) {
				item->type = ITEM_TYPE_DOOR;
			}
			break;
		case ITEM_GROUP_CONTAINER:
			item->type = ITEM_TYPE_CONTAINER;
			break;
		case ITEM_GROUP_RUNE:
			if (MajorVersion < 3) {
				item->client_chargeable = true;
			}
			break;
		case ITEM_GROUP_TELEPORT:
			if (MajorVersion < 3) {
				item->type = ITEM_TYPE_TELEPORT;
			}
			break;
		case ITEM_GROUP_MAGICFIELD:
			if (MajorVersion < 3) {
				item->type = ITEM_TYPE_MAGICFIELD;
			}
			break;
		default:
			warnings.push_back("Unknown item group declaration");
			break;
	}

	return true;
}

bool ItemDatabase::loadFlagsByOtbVersion(const std::shared_ptr<ItemType> &item, BinaryNode* itemNode) const {
	uint32_t flags;
	if (itemNode->getU32(flags)) {
		item->unpassable = ((flags & FLAG_UNPASSABLE) == FLAG_UNPASSABLE);
		item->blockMissiles = ((flags & FLAG_BLOCK_MISSILES) == FLAG_BLOCK_MISSILES);
		item->blockPathfinder = ((flags & FLAG_BLOCK_PATHFINDER) == FLAG_BLOCK_PATHFINDER);
		item->hasElevation = ((flags & FLAG_HAS_ELEVATION) == FLAG_HAS_ELEVATION);
		// t->useable = ((flags & FLAG_USEABLE) == FLAG_USEABLE);
		item->pickupable = ((flags & FLAG_PICKUPABLE) == FLAG_PICKUPABLE);
		item->moveable = ((flags & FLAG_MOVEABLE) == FLAG_MOVEABLE);
		item->stackable = ((flags & FLAG_STACKABLE) == FLAG_STACKABLE);
		item->floorChangeDown = ((flags & FLAG_FLOORCHANGEDOWN) == FLAG_FLOORCHANGEDOWN);
		item->floorChangeNorth = ((flags & FLAG_FLOORCHANGENORTH) == FLAG_FLOORCHANGENORTH);
		item->floorChangeEast = ((flags & FLAG_FLOORCHANGEEAST) == FLAG_FLOORCHANGEEAST);
		item->floorChangeSouth = ((flags & FLAG_FLOORCHANGESOUTH) == FLAG_FLOORCHANGESOUTH);
		item->floorChangeWest = ((flags & FLAG_FLOORCHANGEWEST) == FLAG_FLOORCHANGEWEST);
		item->floorChange = item->floorChangeDown || item->floorChangeNorth || item->floorChangeEast || item->floorChangeSouth || item->floorChangeWest;
		// Now this is confusing, just accept that the ALWAYSONTOP flag means it's always on bottom, got it?!
		item->alwaysOnBottom = ((flags & FLAG_ALWAYSONTOP) == FLAG_ALWAYSONTOP);
		item->isHangable = ((flags & FLAG_HANGABLE) == FLAG_HANGABLE);
		item->hookEast = ((flags & FLAG_HOOK_EAST) == FLAG_HOOK_EAST);
		item->hookSouth = ((flags & FLAG_HOOK_SOUTH) == FLAG_HOOK_SOUTH);
		item->allowDistRead = ((flags & FLAG_ALLOWDISTREAD) == FLAG_ALLOWDISTREAD);
		item->rotable = ((flags & FLAG_ROTABLE) == FLAG_ROTABLE);
		item->canReadText = ((flags & FLAG_READABLE) == FLAG_READABLE);
		if (MajorVersion == 3) {
			item->client_chargeable = ((flags & FLAG_CLIENTCHARGES) == FLAG_CLIENTCHARGES);
			item->ignoreLook = ((flags & FLAG_IGNORE_LOOK) == FLAG_IGNORE_LOOK);
		}
	}

	return true;
}

bool ItemDatabase::handleAttributes(const std::shared_ptr<ItemType> &item, uint8_t &attribute, uint16_t &datalen, BinaryNode* itemNode, wxString &error, wxArrayString &warnings) {
	switch (attribute) {
		case ITEM_ATTR_SERVERID: {
			if (datalen != sizeof(uint16_t)) {
				error = "items.otb: Unexpected data length of server id block (Should be 2 bytes)";
				return false;
			}
			if (!itemNode->getU16(item->id)) {
				warnings.push_back("Invalid item type property (2)");
			}

			if (maxItemId < item->id) {
				maxItemId = item->id;
			}
			break;
		}

		case ITEM_ATTR_CLIENTID: {
			if (datalen != sizeof(uint16_t)) {
				error = "items.otb: Unexpected data length of client id block (Should be 2 bytes)";
				return false;
			}

			if (!itemNode->getU16(item->clientID)) {
				warnings.push_back("Invalid item type property (2)");
			}
			break;
		}

		case ITEM_ATTR_DATCATEGORY: {
			if (datalen < sizeof(uint8_t)) {
				warnings.push_back("items.otb: Unexpected data length of datCategory block (Should be 1 byte)");
				itemNode->skip(datalen);
				break;
			}

			uint8_t category = 0;
			if (!itemNode->getU8(category)) {
				warnings.push_back("Invalid item type property (datCategory)");
				break;
			}
			if (datalen > 1) {
				itemNode->skip(datalen - 1);
			}
			if (category >= static_cast<uint8_t>(ThingCategory::Last) || !findCategory(category)) {
				warnings.push_back(wxString::Format("items.otb: Unknown datCategory %u for item %u, defaulting to Item", category, item->id));
				category = static_cast<uint8_t>(ThingCategory::Item);
			}
			item->datCategory = category;
			break;
		}

		case ITEM_ATTR_SPEED: {
			if (datalen != sizeof(uint16_t)) {
				error = "items.otb: Unexpected data length of speed block (Should be 2 bytes)";
				return false;
			}

			// t->speed = itemNode->getU16();
			if (!itemNode->skip(2)) { // Just skip two bytes, we don't need speed
				warnings.push_back("Invalid item type property (3)");
			}
			break;
		}

		case ITEM_ATTR_LIGHT2: {
			if (datalen != sizeof(lightBlock2)) {
				warnings.push_back(wxString::Format("items.otb: Unexpected data length of item light (2) block (Should be %d bytes)", sizeof(lightBlock2)));
				break;
			}

			if (!itemNode->skip(4)) { // Just skip two bytes, we don't need light
				warnings.push_back("Invalid item type property (4)");
			}

			// t->lightLevel = node->getU16();
			// t->lightColor = node->getU16();
			break;
		}

		case ITEM_ATTR_TOPORDER: {
			if (datalen != sizeof(uint8_t)) {
				warnings.push_back("items.otb: Unexpected data length of item toporder block (Should be 1 byte)");
				break;
			}

			uint8_t value = 0;
			if (!itemNode->getU8(value)) {
				warnings.push_back("Invalid item type property (5)");
			}

			item->alwaysOnTopOrder = value;
			break;
		}

		case ITEM_ATTR_NAME: {
			if (MajorVersion != 1) {
				break;
			}

			if (datalen >= 128) {
				warnings.push_back("items.otb: Unexpected data length of item name block (Should be 128 bytes)");
				break;
			}

			uint8_t name[128];
			memset(&name, 0, 128);

			if (!itemNode->getRAW(name, datalen)) {
				warnings.push_back("Invalid item type property (6)");
				break;
			}
			item->name = (char*)name;
			break;
		}

		case ITEM_ATTR_DESCR: {
			if (MajorVersion != 1) {
				break;
			}

			if (datalen >= 128) {
				warnings.push_back("items.otb: Unexpected data length of item descr block (Should be 128 bytes)");
				break;
			}

			uint8_t description[128];
			memset(&description, 0, 128);

			if (!itemNode->getRAW(description, datalen)) {
				warnings.push_back("Invalid item type property (7)");
				break;
			}

			item->description = (char*)description;
			break;
		}

		case ITEM_ATTR_MAXITEMS: {
			if (MajorVersion != 1) {
				break;
			}

			if (datalen != sizeof(unsigned short)) {
				warnings.push_back("items.otb: Unexpected data length of item volume block (Should be 2 bytes)");
				break;
			}

			if (!itemNode->getU16(item->volume)) {
				warnings.push_back("Invalid item type property (8)");
			}
			break;
		}

		case ITEM_ATTR_WEIGHT: {
			if (MajorVersion != 1) {
				break;
			}

			if (datalen != sizeof(double)) {
				warnings.push_back("items.otb: Unexpected data length of item weight block (Should be 8 bytes)");
				break;
			}

			uint8_t weight[sizeof(double)];
			if (!itemNode->getRAW(weight, sizeof(double))) {
				warnings.push_back("Invalid item type property (7)");
				break;
			}

			double actualWeight;
			memcpy(&actualWeight, weight, sizeof(actualWeight));

			item->weight = actualWeight;
			break;
		}

		case ITEM_ATTR_ROTATETO: {
			if (MajorVersion != 1) {
				break;
			}

			if (datalen != sizeof(unsigned short)) {
				warnings.push_back("items.otb: Unexpected data length of item rotateTo block (Should be 2 bytes)");
				break;
			}

			uint16_t rotate;
			if (!itemNode->getU16(rotate)) {
				warnings.push_back("Invalid item type property (8)");
				break;
			}

			item->rotateTo = rotate;
			break;
		}

		case ITEM_ATTR_WRITEABLE3: {
			if (MajorVersion != 1) {
				break;
			}

			if (datalen != sizeof(writeableBlock3)) {
				warnings.push_back("items.otb: Unexpected data length of item toporder block (Should be 1 byte)");
				break;
			}

			uint16_t readOnlyID;
			uint16_t maxTextLen;

			if (!itemNode->getU16(readOnlyID)) {
				warnings.push_back("Invalid item type property (9)");
				break;
			}

			if (!itemNode->getU16(maxTextLen)) {
				warnings.push_back("Invalid item type property (10)");
				break;
			}

			// t->readOnlyId = wb3->readOnlyId;
			item->maxTextLen = maxTextLen;
			break;
		}

		default: {
			// skip unknown attributes
			itemNode->skip(datalen);
			// warnings.push_back("items.otb: Skipped unknown attribute");
			break;
		}
	}

	return true;
}

bool ItemDatabase::loadAttributesByOtbVersion(const std::shared_ptr<ItemType> &item, BinaryNode* itemNode, wxString &error, wxArrayString &warnings) {
	uint8_t attribute;
	while (itemNode->getU8(attribute)) {
		uint16_t datalen;
		if (!itemNode->getU16(datalen)) {
			warnings.push_back("Invalid item type property");
			break;
		}

		if (!handleAttributes(item, attribute, datalen, itemNode, error, warnings)) {
			return false;
		}
	}

	return true;
}

bool ItemDatabase::loadFromOtb(const FileName &datafile, wxString &error, wxArrayString &warnings) {
	auto filename = nstr((datafile.GetPath(wxPATH_GET_VOLUME | wxPATH_GET_SEPARATOR) + datafile.GetFullName()));
	DiskNodeFileReadHandle f(filename, StringVector(1, "OTBI"));

	if (!f.isOk()) {
		error = wxString::Format("Couldn't open file \"%s\":%s", filename, f.getErrorMessage());
		return false;
	}

	auto root = f.getRootNode();

	#define safe_get(node, func, ...)               \
		do {                                        \
			if (!node->get##func(__VA_ARGS__)) {    \
				error = wxstr(f.getErrorMessage()); \
				return false;                       \
			}                                       \
		} while (false)

	// Read root flags
	root->skip(1); // Type info
	// uint32_t flags =

	root->skip(4); // Unused?

	uint8_t attr;
	safe_get(root, U8, attr);
	if (attr == ROOT_ATTR_VERSION) {
		uint16_t datalen;
		if (!root->getU16(datalen) || datalen != 4 + 4 + 4 + 1 * 128) {
			error = "items.otb: Size of version header is invalid, updated .otb version?";
			return false;
		}
		safe_get(root, U32, MajorVersion); // items otb format file version
		safe_get(root, U32, MinorVersion); // client version
		safe_get(root, U32, BuildNumber); // revision
		std::string csd;
		csd.resize(128);

		if (!root->getRAW((uint8_t*)csd.data(), 128)) { // CSDVersion ??
			error = wxstr(f.getErrorMessage());
			return false;
		}
	} else {
		error = "Expected ROOT_ATTR_VERSION as first node of items.otb!";
	}

	if (MajorVersion != rme_wire::OtbMajor || MinorVersion != rme_wire::OtbMinor) {
		error = wxString::Format(
			"Unsupported items.otb for native 3.33 (got major %u / minor %u, expected %u / %u)",
			MajorVersion,
			MinorVersion,
			rme_wire::OtbMajor,
			rme_wire::OtbMinor
		);
		return false;
	}

	uint8_t group;
	for (auto itemNode = root->getChild(); itemNode != nullptr; itemNode = itemNode->advance()) {
		if (!itemNode->getU8(group)) {
			// Invalid!
			warnings.push_back("Invalid item type encountered...");
			continue;
		}

		if (group == ITEM_GROUP_DEPRECATED) {
			continue;
		}

		auto item = std::make_shared<ItemType>();
		item->group = static_cast<ItemGroup_t>(group);

		if (!loadGroupByOtbVersion(item, warnings)) {
			return false;
		}

		if (!loadFlagsByOtbVersion(item, itemNode)) {
			return false;
		}

		if (!loadAttributesByOtbVersion(item, itemNode, error, warnings)) {
			return false;
		}

		bindItemAppearance(item);

		if (items[item->id]) {
			warnings.push_back("items.otb: Duplicate items");
			unindexClientLookup(items[item->id]);
			items[item->id].reset();
		}
		items.set(item->id, item);
		indexClientLookup(item);
	}
	return true;
}

bool ItemDatabase::loadMetaItem(pugi::xml_node node) {
	if (const pugi::xml_attribute attribute = node.attribute("id")) {
		const uint16_t id = attribute.as_uint();
		if (id == 0 || items[id]) {
			return false;
		}

		auto item = std::make_shared<ItemType>();
		item->is_metaitem = true;
		item->id = id;
		items.set(id, item);
		return true;
	}
	return false;
}

bool ItemDatabase::loadFromLua(const FileName &identifier, wxString &error, wxArrayString &warnings) {
	const std::string content = LuaParser::readFileContent(nstr(identifier.GetFullPath()));
	if (content.empty()) {
		error = "Could not read items.lua";
		return false;
	}

	auto nextItemEntry = [&](size_t from) -> size_t {
		size_t best = std::string::npos;
		const char* markers[] = { "{ id =", "{id =", "{ fromId =", "{fromId =" };
		for (const char* marker : markers) {
			size_t found = content.find(marker, from);
			if (found != std::string::npos && (best == std::string::npos || found < best)) {
				best = found;
			}
		}
		return best;
	};

	size_t pos = 0;
	int named = 0;
	while (true) {
		const size_t entryPos = nextItemEntry(pos);
		if (entryPos == std::string::npos) {
			break;
		}
		size_t entryStart = 0;
		size_t entryEnd = 0;
		if (!LuaParser::findBalancedBrace(content, entryPos, entryStart, entryEnd)) {
			break;
		}
		std::string_view block(content.data() + entryStart, entryEnd - entryStart);
		int fromId = -1;
		int toId = -1;
		if (LuaParser::hasField(block, "id")) {
			fromId = toId = LuaParser::parseField(block, "id");
		} else if (LuaParser::hasField(block, "fromId")) {
			fromId = LuaParser::parseField(block, "fromId");
			toId = LuaParser::hasField(block, "toId") ? LuaParser::parseField(block, "toId") : fromId;
		}
		if (fromId > 0) {
			if (toId < fromId) {
				toId = fromId;
			}
			const std::string name = LuaParser::parseStringField(block, "name");
			std::string catName = LuaParser::parseStringField(block, "datCategory");
			if (catName.empty()) {
				catName = LuaParser::parseIdentifierField(block, "datCategory");
			}
			const CategoryDefinition* catDef = catName.empty() ? nullptr : findCategoryByName(catName);
			for (int sid = fromId; sid <= toId; ++sid) {
				if (auto type = getRawItemType(static_cast<uint16_t>(sid))) {
					if (!name.empty()) {
						type->name = name;
						++named;
					}
					if (catDef) {
						unindexClientLookup(type);
						type->datCategory = catDef->id;
						bindItemAppearance(type);
						indexClientLookup(type);
					}
				}
			}
		}
		pos = entryEnd;
	}

	if (named == 0) {
		warnings.push_back("items.lua contained no recognizable item names.");
	}
	return true;
}

ItemType &ItemDatabase::getItemType(uint16_t id) {
	if (id == 0 || id > maxItemId) {
		return dummy;
	}

	const auto type = items.ptr(id);
	if (type && *type) {
		return **type;
	}

	return dummy;
}

std::shared_ptr<ItemType> ItemDatabase::getRawItemType(uint16_t id) {
	if (id == 0 || id > maxItemId) {
		return nullptr;
	}
	return items[id];
}

std::shared_ptr<ItemType> ItemDatabase::getItemByClient(uint8_t datCategory, uint16_t clientId) {
	if (clientId == 0) {
		return nullptr;
	}
	const auto it = reverseItemMap.find(packClientKey(datCategory, clientId));
	if (it == reverseItemMap.end()) {
		return nullptr;
	}
	return getRawItemType(it->second);
}

void ItemDatabase::bindItemAppearance(const std::shared_ptr<ItemType> &item) {
	if (!item || item->clientID == 0) {
		return;
	}
	auto category = static_cast<ThingCategory>(item->datCategory);
	if (category == ThingCategory::Invalid || !findCategory(category)) {
		category = ThingCategory::Item;
		item->datCategory = static_cast<uint8_t>(category);
	}
	item->sprite = g_gui.gfx.getThingSprite(item->clientID, category);
}

void ItemDatabase::indexClientLookup(const std::shared_ptr<ItemType> &item) {
	if (!item || item->clientID == 0) {
		return;
	}
	reverseItemMap[packClientKey(item->datCategory, item->clientID)] = item->id;
}

void ItemDatabase::unindexClientLookup(const std::shared_ptr<ItemType> &item) {
	if (!item || item->clientID == 0) {
		return;
	}
	const uint32_t key = packClientKey(item->datCategory, item->clientID);
	const auto it = reverseItemMap.find(key);
	if (it != reverseItemMap.end() && it->second == item->id) {
		reverseItemMap.erase(it);
	}
}

bool ItemDatabase::isValidID(uint16_t id) const {
	if (id == 0 || id > maxItemId) {
		return false;
	}
	return items[id] != nullptr;
}
