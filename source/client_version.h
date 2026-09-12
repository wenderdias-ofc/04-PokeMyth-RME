//////////////////////////////////////////////////////////////////////
// Native client wire version (3.33 only — no multi-client list)
//////////////////////////////////////////////////////////////////////

#ifndef RME_CLIENT_VERSION_RUNTIME_H_
#define RME_CLIENT_VERSION_RUNTIME_H_

#include "client_assets.h"
#include "thing_category.h"

#include <string>
#include <vector>

enum ClientVersionID {
	CLIENT_VERSION_333 = rme_wire::ClientVersionId,
};

struct OTBVersion {
	int format_version = static_cast<int>(rme_wire::OtbMajor);
	int id = static_cast<int>(rme_wire::OtbMinor);
};

// Single fixed native client. Not a version marketplace.
class ClientVersion {
public:
	ClientVersion(ClientVersionID id, std::string name, OTBVersion otb, MapVersionID otbm);

	ClientVersionID getID() const {
		return id;
	}
	const std::string &getName() const {
		return name;
	}
	OTBVersion getOTBVersion() const {
		return otb;
	}
	MapVersionID getPreferredMapVersionID() const {
		return otbm;
	}

	static void loadVersions();
	static ClientVersion* get(ClientVersionID id);
	static ClientVersion* getLatest();
	static ClientVersion* fromSettings();

private:
	ClientVersionID id;
	std::string name;
	OTBVersion otb;
	MapVersionID otbm;

	static std::vector<ClientVersion*> versions;
	static ClientVersion* latest;
};

#endif
