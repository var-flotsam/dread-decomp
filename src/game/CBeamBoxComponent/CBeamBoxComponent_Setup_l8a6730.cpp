// CBeamBoxComponent's unit (tools/tu_map.py unit 1355): the set-up. After the base's, it reads from the
// scenario's blackboard section whether the box was already placed (and where). Placed: it asks the
// animation for the named track (or puts the owner at the saved place), sets three timeline ids and
// marks the navigation item open. Otherwise it registers with the player's set, points along its path
// and marks the item closed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/UnkStrIdTable.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CBeamBoxComponent.h"
#include "game/CBlackboard.h"
#include "game/CLifeComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CScenario.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU372.h"
#include "game/UnkTUInit.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkVec3fOps.h"
#include "game/behaviortree/CGoToWallFronPathAction.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::Vector3;
using base::reflection::UnkReflTypeIdArg;

struct UnkWeakTarget;

bool fn_71008ac458(char* self, const base::UnkStrIdMember* key, void* out);

extern const u64 g_unk_710164af88;
extern const u64 g_unk_710164af90;
extern const u64 g_unk_710164af98;

struct UnkBeamBox_l8a733c;

struct UnkBeamBoxOwner_l8a6730 : UnkActor {
    u8 pad_0x380[0x30];
    bool field_0x3b0;  // the transform changed

    Vector3 GetPosition() const { return Vector3(field_0x44, field_0x54, field_0x64); }
    void SetPosition(const Vector3& pos) {
        field_0x44 = pos.x;
        field_0x54 = pos.y;
        field_0x64 = pos.z;
        field_0x3b0 = true;
    }
};

// A path node: its children by index and its position.
struct UnkBeamBoxPathNode_l8a6730 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const Vector3& vf_0x18();  // position
    virtual void vf_0x20();
    virtual s32 vf_0x28();                                   // child count
    virtual UnkBeamBoxPathNode_l8a6730* vf_0x30(s32 index);  // child
};

struct UnkBeamBoxPathHolder_l8a6730 {
    u8 pad_0x0[0x30];
    UnkBeamBoxPathNode_l8a6730 path;  // 0x30
};

struct UnkBeamBoxes_l8a6730 {
    u8 pad_0x0[0x198];
    base::DeferredSet<void> set;  // 0x198
};

struct UnkBeamBoxPlayer_l8a6730 {
    u8 pad_0x0[0x2a8];
    UnkBeamBoxes_l8a6730* boxes;  // 0x2a8
};

// A member of a set, which it leaves when it joins another.
struct UnkBeamBoxMember_l8a6730 {
    base::DeferredSet<void>* set;

    void Join(UnkBeamBoxes_l8a6730* boxes) {
        if (set) {
            fn_71004f3ea4(set, this);
            set = nullptr;
        }
        set = &boxes->set;
        fn_71004f3cf0(set, this);
    }
};

struct UnkBeamBox_l8a6730 {
    u8 pad_0x0[0x30];
    UnkBeamBoxOwner_l8a6730* owner;  // 0x30
    u8 pad_0x38[0x3c0 - 0x38];
    UnkStrIdTable properties;  // 0x3c0
    u8 pad_0x3e8[0x438 - 0x3e8];
    bool placed;  // 0x438
    Vector3 dir;  // 0x43c
    u8 pad_0x448[0x460 - 0x448];
    UnkBeamBoxMember_l8a6730 member;  // 0x460
    u8 pad_0x468[0x478 - 0x468];
    base::global::StrIdBase track;  // 0x478
};
static_assert(__builtin_offsetof(UnkBeamBox_l8a6730, placed) == 0x438, "layout");
static_assert(__builtin_offsetof(UnkBeamBox_l8a6730, member) == 0x460, "layout");
static_assert(__builtin_offsetof(UnkBeamBox_l8a6730, track) == 0x478, "layout");

