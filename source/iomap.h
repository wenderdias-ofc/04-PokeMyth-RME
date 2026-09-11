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

#ifndef RME_MAP_IO_H_
#define RME_MAP_IO_H_

#include "client_assets.h"

enum ImportType {
	IMPORT_DONT,
	IMPORT_MERGE,
	IMPORT_SMART_MERGE,
	IMPORT_INSERT,
};

class Map;

class IOMap {
protected:
	// Cap stored warnings so a single bad asset bind cannot freeze the UI by
	// allocating tens of millions of dialog strings (large map flood).
	static constexpr size_t kMaxStoredWarnings = 256;

	wxArrayString warnings;
	wxString errorstr;
	uint32_t suppressed_warning_count = 0;

	bool queryUser(const wxString &title, const wxString &format);
	void warning(const wxString format, ...);
	void error(const wxString format, ...);

public:
	IOMap() {
		version.otbm = MAP_OTBM_NATIVE;
	}
	virtual ~IOMap() { }

	MapVersion version;

	wxArrayString &getWarnings() {
		if (suppressed_warning_count > 0) {
			warnings.push_back(wxString::Format(
				"... and %u more map warning(s) were suppressed to keep the UI responsive.",
				suppressed_warning_count
			));
			suppressed_warning_count = 0;
		}
		return warnings;
	}
	wxString &getError() {
		return errorstr;
	}

	virtual bool loadMap(Map &map, const FileName &identifier) = 0;
	virtual bool saveMap(Map &map, const FileName &identifier) = 0;
};

class VirtualIOMap : public IOMap {
public:
	VirtualIOMap(MapVersion v) {
		version = v;
	}

	virtual bool loadMap(Map &map, const FileName &identifier) {
		return false;
	}
	virtual bool saveMap(Map &map, const FileName &identifier) {
		return false;
	}
};

#endif
