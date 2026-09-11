//////////////////////////////////////////////////////////////////////
// Classic DAT format (native 3.33 only)
//////////////////////////////////////////////////////////////////////

#ifndef RME_DAT_FORMAT_H_
#define RME_DAT_FORMAT_H_

enum DatFormat {
	DAT_FORMAT_UNKNOWN = 0,
	DAT_FORMAT_333, // Native 3.33 — 17 sections, U32 sprites, frame groups
};

enum DatFlag {
	DatFlagGround = 0,
	DatFlagGroundBorder = 1,
	DatFlagOnBottom = 2,
	DatFlagOnTop = 3,
	DatFlagContainer = 4,
	DatFlagStackable = 5,
	DatFlagForceUse = 6,
	DatFlagMultiUse = 7,
	DatFlagWritable = 8,
	DatFlagWritableOnce = 9,
	DatFlagFluidContainer = 10,
	DatFlagSplash = 11,
	DatFlagNotWalkable = 12,
	DatFlagNotMoveable = 13,
	DatFlagBlockProjectile = 14,
	DatFlagNotPathable = 15,
	DatFlagPickupable = 16,
	DatFlagHangable = 17,
	DatFlagHookSouth = 18,
	DatFlagHookEast = 19,
	DatFlagRotateable = 20,
	DatFlagLight = 21,
	DatFlagDontHide = 22,
	DatFlagTranslucent = 23,
	DatFlagDisplacement = 24,
	DatFlagElevation = 25,
	DatFlagLyingCorpse = 26,
	DatFlagAnimateAlways = 27,
	DatFlagMinimapColor = 28,
	DatFlagLensHelp = 29,
	DatFlagFullGround = 30,
	DatFlagLook = 31,
	DatFlagCloth = 32,
	// On wire, 33 is legacy market payload (handled as DatFlagMarketLegacy).
	// Canonical enums continue with Usable=34; Market is not a separate storage attr in RME.
	DatFlagMarket = 33,
	DatFlagUsable = 34,
	DatFlagWrappable = 35,
	DatFlagUnwrappable = 36,
	DatFlagTopEffect = 37,
	DatFlagBones = 38,
	DatFlagFloorChange = 252,
	DatFlagNoMoveAnimation = 253,
	DatFlagChargeable = 254,
	DatFlagLast = 255
};

#endif
