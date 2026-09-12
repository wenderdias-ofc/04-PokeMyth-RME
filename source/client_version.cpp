//////////////////////////////////////////////////////////////////////
// Runtime client version — native 3.33 only
//////////////////////////////////////////////////////////////////////

#include "main.h"

#include "client_version.h"

std::vector<ClientVersion*> ClientVersion::versions;
ClientVersion* ClientVersion::latest = nullptr;

ClientVersion::ClientVersion(ClientVersionID id, std::string name, OTBVersion otb, MapVersionID otbm) :
	id(id),
	name(std::move(name)),
	otb(otb),
	otbm(otbm) {
}

ClientVersion* ClientVersion::get(ClientVersionID id) {
	for (ClientVersion* ver : versions) {
		if (ver->getID() == id) {
			return ver;
		}
	}
	return nullptr;
}

ClientVersion* ClientVersion::getLatest() {
	return latest;
}

ClientVersion* ClientVersion::fromSettings() {
	return latest ? latest : get(CLIENT_VERSION_333);
}

void ClientVersion::loadVersions() {
	for (ClientVersion* ver : versions) {
		delete ver;
	}
	versions.clear();
	latest = nullptr;

	latest = new ClientVersion(
		CLIENT_VERSION_333,
		"Native 3.33",
		OTBVersion { static_cast<int>(rme_wire::OtbMajor), static_cast<int>(rme_wire::OtbMinor) },
		MAP_OTBM_NATIVE
	);
	versions.push_back(latest);
}
