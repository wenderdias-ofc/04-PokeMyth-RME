//////////////////////////////////////////////////////////////////////
// Asset path management (DAT/SPR root + settings persistence)
//////////////////////////////////////////////////////////////////////

#include "main.h"

#include "client_assets.h"

#include "settings.h"
#include "gui.h"

#include <nlohmann/json.hpp>

using json = nlohmann::json;

std::string ClientAssets::version_name = "Native 3.33";
wxString ClientAssets::data_path;
wxString ClientAssets::assets_path;
bool ClientAssets::loaded = false;

void ClientAssets::load() {
	try {
		auto dataDirs = g_settings.getString(Config::ASSETS_DATA_DIRS);
		if (!dataDirs.empty()) {
			json read_obj = json::parse(dataDirs);
			auto ver_obj = read_obj.at(0).get<json::object_t>();
			auto path = ver_obj.at("path").get<std::string>();
			setPath(wxstr(path));
		}
	} catch ([[maybe_unused]] const json::exception &e) {
		spdlog::info("Json exception with error code {}", e.what());
	}
}

void ClientAssets::save() {
	try {
		json vers_obj;

		json ver_obj;
		ver_obj["id"] = getVersionName();
		wxFileName fileName;
		fileName.Assign(getPath());
		ver_obj["path"] = fileName.GetFullPath().ToStdString();
		vers_obj.push_back(ver_obj);

		std::ostringstream out;
		out << vers_obj;
		g_settings.setString(Config::ASSETS_DATA_DIRS, out.str());
	} catch ([[maybe_unused]] const json::exception &e) {
		// pass
	}
}

FileName ClientAssets::getDataPath() {
	wxString basePath = g_gui.GetDataDirectory();
	if (!wxFileName(basePath).DirExists()) {
		basePath = g_gui.getFoundDataDirectory();
	}
	return basePath + data_path + FileName::GetPathSeparator();
}

FileName ClientAssets::getLocalPath() {
	return getDataPath();
}

wxString ClientAssets::getPath() {
	return assets_path;
}

std::string ClientAssets::getVersionName() {
	return version_name;
}
