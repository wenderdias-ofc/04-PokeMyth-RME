//////////////////////////////////////////////////////////////////////
// Runtime client version — native 3.33 only
//////////////////////////////////////////////////////////////////////

#include "main.h"

#include "client_version.h"
#include "gui.h"
#include "settings.h"
#include "thing_category.h"

std::vector<ClientVersion*> ClientVersion::versions;
ClientVersion* ClientVersion::latest = nullptr;

ClientVersion::ClientVersion(ClientVersionID id, std::string name, OTBVersion otb, MapVersionID otbm,
	uint32_t datSignature, uint32_t sprSignature, DatFormat datFormat) :
	id(id),
	name(std::move(name)),
	otb(otb),
	otbm(otbm),
	dat_signature(datSignature),
	spr_signature(sprSignature),
	dat_format(datFormat) {
}

DatFormat ClientVersion::getDatFormatForSignature(uint32_t signature) const {
	if (signature == rme_wire::DatSignatureLegacy) {
		return DAT_FORMAT_UNKNOWN;
	}
	if (signature == rme_wire::DatSignature || signature == dat_signature) {
		return DAT_FORMAT_333;
	}
	return DAT_FORMAT_UNKNOWN;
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

const std::vector<ClientVersion*> &ClientVersion::getAll() {
	return versions;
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
		MAP_OTBM_NATIVE,
		rme_wire::DatSignature,
		rme_wire::SprSignature,
		DAT_FORMAT_333
	);
	versions.push_back(latest);
}
