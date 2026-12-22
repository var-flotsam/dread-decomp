// behaviortree::CVulkranChaseAction's unit (tools/tu_map.py unit 1082): starts the chase's action once the
// class can play all four of the set's animations, and turns the owner back if the side changed. Names and
// layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkManager_71726af468.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game/behaviortree/CVulkranChaseAction.h"
#include "game_s2/UnkParams.h"
#include "base/global/timeline/TLayers.h"
#include "game/UnkTU1730.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;
using base::math::CVector3D;

struct UnkAnimComponent_ovb0009;
struct UnkVulkranAnims_b65a4;
struct UnkVulkranAnim_b65a4;
struct UnkVulkranAnims_ovb0120;
struct UnkVulkranOwner_ovb0121;

bool fn_7101178394(UnkAnimComponent_ovb0009* self, u64 key, void* id, const u32* flags);
UnkVulkranAnim_b65a4** fn_71006dac28(UnkVulkranAnims_b65a4* anims);
UnkVulkranAnim_b65a4** fn_71006dac34(UnkVulkranAnims_b65a4* anims);
StringPoolEntry** fn_71006dac40(UnkVulkranAnims_ovb0120* anims);
StringPoolEntry** fn_71006dac4c(UnkVulkranAnims_ovb0120* anims);
bool fn_71006de9f8(void* list, UnkVulkranOwner_ovb0121* owner);

struct UnkVulkranAI_l6d78e0 {
    u8 pad_0x0[0x70];
    u32 count;  // 0x70
    u8 pad_0x74[0x20];
    u8 closed;  // 0x94
    u8 pad_0x95[0x14732 - 0x95];
    bool side;  // 0x14732

    bool HasNoneClosed() const {
        u32 n = count;
        bool open = closed == 0;
        return n == ((n != 0) & open);
    }
};

struct UnkVulkranMovement_l6d78e0 {
    u8 pad_0x0[0x70];
    CVector3D direction;  // 0x70
};

struct UnkVulkranChaseAction {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x10];
    UnkVulkranAI_l6d78e0* ai;  // 0x30
    void* anims;               // 0x38
    CStrId name;               // 0x40
    bool ready;                // 0x48
    bool side;                 // 0x49
    u8 pad_0x4a[2];
    u8 field_0x4c[0xd];
    bool started;  // 0x59
};

bool fn_71006d75dc(UnkVulkranChaseAction* self, void* out, bool* side);

// The block that turns the navigation object towards a direction (vtable g_unk_7101a24b58).
struct UnkVulkranTurnQuery_l6d78e0 {
    void** vtable;
    CVector3D direction;
    u8 has_direction;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    void Set(const CVector3D& dir) {
        vtable = g_unk_7101a24b58 + 2;
        field_0x1c = 0;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        direction = dir;
        has_direction = 1;
    }
};

template <class T>
struct UnkVulkranOpt_l6d78e0 {
    T value;
    bool has;
};

// The block sent to the effect sink (vtable g_unk_7101a24b80, kind 0).
struct UnkVulkranSinkParams_l6d78e0 {
    void** vtable;
    UnkVulkranOpt_l6d78e0<u32> field_0x8;
    UnkVulkranOpt_l6d78e0<f32> field_0x10;
    UnkVulkranOpt_l6d78e0<CVector3D> field_0x18;
    UnkVulkranOpt_l6d78e0<CVector3D> field_0x28;
    u32 kind;  // 0x38
};

static inline UnkManager_71726af468* Manager() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

// Whether the class's track would take the action `id` names.
static inline bool CanPlay(void* cls, u64 id, const u32* flags) {
    return fn_7101178394(static_cast<UnkAnimComponent_ovb0009*>(cls), 0xf4061ff25a2163d6,
                         reinterpret_cast<void*>(id), flags);
}

static inline const CStrId& AsId(StringPoolEntry** slot) { return *reinterpret_cast<CStrId*>(slot); }
static inline const CStrId& AsId(UnkVulkranAnim_b65a4** slot) { return *reinterpret_cast<CStrId*>(slot); }

