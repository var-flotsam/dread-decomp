// CFreezeRoomComponent's unit (tools/tu_map.py unit 1537): the step while an actor is inside. Plays
// the room's enter sound unless it still plays, records whether the environment manager knows the
// room's environment, then runs the base step.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAtExit.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/sound/UnkSoundDesc.h"
#include "base/snd/SoundHandle.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

// Statics of this unit that are not written yet: the 16 bytes between the sound description's guard and
// the description.
namespace {
alignas(8) char unk_statics_0[0x10];
char unk_statics_anchor;
}  // namespace
void refl_UnkStaticsUse_7100a23b80(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}

struct UnkEntityWithSound;
base::snd::SoundHandle fn_7100d7c3b0(UnkEntityWithSound* self, const u32* params, bool a, bool b, bool c);
struct UnkDamageTrigger_b0119;
void fn_7100a45cf0(UnkDamageTrigger_b0119* self, void* arg);
void* fn_7100d8efc0(void* manager, const CStrId* name);

// The handle's view of the reference block.
struct UnkSoundRefView_la23b80 {
    void* sound;
    s64 serial;
};

static inline bool Playing_la23b80(const base::snd::SoundHandle& handle) {
    const UnkSoundRefView_la23b80* ref = reinterpret_cast<const UnkSoundRefView_la23b80*>(handle.ref);
    return ref && ref->serial == handle.serial && handle.serial != -1 && ref->sound;
}

// The environment manager, created on first use.
static inline void* EnvironmentManager_la23b80() {
    void* manager = g_unk_7101d47368;
    if (!manager) {
        manager = AllocateObject(0x4c8, 0x3f);
        fn_7100d8ced8(manager);
        g_unk_7101d47368 = manager;
    }
    return manager;
}

struct UnkFreezeRoom_la23b80 {
    u8 pad_0x0[0x30];
    UnkEntityWithSound* entity;  // 0x30
    u8 pad_0x38[0x9b8 - 0x38];
    s32 field_0x9b8;
    u8 pad_0x9bc[0xc20 - 0x9bc];
    CFilePathStrId enter_path;           // 0xc20
    base::snd::SoundHandle enter_sound;  // 0xc28
    CStrId environment;                  // 0xc38
    u8 pad_0xc40[0x8];
    bool has_environment;  // 0xc48
};
static_assert(__builtin_offsetof(UnkFreezeRoom_la23b80, has_environment) == 0xc48, "layout");

// CLEANUP(steering): padding: the unit's -1 limits and flag, which the original's unit initialiser sets, between the
// sound's guard and the sound
void fn_7100a23b80(UnkFreezeRoom_la23b80* self, void* actor, void* arg) {
    if (fn_7100df5c38(g_unk_7101d47310, actor) && self->field_0x9b8 == 0) {
        if (!Playing_la23b80(self->enter_sound)) {
            static UnkSoundDesc s_desc;
            s_desc.field_0x8.field_0x0 = 0;
            s_desc.name.ReleaseAndTake(CStrId("ThermalRoomEnter", true));
            s_desc.path = self->enter_path;
            s_desc.field_0x38 = 0.4f;
            self->enter_sound =
                fn_7100d7c3b0(self->entity, reinterpret_cast<const u32*>(&s_desc), false, true, true);
        }
        self->has_environment = self->environment.data != &g_string_pool->empty &&
                                fn_7100d8efc0(EnvironmentManager_la23b80(), &self->environment) != nullptr;
    }
    // The base step is passed the third argument too, which its definition does not read.
    using Step = void (*)(UnkDamageTrigger_b0119*, void*, void*);
    reinterpret_cast<Step>(&fn_7100a45cf0)(reinterpret_cast<UnkDamageTrigger_b0119*>(self), actor, arg);
}
