//////////////////////////////////////////////////////////////////////
// Native asset path helpers (single OTBM header / client path)
//////////////////////////////////////////////////////////////////////

#ifndef RME_CLIENT_ASSETS_H_
#define RME_CLIENT_ASSETS_H_

#include "settings.h"
#include "thing_category.h"

// Disk OTBM node header version written and accepted by this editor (always 2).
enum MapVersionID : int32_t {
	MAP_OTBM_UNKNOWN = -1,
	MAP_OTBM_NATIVE = 2,
};

struct MapVersion {
	MapVersion() :
		otbm(MAP_OTBM_NATIVE) { }
	MapVersionID otbm;
};

class ClientAssets {
public:
	ClientAssets() = default;
	~ClientAssets() = default;

	ClientAssets(const ClientAssets &) = delete;
	ClientAssets &operator=(const ClientAssets &) = delete;

	static void load();
	static void save();

	static std::string getVersionName();

	static FileName getDataPath();
	static FileName getLocalPath();
	static wxString getPath();
	static void setPath(const wxString &newPath) {
		assets_path = newPath;
	}
	static void setLoaded(bool newLoaded) {
		loaded = newLoaded;
	}

	static bool isLoaded() {
		return loaded;
	}

private:
	static std::string version_name;

	static wxString assets_path;
	static wxString data_path;
	static bool loaded;
};

#endif
