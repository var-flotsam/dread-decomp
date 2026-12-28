// CMinimapManager::CTunableMinimapManager unit (tools/tu_map.py unit 2566): sets the flag at +0xd641b8,
// copies the tunable's values into the current and the other of the two view records (picked by the
// timer at +0xd63e40) and refreshes the minimap (fn_7100e8fb5c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CStrId;

struct UnkMinimapSetter_b0200;

struct UnkMinimapTunableView_leb2eac {
    u8 pad_0x0[0x294];
    u32 field_0x294;
    u32 field_0x298;
    u8 pad_0x29c[0xc];
    u32 field_0x2a8;
    u32 field_0x2ac;
    u32 field_0x2b0;
    u32 field_0x2b4;
    bool field_0x2b8;
};

struct UnkMinimapView_leb2eac {
    u8 pad_0x0[0x20];
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    bool field_0x34;
    u8 pad_0x35[0x3];
};

struct UnkMinimapManager_leb2eac {
    u8 pad_0x0[0x98];
    UnkMinimapView_leb2eac views[2];  // 0x98
    u8 pad_0x108[0xd63e40 - 0x108];
    u8 timer[0xd641b8 - 0xd63e40];  // 0xd63e40
    bool field_0xd641b8;
};
static_assert(__builtin_offsetof(UnkMinimapManager_leb2eac, timer) == 0xd63e40, "timer");
static_assert(__builtin_offsetof(UnkMinimapManager_leb2eac, field_0xd641b8) == 0xd641b8, "flag");

bool fn_7100eb2eac(UnkMinimapManager_leb2eac* self, const CStrId* id) {
    CStrId held(*id);
    self->field_0xd641b8 = true;
    UnkMinimapView_leb2eac* current = fn_710002fb70(self->timer) ? &self->views[1] : &self->views[0];
    UnkMinimapView_leb2eac* other = fn_710002fb70(self->timer) ? &self->views[0] : &self->views[1];
    const UnkMinimapTunableView_leb2eac& tunable =
        reinterpret_cast<const UnkMinimapTunableView_leb2eac&>(g_tunable_minimap_manager);
    current->field_0x20 = tunable.field_0x294;
    current->field_0x24 = tunable.field_0x298;
    current->field_0x34 = tunable.field_0x2b8;
    other->field_0x24 = tunable.field_0x2b0;
    other->field_0x28 = tunable.field_0x2a8;
    other->field_0x2c = tunable.field_0x2ac;
    other->field_0x30 = tunable.field_0x2b4;
    fn_7100e8fb5c(reinterpret_cast<UnkMinimapSetter_le8fb5c*>(self), true, true);
    return false;
}
