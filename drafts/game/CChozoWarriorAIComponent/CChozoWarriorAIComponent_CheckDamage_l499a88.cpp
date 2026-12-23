// CChozoWarriorAIComponent's unit (tools/tu_map.py): the warrior's damage check. After the boss base's answer
// it handles shinespark hits (a timeline and a 2.5 s wait), impacts (the tweaked impact track's name) and
// glaive hits, which it may block with an animation. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CBossAIComponent.h"
#include "game/CChozoWarriorAIComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkChozoWarriorTuning.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2702.h"
#include "game/UnkTimelineCalls.h"
#include "reflected/CCharClassIgnoreDeathTrack.h"
#include "types.h"

extern u64 g_unk_71016499e8;  // the timeline id

// The tuning values, as far as this function reads them.
struct UnkChozoWarriorTuning_l499a88 {
    u8 pad_0x0[0x2c];
    f32 block_angle;  // 0x2c
    u8 pad_0x30[0x4];
    bool guard_enabled;  // 0x34
    u8 pad_0x35[0x3];
    f32 guard_time;  // 0x38
};

struct UnkChozoWarriorLife_l499a88 {
    u8 pad_0x0[0x54];
    f32 field_0x54;
};

struct UnkChozoWarriorOwner_l499a88 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1b8 - 0x78];
    UnkChozoWarriorLife_l499a88* life;  // 0x1b8
    u8 pad_0x1c0[0x220 - 0x1c0];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2e8 - 0x228];
    UnkTimelineComponent* timeline;  // 0x2e8
};
static_assert(__builtin_offsetof(UnkChozoWarriorOwner_l499a88, timeline) == 0x2e8, "layout");

struct UnkChozoWarriorHitObject_l499a88 {
    u8 pad_0x0[0x20];
    UnkChozoWarriorKind_b67a2* kind;  // 0x20
};

struct UnkChozoWarriorDamage_l499a88 {
    u8 pad_0x0[0x60];
    UnkChozoWarriorHitObject_l499a88* source;  // 0x60
    u8 pad_0x68[0x78 - 0x68];
    base::math::CVector3D direction;  // 0x78
    u8 pad_0x84[0xb4 - 0x84];
    u32 flags;  // 0xb4
};
static_assert(__builtin_offsetof(UnkChozoWarriorDamage_l499a88, flags) == 0xb4, "layout");

struct UnkChozoWarriorAI_l499a88 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkChozoWarriorOwner_l499a88* owner;  // 0x30
    u8 pad_0x38[0x14999 - 0x38];
    bool shield_up;  // 0x14999
    bool immune;     // 0x1499a
    u8 pad_0x1499b[0x149a0 - 0x1499b];
    bool facing;  // 0x149a0
    u8 pad_0x149a1[0x14b38 - 0x149a1];
    f32 guard_timer;    // 0x14b38
    bool waiting;       // 0x14b3c
    u64 impact_action;  // 0x14b40
    f32 timer;          // 0x14b48

    bool CanBlock(f32 angle) {
        return reinterpret_cast<bool (*)(UnkChozoWarriorAI_l499a88*, f32)>(vtable[0x838 / 8])(this, angle);
    }
};
static_assert(__builtin_offsetof(UnkChozoWarriorAI_l499a88, facing) == 0x149a0, "layout");
static_assert(__builtin_offsetof(UnkChozoWarriorAI_l499a88, timer) == 0x14b48, "layout");

// The forward axis of an owner (its transform's third column).
static inline base::math::Vector3 Forward(const UnkChozoWarriorOwner_l499a88* owner) {
    const base::math::Matrix44& m = fn_710002614c(&owner->transform);
    return base::math::Vector3(m.m[2], m.m[6], m.m[10]);
}

// True when a hit going in `direction` comes from the side the owner faces.
static inline bool IsFrontal(const UnkChozoWarriorOwner_l499a88* owner, const base::math::CVector3D& direction) {
    base::math::Vector3 forward = Forward(owner);
    return forward.x * direction.x + forward.y * direction.y + forward.z * direction.z < 0.0f;
}

u32 fn_7100499a88(UnkChozoWarriorAI_l499a88* self, UnkRequest* request) {
    UnkChozoWarriorDamage_l499a88* damage = reinterpret_cast<UnkChozoWarriorDamage_l499a88*>(request);
    const UnkChozoWarriorTuning_l499a88& tuning =
        reinterpret_cast<const UnkChozoWarriorTuning_l499a88&>(g_tunable_char_class_chozo_warrior_ai_component);

    u32 result = fn_71003adaf8(reinterpret_cast<UnkQuetzoaXAI_b58*>(self),
                               reinterpret_cast<UnkQuetzoaXMessage_b58*>(damage));
    if (result)
        return result;
    if (!fn_710110c83c(self))
        return 6;
    if (self->immune)
        return 2;

    if (damage->flags & 0x20) {
        if (UnkTimelineComponent* timeline = self->owner->timeline) {
            base::reflection::UnkReflTypeIdArg layers;
            layers.id = base::global::timeline::AllLayers().bits;
            fn_7100a2cb7c(timeline, &g_unk_71016499e8, &layers.id, false, -1.0f);
            self->timer = 2.5f;
        }
        return 0;
    }

    if (damage->flags & 0x8000) {
        UnkAnimationComponent* animation = self->owner->animation;
        UnkChozoWarriorLife_l499a88* life = self->owner->life;
        if (!animation || !life)
            return 0;
        if (fn_710117b348(animation, CCharClassIgnoreDeathTrack::refl_GetClass())) {
            fn_71008c1538(request, life->field_0x54);
            return 0;
        }
        self->waiting = true;
        self->impact_action = 0x9b214780df6c8f00;
        UnkTrackQuery query = {fn_7100c624f8(), nullptr, -1.0f};
        fn_710117b08c(animation, &query);
        if (UnkTrackRecord* record = static_cast<UnkTrackRecord*>(query.result)) {
            base::global::StringPoolEntry* action = record->sAction.data;
            if (action != &g_string_pool->empty)
                self->impact_action = action->Key();
        }
        return 0;
    }

    if (damage->source && damage->source->kind == g_unk_71726d1260) {
        if (!(damage->flags & 0x0800040c) || !self->CanBlock(tuning.block_angle))
            return 2;
        if (!(damage->flags & 4))
            self->facing = false;
        u32 blocked = 1;
        if (!self->shield_up || !tuning.guard_enabled)
            return blocked;
        // Only a hit against the way the warrior faces is answered.
        bool ready = self->guard_timer <= 0.0f;
        if (ready && IsFrontal(self->owner, damage->direction)) {
            if (UnkSendAction(self->owner->animation, 0x972422f600dd3f97, 0xf4061ff25a2163d6, 0,
                              base::global::timeline::AllLayers().bits))
                self->guard_timer = tuning.guard_time;
        }
        return 1;
    }
    return (damage->flags >> 17) & 2;
}
