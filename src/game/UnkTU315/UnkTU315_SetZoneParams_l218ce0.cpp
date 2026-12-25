// Render manager's unit (unit 315): resets the lighting/zone shader parameters (light color, guide lights,
// thermal groups, blackout, escape sequence) on the manager's scene object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkRenderManager.h"
#include "types.h"

using base::global::CStrId;

void fn_71001d6c50(void* scene, u32 flags);
bool fn_71001d6e00(void* scene, const u64* hash, const CStrId* name, const f32* value);

static inline void SetParam(const char* hashText, u32 hashLen, const char* name, f32 x, f32 y, f32 z, f32 w) {
    UnkRenderManager* manager = g_unk_7101d47300;
    u64 hash = StringCrc64(hashText, hashLen);
    CStrId id(name, true);
    f32 value[4] = {x, y, z, w};
    fn_71001d6e00(manager->field_0x258, &hash, &id, value);
}

void fn_7100218ce0() {
    fn_71001d6c50(g_unk_7101d47300->field_0x258, 0x10);
    SetParam("EMMY_ZONE_LGT", 13, "uGCTE_LightColorOverride", 1, 1, 1, 0);
    SetParam("GUIDE_LGT_00", 12, "uGCTE_Guide_Lgt_00", 0, 0, 0, 0);
    SetParam("OCC_DRAW", 8, g_empty_text, 0, 0, 0, 0);
    SetParam("ACTIVE_THERMAL_GROUPS_00", 24, "uGCTE_ActiveThermalPipeGroups00", 0, 0, 0, 0);
    SetParam("ACTIVE_THERMAL_GROUPS_01", 24, "uGCTE_ActiveThermalPipeGroups01", 0, 0, 0, 0);
    SetParam("MB_TUNNEL_LGT", 13, "uGCTE_MBTunnel_Lgt_00", 0, 0, 0, 0);
    SetParam("BLACKOUT_LEVEL", 14, "uGCTE_BlackOutLevel", 0, 0, 0, 0);
    SetParam("ESCAPESEQUENCE_LEVEL", 20, "uGCTE_EscapeSequenceLevel", 1, 0, 0, 0);
}