bool fn_71006d78e0(UnkVulkranChaseAction* self) {
    if (self->started)
        return true;
    void* cls = self->owner->field_0x220;
    void* navigation = self->owner->field_0x298;
    void* movement = self->owner->field_0x218;
    if (!cls || !navigation || !movement || !self->ai || !self->anims)
        return false;

    const u64 first = AsId(fn_71006dac28(static_cast<UnkVulkranAnims_b65a4*>(self->anims))).data->Key();
    alignas(8) const u32 first_flags = 0;
    if (!CanPlay(cls, first, &first_flags))
        return true;
    const u64 second = AsId(fn_71006dac40(static_cast<UnkVulkranAnims_ovb0120*>(self->anims))).data->Key();
    alignas(8) const u32 second_flags = 0;
    if (!CanPlay(cls, second, &second_flags))
        return true;
    const u64 third = AsId(fn_71006dac34(static_cast<UnkVulkranAnims_b65a4*>(self->anims))).data->Key();
    alignas(8) const u32 third_flags = 0;
    if (!CanPlay(cls, third, &third_flags))
        return true;
    const u64 fourth = AsId(fn_71006dac4c(static_cast<UnkVulkranAnims_ovb0120*>(self->anims))).data->Key();
    alignas(8) const u32 fourth_flags = 0;
    if (!CanPlay(cls, fourth, &fourth_flags))
        return true;

    if (self->ai->HasNoneClosed())
        return true;
    if (fn_71010cc3a4(movement) == 4 || fn_71010cc3a4(movement) == 2 || fn_71010cab0c(movement))
        return true;

    self->ready = fn_71006d75dc(self, self->field_0x4c, &self->side);
    if (!self->ready)
        return true;

    const bool side = self->side;
    const bool current = self->ai->side;
    const bool listed = fn_71006de9f8(reinterpret_cast<char*>(Manager()) + 0x368,
                                      reinterpret_cast<UnkVulkranOwner_ovb0121*>(self->owner));
    if (listed)
        self->name = side != current ? AsId(fn_71006dac34(static_cast<UnkVulkranAnims_b65a4*>(self->anims)))
                                     : AsId(fn_71006dac28(static_cast<UnkVulkranAnims_b65a4*>(self->anims)));
    else
        self->name = side != current ? AsId(fn_71006dac4c(static_cast<UnkVulkranAnims_ovb0120*>(self->anims)))
                                     : AsId(fn_71006dac40(static_cast<UnkVulkranAnims_ovb0120*>(self->anims)));

    const u64 chosen = self->name.data->Key();
    alignas(8) const u32 chosen_flags = 0;
    if (!CanPlay(cls, chosen, &chosen_flags))
        return true;

    const u64 key = self->name.data->Key();
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    if (!CAnimationComponent_SendActionToTrack(cls, key, 0xf4061ff25a2163d6, &mode,
                                               &g_action_blend_time_default, &g_anim_time_ref_start, &mask))
        return false;
    self->started = true;

    if (side != current) {
        const CVector3D& direction = static_cast<UnkVulkranMovement_l6d78e0*>(movement)->direction;
        const CVector3D back = {-direction.x, -direction.y, -direction.z};
        UnkVulkranTurnQuery_l6d78e0 query;
        query.Set(back);
        fn_71006f4b0c(navigation, &query, 1);
        if (UnkEffectSink* sink = static_cast<UnkEffectSink*>(self->owner->field_0x218)) {
            UnkVulkranSinkParams_l6d78e0 params;
            params.vtable = g_unk_7101a24b80 + 2;
            params.field_0x8.has = false;
            params.field_0x10.has = false;
            params.kind = 0;
            __builtin_memset(&params.field_0x28, 0, 13);
            params.field_0x18.value = back;
            params.field_0x18.has = true;
            fn_71010c7e6c(sink, &params, 0);
        }
    }
    fn_7101178e08(static_cast<UnkActorTarget*>(cls), 6, false, false, -1.0f);
    fn_710117662c(static_cast<UnkActorTarget*>(cls), listed ? 0xb : 8, 0, false, false, -1.0f);
    return true;
}