// Reads the value under `name` in the blackboard section `section` names; whether it is there.
static inline bool ReadSectionValue(CBlackboard* blackboard, const CStrId& section, const void* name, void* out) {
    CBlackboard::CSection* s = fn_7101047270(blackboard, section);
    return s && fn_71008ac458(reinterpret_cast<char*>(s), static_cast<const base::UnkStrIdMember*>(name), out);
}

// Sets an id on a timeline, on every layer (`mask` takes their bits).
static inline void SetId_l8a6730(UnkTimelineComponent* timeline, const u64* id, UnkReflTypeIdArg& mask) {
    mask.id = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, id, &mask.id, false, -1.0f);
}

static inline UnkBeamBoxPlayer_l8a6730* Player_l8a6730() {
    return reinterpret_cast<UnkBeamBoxPlayer_l8a6730*>(fn_7100dec788(g_unk_7101d47310));
}

static inline void Normalize_l8a6730(Vector3& v) {
    const f32 scale = InvLengthEps(v);
    v.x *= scale;
    v.y *= scale;
    v.z *= scale;
}

void fn_71008a6730(UnkBeamBox_l8a6730* self) {
    fn_710115fe1c(reinterpret_cast<char*>(self));
    self->placed = false;
    CVector2D saved = {0.0f, 0.0f};
    UnkGameManager* manager = g_unk_7101d47310;
    if (manager->field_0x608) {
        CBlackboard* blackboard = &manager->field_0x968;
        CStrId section_id = fn_71011a2fbc(manager->field_0x608);
        u64 index = 0;
        u32 count = self->properties.count;
        if (count) {
            CStrId* keys = self->properties.keys;
            for (; index != count; ++index) {
                if (keys[index].data == g_unk_717272e168.name.data)
                    break;
            }
        }
        UnkStrIdTableValue* values = self->properties.values;
        self->placed = ReadSectionValue(blackboard, section_id, &values[index].id, &saved);
    }

    void* item = fn_71002b3b84(reinterpret_cast<UnkWeakTarget*>(self->owner));
    if (!self->placed) {
        if (Player_l8a6730() && Player_l8a6730()->boxes)
            self->member.Join(Player_l8a6730()->boxes);
        if (auto* holder = reinterpret_cast<UnkBeamBoxPathHolder_l8a6730*>(fn_7100382150(self->owner))) {
            UnkBeamBoxPathNode_l8a6730* path = &holder->path;
            if (path->vf_0x28()) {
                UnkBeamBoxPathNode_l8a6730* segment = path->vf_0x30(0);
                self->dir = segment->vf_0x30(1)->vf_0x18() - segment->vf_0x30(0)->vf_0x18();
                Normalize_l8a6730(self->dir);
                Vector3 position = self->owner->GetPosition();
                position.x = segment->vf_0x30(0)->vf_0x18().x;
                self->owner->SetPosition(position);
            }
        }
        if (item) {
            fn_71009c0f1c(item, 0x13ae275a1bcd6558);
            fn_71009c0974(item, false);
        }
    } else {
        UnkReflTypeIdArg timeline_mask;
        UnkReflTypeIdArg mode;
        UnkReflTypeIdArg mask;
        UnkBeamBoxOwner_l8a6730* owner = self->owner;
        void* animation = owner->field_0x220;
        const bool named = self->track.data != &g_string_pool->empty;
        if (named && animation) {
            const u64 track = self->track.data->Key();
            mode.id = 0;
            mask.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, track, 0xf4061ff25a2163d6, &mode,
                                                  &g_action_blend_time_default, &g_anim_time_ref_end, &mask);
        } else {
            owner->SetPosition(Vector3(saved.x, saved.y, 0.0f));
        }
        if (auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8)) {
            SetId_l8a6730(timeline, &g_unk_710164af88, timeline_mask);
            SetId_l8a6730(timeline, &g_unk_710164af90, timeline_mask);
            SetId_l8a6730(timeline, &g_unk_710164af98, timeline_mask);
        }
        fn_71008a6d40(reinterpret_cast<UnkBeamBox_l8a733c*>(self), false);
        if (item) {
            fn_71009c0f1c(item, 0xb15b31b835c17820);
            fn_71009c0974(item, true);
        }
    }
}
