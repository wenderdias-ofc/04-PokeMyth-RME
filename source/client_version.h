//////////////////////////////////////////////////////////////////////
// Native client wire version (3.33 only — no multi-client list)
//////////////////////////////////////////////////////////////////////

#ifndef RME_CLIENT_VERSION_RUNTIME_H_
#define RME_CLIENT_VERSION_RUNTIME_H_

#include "client_assets.h"
#include "dat_format.h"
#include "thing_category.h"

#include <string>
#include <vector>

enum ClientVersionID {
	CLIENT_VERSION_NONE = 0,
	CLIENT_VERSION_333 = rme_wire::ClientVersionId,
};

struct OTBVersion {
	int format_version = static_cast<int>(rme_wire::OtbMajor);
	int id = static_cast<int>(rme_wire::OtbMinor);
};

// Single fixed native client. Not a version marketplace.
class ClientVersion {
public:
	ClientVersion(ClientVersionID id, std::string name, OTBVersion otb, MapVersionID otbm,
		uint32_t datSignature, uint32_t sprSignature, DatFormat datFormat);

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
	uint32_t getDatSignature() const {
		return dat_signature;
	}
	uint32_t getSprSignature() const {
		return spr_signature;
	}
	DatFormat getDatFormat() const {
		return dat_format;
	}
	DatFormat getDatFormatForSignature(uint32_t signature) const;

	static void loadVersions();
	static ClientVersion* get(ClientVersionID id);
	static ClientVersion* getLatest();
	static const std::vector<ClientVersion*> &getAll();
	static ClientVersion* fromSettings();

private:
	ClientVersionID id;
	std::string name;
	OTBVersion otb;
	MapVersionID otbm;
	uint32_t dat_signature;
	uint32_t spr_signature;
	DatFormat dat_format;

	static std::vector<ClientVersion*> versions;
	static ClientVersion* latest;
};

#endif
