// CRumbleComponent's unit (tools/tu_map.py): plays a named rumble from a rumble definition, building
// the rumble's parameters (its file, kind and tunables) and starting it with fn_71009da8f4.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/input/UnkRumbleDesc.h"
#include "base/input/UnkRumblePathId.h"
#include "game/CRumbleComponent.h"
#include "game/UnkHandle.h"
#include "game/UnkHandleTarget.h"
#include "game/UnkHyperBeamEffectHandle.h"
#include "game/UnkRumbleOffset.h"
#include "game/UnkTU49.h"
#include "types.h"

using base::global::CStrId;

struct CRumbleComponent;
struct UnkHyperBeamEffectDesc;

// A rumble definition.
struct UnkRumbleDef_l9db0f4 {
    u32 kind;
    u8 pad_0x4[0x1c];
    UnkRumblePathId path;    // 0x20
    UnkRumbleOffset offset;  // 0x28
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    f32 field_0x40;
    f32 field_0x44;
    f32 field_0x48;
    f32 field_0x4c;
    f32 field_0x50;
    u8 pad_0x54[8];
    f32 field_0x5c;
    u8 pad_0x60[0xc];
    bool field_0x6c;
    bool field_0x6d;
};

// Plays the definition's rumble under `name`; the last flag is not passed on.
UnkHandle fn_71009db0f4(CRumbleComponent* self, void* a, void* name, bool b, bool c, bool d) {
    const UnkRumbleDef_l9db0f4* def = static_cast<const UnkRumbleDef_l9db0f4*>(a);
    UnkRumbleDesc desc;
    desc.path = def->path;
    desc.field_0x8 = 0;
    desc.kind = fn_7100071680(def->kind);
    desc.offset = def->offset;
    desc.field_0x20[0] = def->field_0x40;
    desc.field_0x20[1] = def->field_0x3c;
    desc.field_0x20[2] = def->field_0x5c > 0.0f ? def->field_0x5c : def->field_0x38;
    desc.field_0x20[3] = def->field_0x44;
    desc.field_0x30 = def->field_0x48 * 0.5f + 0.5f;
    desc.field_0x34 = def->field_0x4c;
    desc.field_0x38 = def->field_0x50;
    desc.field_0x3c = 1.0f;
    desc.field_0x40 = def->field_0x6d;
    desc.field_0x41 = def->field_0x6c;
    UnkHyperBeamEffectHandle handle =
        fn_71009da8f4(self, reinterpret_cast<const UnkHyperBeamEffectDesc*>(&desc),
                      static_cast<const CStrId*>(name), b, c, false);
    return reinterpret_cast<const UnkHandle&>(handle);
}
