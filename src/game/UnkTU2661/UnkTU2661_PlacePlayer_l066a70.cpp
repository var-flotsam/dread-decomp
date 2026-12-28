// Unit 2661 (tools/tu_map.py; CCutscene::CTunableCutscene by reflection): hands a cutscene entry's actor over to
// the game's own: it sets the target's animation going and moves the target to where the cutscene leaves the actor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkCollectionIter.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CActionInstance.h"
#include "game/CAnimationComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkFlags_7101176ea8.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMtx44_b46a2.h"
#include "game/UnkRecordLookup.h"
#include "game/UnkStrIdTriple.h"
#include "game/UnkTU1134.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineRun.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkCutsceneEntry_b0181;
struct UnkNamedTreeOwner;
struct UnkAnimTags_ovb0010;
struct UnkActionSet;

void fn_7100c89ac0(UnkStrIdTriple* self);
bool fn_7101177258(UnkAnimationComponent* self, void* id, u64 variant, u64 key, const u32& flags, const ActionBlendTime& time,
                   const AnimTimeRef& start, const u32& c);
void fn_71011785ec(UnkAnimTags_ovb0010* self, bool apply, bool flag);
base::global::CStrId fn_7101065450(UnkNamedTreeOwner* a, UnkNamedTreeOwner* b);
UnkTimelineRun_ovb0044 fn_7100c97868(UnkActionSet* self, u64 key);
void* fn_7100d785e4(void* self);  // the actor's "MOVEMENT" component
void* fn_7100d78878(void* self);  // the actor's navigation
extern const Vector3 g_unk_710164c378 __attribute__((visibility("hidden")));  // the axis an actor faces along

static const u64 kActionTrack = 0xf4061ff25a2163d6;

// What a track plays: an action, its variant and the frame it starts from.
struct UnkTrackAction_l066a70 {
    CStrId action;
    CStrId variant;
    f32 start;
};

// The pair of a track's name and action holds three ids, which one function releases.
template <>
inline void base::UnkIterValue<UnkTrackAction_l066a70, CStrId>::Reset() {
    if (state == 2) {
    } else if (state == 1) {
        fn_7100c89ac0(reinterpret_cast<UnkStrIdTriple*>(&value));
    } else {
        return;
    }
    state = 0;
}

// Values filed under names: two arrays of the same length.
template <class T>
struct UnkIdMap_l066a70 {
    T* values;
    CStrId* keys;
    u32 count;
    u8 pad_0x14[0x28 - 0x14];

    // Walks the arrays together.
    struct Iter : base::UnkIterValue<T, CStrId> {
        explicit Iter(const UnkIdMap_l066a70& map) { this->SetRef(map.keys, map.values); }
        bool AtEnd(const UnkIdMap_l066a70& map) const { return this->ref.index == map.keys + map.count; }
        void Next() {
            ++this->ref.index;
            ++this->ref.element;
        }
    };
};

struct UnkCutsceneActorDef_l066a70 {
    u8 pad_0x0[0x20];
    bool places_target;  // 0x20
    bool clears_tags;    // 0x21
    u8 pad_0x22[2];
    u32 tags;                          // 0x24
    UnkIdMap_l066a70<f32> properties;  // 0x28
    s64 node;                          // 0x50: the node's id, or -1
    CStrId action;                     // 0x58
    CStrId variant;                    // 0x60
    f32 start;                         // 0x68
    u8 pad_0x6c[4];
    UnkIdMap_l066a70<UnkTrackAction_l066a70> tracks;  // 0x70
};
static_assert(__builtin_offsetof(UnkCutsceneActorDef_l066a70, node) == 0x50, "layout");
static_assert(__builtin_offsetof(UnkCutsceneActorDef_l066a70, tracks) == 0x70, "layout");

struct UnkAnim_l066a70 {
    u8 pad_0x0[0x80];
    PropertyBag properties;  // 0x80
    u8 pad_0x108[0x2b8 - 0x108];
    CStrId default_action;  // 0x2b8
    u8 pad_0x2c0[0x4ba - 0x2c0];
    bool is_placing;  // 0x4ba
};
static_assert(__builtin_offsetof(UnkAnim_l066a70, default_action) == 0x2b8, "layout");

struct UnkMovement_l066a70 {
    void** vtable;

