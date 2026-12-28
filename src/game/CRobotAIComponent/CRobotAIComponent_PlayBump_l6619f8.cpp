// CRobotAIComponent's unit (tools/tu_map.py unit 982): plays one of the two autrack "bumped" sounds at
// random, then spawns the bump effect (its path in the AI data) at the owner's position.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAutclastChargeAttack.h"
#include "game/UnkFxObjectVtable_ovb0041.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkModelManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2739.h"
#include "game/UnkXformNode.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

struct UnkFilteredMessage_b64a2;
using base::global::CFilePathStrId;

struct UnkRobotOwner_l6619f8 {
    u8 pad_0x0[0x44];
    f32 field_0x44;
    u8 pad_0x48[0xc];
    f32 field_0x54;
    u8 pad_0x58[0xc];
    f32 field_0x64;
};

struct UnkRobotAIData_l6619f8 {
    u8 pad_0x0[0x510];
    CFilePathStrId bump_fx;  // 0x510
};

struct UnkRobotAIComponent_l6619f8 {
    u8 pad_0x0[0x30];
    UnkRobotOwner_l6619f8* owner;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkRobotAIData_l6619f8* data;  // 0x146c8
};

// Statics of this TU that aren't reconstructed: padding that puts the descriptors at
// their original offsets in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x10];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 16 bytes of statics between the sound desc's guard and the desc
void refl_UnkStaticsUse_6619f8(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

// CLEANUP(steering): padding: the unit's unwritten 16 bytes of statics between the sound desc's guard and the desc
void fn_71006619f8(void* component, void*, UnkFilteredMessage_b64a2*) {
    UnkRobotAIComponent_l6619f8* self = static_cast<UnkRobotAIComponent_l6619f8*>(component);
    static CFilePathStrId s_bumped_1("actors/autrack/autrack_bumped_01.wav", true);
    static CFilePathStrId s_bumped_2("actors/autrack/autrack_bumped_02.wav", true);
    static UnkSoundDesc s_desc;
    s_desc.kind.field_0x0 = 0;
    s_desc.field_0x6d = true;
    s_desc.field_0x38 = 1.0f;
    s_desc.field_0x44 = 1.0f;
    s_desc.field_0x3c = 500.0f;
    s_desc.field_0x40 = 16000.0f;
    if (rand() & 1)
        s_desc.path = s_bumped_2;
    else
        s_desc.path = s_bumped_1;
    fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(self->owner), &s_desc, &base::global::CStrId::Empty(), false,
                  true, true);

    if (self->data->bump_fx.data == &g_file_path_pool->empty)
        return;
    UnkModelManager* manager = ModelManager();
    CFilePathStrId* fx_path = &self->data->bump_fx;
    UnkRobotOwner_l6619f8* owner = self->owner;
    base::math::Vector3 position(owner->field_0x44, owner->field_0x54, owner->field_0x64);
    base::math::Vector3 rotation(0.0f, 0.0f, 0.0f);
    base::math::Vector3 scale(1.0f, 1.0f, 1.0f);
    if (UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, fx_path, false, true)) {
        fx->vtable->set_position(fx, &position);
        fx->vtable->set_rotation(fx, &rotation);
        fx->vtable->set_scale(fx, &scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        fx->vtable->set_loop(fx, false);
        fx->vtable->set_speed(fx, 1.0f);
        fn_71011a9bb4(manager, fx);
    }
}
