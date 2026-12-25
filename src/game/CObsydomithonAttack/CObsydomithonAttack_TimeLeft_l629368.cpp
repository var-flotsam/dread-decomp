// CObsydomithonAttack's unit (tools/tu_map.py): how long the attack still has to run, or -1 when the owner
// has no character class, track or current track name. Outside a CCharClassAttackTrack it adds up two
// action lengths and the tunable delays; in the two named states it uses the attack's own time (+0x58) or
// what is left of the delay on the track.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CCharClassObsydomithonAttack.h"
#include "game/CObsydomithonAttack.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1134.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::global::CStrId;

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726f8e00;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726f8e08;

UnkTrack* fn_7101177b68(void* handle, u64 key);

// The Obsydomithon tunable's value this file reads.
struct UnkObsydomithonTunable_l629368 {
    u8 pad_0x0[0x2c];
    f32 field_0x2c;
};

// What fn_7101177d2c finds: the track's name at +0x38.
struct UnkTrackEntry_l629368 {
    u8 pad_0x0[0x38];
    CStrId name;
};

// What fn_7101176d34 finds: an action's length at +0x28.
struct UnkActionEntry_l629368 {
    u8 pad_0x0[0x28];
    f32 length;
};

struct UnkObsydomithonAttack_l629368 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual const CStrId& vf_0xb0();
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x18];
    void* field_0x28;
    u8 pad_0x30[0x28];
    f32 time;  // 0x58
};

static const u64 kTrackKind = 0xf4061ff25a2163d6;
static const f32 kEpsilon = 0.001f;

inline bool HasName_l629368(const CStrId& id) {
    return id.data != &g_string_pool->empty;
}

inline const CStrId& CurrentTrackName_l629368(UnkAnimationComponent* animation) {
    auto* entry = static_cast<UnkTrackEntry_l629368*>(fn_7101177d2c(animation, kTrackKind));
    return entry ? entry->name : g_empty_str_id;
}

inline UnkActionEntry_l629368* FindAction_l629368(UnkAnimationComponent* animation, const CStrId& id) {
    return static_cast<UnkActionEntry_l629368*>(fn_7101176d34(reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                                                              reinterpret_cast<void*>(id.data->Key())));
}

inline UnkAnimationComponent* Animation_l629368(UnkActor* actor) {
    return actor ? static_cast<UnkAnimationComponent*>(actor->field_0x220) : nullptr;
}

inline f32 Length_l629368(const UnkActionEntry_l629368* action) {
    return action ? action->length : 0.0f;
}

inline void AddLength_l629368(f32& total, const UnkActionEntry_l629368* action) {
    if (action)
        total += action->length;
}

inline void AddPositive_l629368(f32& total, f32 time) {
    if (time > kEpsilon)
        total += time;
}

// The attack before it starts: its two actions and the delays after them.
inline f32 WholeLength_l629368(UnkObsydomithonAttack_l629368* self, UnkAnimationComponent* animation) {
    f32 total = 0.0f;
    const CStrId& id = self->vf_0xb0();
    if (HasName_l629368(id))
        total += Length_l629368(FindAction_l629368(animation, id));
    AddLength_l629368(total, FindAction_l629368(animation, g_unk_71726f8e00));
    AddPositive_l629368(total, reinterpret_cast<UnkObsydomithonTunable_l629368&>(g_tunable_char_class_obsydomithon_attack)
                           .field_0x2c);
    AddPositive_l629368(total, g_unk_7101a57428);
    return total;
}

f32 fn_7100629368(UnkObsydomithonAttack_b39* attack) {
    auto* self = reinterpret_cast<UnkObsydomithonAttack_l629368*>(attack);
    f32 result = -1.0f;
    UnkAnimationComponent* animation = Animation_l629368(self->owner);
    bool found = false;
    const CStrId* current = &g_empty_str_id;
    if (animation) {
        current = &CurrentTrackName_l629368(animation);
        found = true;
    }
    CStrId name = *current;

    if (found) {
        UnkTrack* track = fn_7101177b68(animation, kTrackKind);
        bool named = HasName_l629368(name);
        if (track && named && self->field_0x28) {
            if (fn_710117b348(animation, fn_7100ceda9c())) {
                if (fn_710117ae38(animation, 0x7640910a55220b1b, false)) {
                    result = 0.0f;
                    AddPositive_l629368(result, self->time);
                    AddPositive_l629368(result, g_unk_7101a57428);
                } else if (fn_710117ae38(animation, g_unk_71726f8e08.data->Key(), false)) {
                    result = 0.0f;
                    if (g_unk_7101a57428 > kEpsilon)
                        result = g_unk_7101a57428 - fn_710070d890(track);
                }
            } else {
                result = WholeLength_l629368(self, animation);
            }
        }
    }
    return result;
}