    void SetPosition(const Vector3& position) {
        reinterpret_cast<void (*)(UnkMovement_l066a70*, const Vector3&)>(vtable[0x1b0 / 8])(this, position);
    }
    void vf_0x1a0(bool flag, f32 value) {
        reinterpret_cast<void (*)(UnkMovement_l066a70*, bool, f32)>(vtable[0x1a0 / 8])(this, flag, value);
    }
    void vf_0x1e8(u32 value) {
        reinterpret_cast<void (*)(UnkMovement_l066a70*, u32)>(vtable[0x1e8 / 8])(this, value);
    }
    void vf_0x1f0(const Vector3& a, const Vector3& b, const f32& value) {
        reinterpret_cast<void (*)(UnkMovement_l066a70*, const Vector3&, const Vector3&, const f32&)>(vtable[0x1f0 / 8])(
            this, a, b, value);
    }
};

struct UnkActor_l066a70 {
    void** vtable;
    u8 pad_0x8[0x1f0 - 0x8];
    UnkMovement_l066a70* movement;  // 0x1f0
    u8 pad_0x1f8[0x220 - 0x1f8];
    UnkAnim_l066a70* animation;  // 0x220
    void* model;                 // 0x228

    void SetPosition(const Vector3& position, bool flag) {
        reinterpret_cast<void (*)(UnkActor_l066a70*, const Vector3&, bool)>(vtable[0xd0 / 8])(this, position, flag);
    }
    void SetAngles(const Vector3& angles, bool flag) {
        reinterpret_cast<void (*)(UnkActor_l066a70*, const Vector3&, bool)>(vtable[0xd8 / 8])(this, angles, flag);
    }
};

struct UnkCutsceneEntry_l066a70 {
    u8 pad_0x0[0x10];
    UnkCutsceneActorDef_l066a70* def;  // 0x10
    UnkActor_l066a70* source;          // 0x18: the cutscene's actor
    UnkActor_l066a70* target;          // 0x20: the game's
    u8 pad_0x28[2];
    bool is_done;  // 0x2a
};

// The request that turns an actor's navigation the way `dir` points.
struct UnkFaceQuery_l066a70 {
    void** vtable;
    CVector3D field_0x8;
    u8 field_0x14;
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
        field_0x8 = dir;
        field_0x14 = 1;
    }
};

static inline UnkAnimationComponent* AsComponent(UnkAnim_l066a70* anim) {
    return reinterpret_cast<UnkAnimationComponent*>(anim);
}

static inline bool SendAction(UnkAnim_l066a70* anim, u64 id, u64 variant, u64 track, UnkFlags_7101176ea8 flags,
                              const AnimTimeRef& start, UnkFlags_7101176ea8 layers) {
    return fn_7101177258(AsComponent(anim), reinterpret_cast<void*>(id), variant, track, flags.value,
                         g_action_blend_time_zero, start, layers.value);
}

static inline AnimTimeRef StartFrame(f32 frame) {
    return AnimTimeRef{static_cast<AnimTimeOrigin>(0), static_cast<AnimTimeUnit>(0), frame};
}

// The action the target goes on with: the definition's, or else the target's own.
static inline const CStrId& NextAction(const UnkCutsceneEntry_l066a70* self) {
    if (self->target && self->def->action.data == &g_string_pool->empty)
        return self->target->animation->default_action;
    return self->def->action;
}

static inline const CStrId& NextVariant(const UnkCutsceneActorDef_l066a70* def) {
    if (def->variant.data != &g_string_pool->empty)
        return def->variant;
    return GameManagerIdTable().field_0xd88;
}

static inline bool HasAction(const UnkIdMap_l066a70<UnkTrackAction_l066a70>::Iter& track) {
    const UnkTrackAction_l066a70* referred = track.ref.element;
    const UnkTrackAction_l066a70& element = track.state == 2 ? *referred : track.value.element;
    return element.action.data != &g_string_pool->empty;
}

static inline Matrix44 Identity() {
    Matrix44 m = {};
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    return m;
}

