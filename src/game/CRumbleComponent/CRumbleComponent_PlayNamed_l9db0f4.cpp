// CRumbleComponent's unit (tools/tu_map.py): plays a named rumble from a rumble definition, building
// the rumble's parameters (its file, kind and tunables) and starting it with fn_71009da8f4.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/input/UnkRumbleDesc.h"
#include "game/CRumbleComponent.h"
#include "game/UnkHandle.h"
#include "game/UnkHandleTarget.h"
#include "game/UnkHyperBeamEffectHandle.h"
#include "game/UnkRumbleBlock_71009db0f4.h"
#include "game/UnkTU49.h"

using base::global::CStrId;

struct CRumbleComponent;
struct UnkHyperBeamEffectDesc;

// Plays the definition's rumble under `name`; the last flag is not passed on.
UnkHandle fn_71009db0f4(CRumbleComponent* self, void* a, void* name, bool b, bool c, bool d) {
    const UnkRumbleBlock_71009db0f4* def = static_cast<const UnkRumbleBlock_71009db0f4*>(a);
    UnkRumbleDesc desc;
    desc.path = def->field_0x20;
    desc.field_0x8 = 0;
    desc.kind = fn_7100071680(def->field_0x0);
    desc.offset = def->field_0x28;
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