void fn_7101066a70(UnkCutsceneEntry_b0181* entry) {
    UnkCutsceneEntry_l066a70* self = reinterpret_cast<UnkCutsceneEntry_l066a70*>(entry);
    UnkActor_l066a70* target = self->target;
    UnkAnim_l066a70* anim = target ? target->animation : nullptr;
    UnkAnim_l066a70* source_anim = self->source->animation;
    void* source_model = self->source->model;
    void* target_model = target->model;
    if (!anim || !source_anim || !source_model || !target_model || !self->def->places_target) {
        self->is_done = true;
        return;
    }

    UnkActor_l066a70* player = reinterpret_cast<UnkActor_l066a70*>(fn_7100dec788(g_unk_7101d47310));
    if (self->def->clears_tags)
        fn_71011785ec(reinterpret_cast<UnkAnimTags_ovb0010*>(anim), true, false);
    alignas(8) u32 tags = self->def->tags;
    fn_7101178564(reinterpret_cast<UnkShakernautCtrl_b53*>(anim), reinterpret_cast<const UnkShakernautId_b53*>(&tags),
                  true, false);
    u64 node = self->def->node;
    if (node == static_cast<u64>(-1))
        node = fn_7101065450(static_cast<UnkNamedTreeOwner*>(source_model),
                             static_cast<UnkNamedTreeOwner*>(self->target->model))
                   .data->Key();

    // The frame the cutscene's action leaves the actor at.
    UnkTrack* track = CAnimationComponent_FindTrackByNameHash(source_anim, kActionTrack);
    f32 frame = static_cast<s32>(fn_710070d840(track));
    UnkTrackAction* action = fn_710070d500(track);
    if (action && !fn_7100c97930(reinterpret_cast<UnkTrackAction_1444*>(action), fn_7100cf3f28(), frame)) {
        UnkTimelineRun_ovb0044 run =
            fn_7100c97868(reinterpret_cast<UnkActionSet*>(action), reinterpret_cast<u64>(fn_7100cf3f28()));
        if (run.count)
            frame = reinterpret_cast<base::global::timeline::CTrack*>(run.first[run.count - 1])->end;
    }
    Matrix44 source_node = Identity();
    fn_7101179878(reinterpret_cast<UnkAnimActionSetsOwner*>(source_anim),
                  fn_710070d4e8(CAnimationComponent_FindTrackByNameHash(source_anim, kActionTrack)), 0, node,
                  frame, reinterpret_cast<UnkMtx44_b46a2*>(&source_node), 0);

    Matrix44 target_node = Identity();
    const CStrId& next = NextAction(self);
    if (fn_7101176e78(reinterpret_cast<UnkStruct_7101176ea8*>(anim), reinterpret_cast<void*>(next.data->Key()), nullptr)) {
        for (UnkIdMap_l066a70<f32>::Iter it(self->def->properties); !it.AtEnd(self->def->properties); it.Next()) {
            // Only a property the target already has is set.
            PropertyBag* bag = &anim->properties;
            RecordIter end{bag->records.end()};
            if (FindKeyRecord(RecordIter{bag->records.begin()}, end, it.Index().data->Key()) != end)
                fn_710033187c(bag, it.Index(), it.Element());
        }
        SendAction(anim, next.data->Key(), NextVariant(self->def).data->Key(), kActionTrack, 0x82,
                   StartFrame(self->def->start), base::global::timeline::AllLayers().bits);
        for (UnkIdMap_l066a70<UnkTrackAction_l066a70>::Iter it(self->def->tracks); !it.AtEnd(self->def->tracks);
             it.Next()) {
            if (HasAction(it))
                SendAction(anim, it.Element().action.data->Key(), it.Element().variant.data->Key(),
                           it.Index().data->Key(), 2, StartFrame(it.Element().start),
                           base::global::timeline::AllLayers().bits);
        }
        fn_7101176a88(reinterpret_cast<UnkActorTarget*>(anim), true);
        fn_71011735e8(static_cast<UnkEntity*>(target_model), &node, &target_node, 2);
    }

    // Where the target must stand for its node to be where the actor's is.
    Matrix44 place = fn_71000127c8(source_node, fn_7100078314(&target_node));
    Vector3 position(place.m[3], place.m[7], place.m[11]);
    Vector3 angles = fn_7100076acc(reinterpret_cast<const Transform*>(&place));
    Vector3 direction = Normalized(RotateVec3ByAngles(g_unk_710164c378, angles));
    angles = Vector3(0.0f, atan2f(direction.x, direction.z), 0.0f);
    angles = WrapAngles3ToPi(&angles);
    if (target == player) {
        // The player faces fully left or right.
        if (angles.y < -0.2f && angles.y > -3.13f)
            angles.y = -1.5708f;
        else if (angles.y > 0.2f && angles.y < 3.13f)
            angles.y = 1.5708f;
    }

    anim->is_placing = true;
    if (UnkMovement_l066a70* movement = self->target->movement) {
        movement->vf_0x1e8(0);
        movement->SetPosition(position);
        movement->vf_0x1f0(direction, direction, 0.0f);
    } else {
        self->target->SetPosition(position, true);
    }
    if (target == player)
        static_cast<UnkMovement_l066a70*>(fn_7100d785e4(self->target))->vf_0x1a0(true, 0.0f);
    anim->is_placing = false;
    self->target->SetAngles(angles, true);
    if (void* navigation = fn_7100d78878(self->target)) {
        UnkFaceQuery_l066a70 query;
        query.Set(reinterpret_cast<const CVector3D&>(direction));
        fn_71006f4b0c(navigation, &query, 0);
    }
    fn_7101176a88(reinterpret_cast<UnkActorTarget*>(anim), true);
    self->is_done = true;
}
