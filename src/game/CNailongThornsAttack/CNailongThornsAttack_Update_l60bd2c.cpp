// CNailongThornsAttack's unit: fn_710060b344 picks the thorn node to attack from; fn_710060bd2c is the attack's
// update, by state. The two share a file as in the original: the update's calls after the pick are tail calls only
// where the compiler sees that the pick does not keep its result's address.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>

#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CFrozenComponent.h"
#include "game/CNailongAIComponent.h"
#include "game/CNailongThornsAttack.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU365.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "game/logic/collision/UnkBvhTree.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game_s2/UnkSpitAttack.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

// What a hit's object holds: the bodies it belongs to.
struct UnkThornBodies_l60b344 {
    u8 pad_0x0[0x164];
    u32 count;
    alignas(8) u8 storage[8];  // 0x168, as many pointers as counted

    void* const* begin() const { return reinterpret_cast<void* const*>(storage); }
    void* const* end() const { return begin() + count; }
    bool Contains(void* body) const {
        if (count == 0)
            return false;
        return std::find(begin(), end(), body) != end();
    }
};

struct UnkThornHitObject_l60b344 {
    u8 pad_0x0[0x10];
    UnkThornBodies_l60b344* bodies;  // 0x10
};

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, two more vectors
// and flags.
struct UnkThornHit_l60b344 {
    base::UnkRefPtrMember object;
    base::UnkRefPtrMember field_0x8;
    s32 id;
    Vector3 point;
    Vector3 field_0x20;
    Vector3 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkThornHit_l60b344()
        : object{nullptr}, field_0x8{nullptr}, id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f),
          normal(0.0f, 0.0f, 0.0f), field_0x38(0), flags(0), field_0x40(0) {}

    UnkThornHitObject_l60b344* Object() const { return reinterpret_cast<UnkThornHitObject_l60b344*>(object.ptr); }
};
static_assert(sizeof(UnkThornHit_l60b344) == 0x48, "UnkThornHit_l60b344 layout");

// The sweep's callback object: the closest hit so far and the sweep's origin.
struct UnkThornSweep_l60b344 {
    void** vtable;
    UnkThornHit_l60b344 hit;
    bool found;  // 0x50
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkThornSweep_l60b344(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        found = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkThornSweep_l60b344() { vtable = g_unk_7101a20ed8 + 2; }
};

// A transform that only translates.
struct UnkThornPlace_l60b344 {
    f32 m[16];

    explicit UnkThornPlace_l60b344(const CVector3D& t) {
        for (int i = 0; i < 16; ++i)
            m[i] = 0.0f;
        m[15] = 1.0f;
        m[10] = 1.0f;
        m[5] = 1.0f;
        m[0] = 1.0f;
        f32 x = t.x, y = t.y, z = t.z;
        m[3] = x;
        m[7] = y;
        m[11] = z;
    }
};

// A circle collision shape built and destroyed in place.
struct UnkThornCircle_l60b344 {
    u8 data[0xb0];

    UnkThornCircle_l60b344() { fn_7100d61664(this); }
    ~UnkThornCircle_l60b344() { fn_7100d61750(reinterpret_cast<UnkLavaDropsShape_A2_b71*>(this)); }
    void SetRadius(f32 radius) { fn_7100d618f8(reinterpret_cast<UnkSphereShape_ovb0135*>(this), radius); }
};

// A thorn node: its id, its position relative to the owner and its direction on the plane.
struct UnkThornNode_l60b344 {
    CStrId id;
    CVector2D offset;  // 0x8
    CVector2D dir;     // 0x10
};

struct UnkThornAI_l60b344 : ReflectedObject {
    u8 pad_0x8[0x14699 - 0x8];
    bool has_aim_point;  // 0x14699
    u8 pad_0x1469a[0x2];
    CVector3D aim_point;  // 0x1469c
    u8 pad_0x146a8[0x14870 - 0x146a8];
    UnkThornNode_l60b344* nodes;  // 0x14870
    u32 node_count;               // 0x14878
    u8 pad_0x1487c[0x148c8 - 0x1487c];
    u32 mode;  // 0x148c8
};
static_assert(__builtin_offsetof(UnkThornAI_l60b344, nodes) == 0x14870, "UnkThornAI_l60b344 layout");
static_assert(__builtin_offsetof(UnkThornAI_l60b344, mode) == 0x148c8, "UnkThornAI_l60b344 layout");

struct UnkPlayerMovementCache;

struct UnkThornsActor_l60b344 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x200 - 0x94];
    UnkPlayerMovementCache* movement;  // 0x200
    u8 pad_0x208[0x240 - 0x208];
    UnkThornAI_l60b344* ai;  // 0x240
    u8 pad_0x248[0x2c8 - 0x248];
    void* frozen;  // 0x2c8

    CVector3D Position() const { return CVector3D{transform.m[0][3], transform.m[1][3], transform.m[2][3]}; }
};

// An id taken from another, which is left empty (a move constructor, which CStrId does not have).
struct UnkTakenId_l60b344 : base::global::StrIdBase {
    explicit UnkTakenId_l60b344(CStrId& id) : StrIdBase(id) { id.data = &g_string_pool->empty; }
    UnkTakenId_l60b344(const UnkTakenId_l60b344& other) = delete;
};
static inline UnkTakenId_l60b344 TakeId(CStrId& id) {
    return UnkTakenId_l60b344(id);
}

struct UnkThornsAttack_b68a4;
struct UnkThornsAttack_l60b344 {
    u8 pad_0x0[0x8];
    UnkThornsActor_l60b344* owner;  // 0x8

    UnkThornsActor_l60b344* Target() {
        return reinterpret_cast<UnkThornsActor_l60b344*>(fn_7100d7c990(reinterpret_cast<UnkActor*>(owner)));
    }
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
CStrId fn_710060b344(UnkThornsAttack_b68a4* attack) {
    UnkThornsAttack_l60b344* self = reinterpret_cast<UnkThornsAttack_l60b344*>(attack);
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    if (self->owner->frozen && fn_71007f9f20(self->owner->frozen))
        return g_empty_str_id;
    bool aiming = self->owner->ai && self->owner->ai->has_aim_point;
    bool paused = fn_7100df5740(g_unk_7101d47310);
    if (!aiming && paused)
        return g_empty_str_id;

    void* body = fn_71010d7a6c(self->Target()->movement);
    UnkThornAI_l60b344* ai_object = self->owner->ai;
    UnkThornAI_l60b344* ai =
        ai_object && fn_710009d50c(ai_object->refl_GetDynamicClass(), fn_710061f464()) ? ai_object : nullptr;
    UnkThornsActor_l60b344* target = self->Target();
    CVector3D place = self->owner->Position();
    CVector3D goal;
    if (aiming) {
        // The first component is copied as a word, as base::math::Vector3 copies: the original keeps its
        // address apart from the other two.
        reinterpret_cast<a_u32&>(goal.x) = reinterpret_cast<const a_u32&>(ai->aim_point.x);
        goal.y = ai->aim_point.y;
        goal.z = ai->aim_point.z;
    } else {
        goal = target->Position();
    }
    CVector3D way = base::math::Normalized(goal - place);

    f32 best_facing = 0.0f;
    CStrId best = g_empty_str_id;
    UnkThornNode_l60b344* end = ai->nodes + ai->node_count;
    for (UnkThornNode_l60b344* node = ai->nodes; node != end; ++node) {
        CVector2D dir = node->dir;
        base::math::Normalize(dir);
        f32 facing = base::math::Dot(way, CVector3D{dir.x, dir.y, 0.0f});
        if (facing < 0.8f)
            continue;
        if (aiming) {
            if (facing > best_facing) {
                best = node->id;
                best_facing = facing;
            }
            continue;
        }

        CVector2D start;
        {
            CVector2D from;
            {
                Vector3 position = self->owner->transform.GetTranslation();
                fn_710007b430(&from, reinterpret_cast<const CVector3D*>(&position));
            }
            if (!body)
                continue;
            start = from + node->offset;
        }
        f32 radius = ai->mode == 2 ? 20.0f : 10.0f;
        UnkThornCircle_l60b344 circle;
        circle.SetRadius(radius);
        CVector2D stop = dir * 2500.0f + start;
        CVector2D delta = stop - start;
        UnkThornPlace_l60b344 start_place(CVector3D{start.x, start.y, 0.0f});
        UnkThornSweep_l60b344 sweep(CVector3D{start.x, start.y, 0.0f});
        if (SweepShapeAgainstCollisionTree(tree, 0x80429, reinterpret_cast<UnkShape*>(&circle),
                                           reinterpret_cast<const UnkMtx44*>(&start_place),
                                           reinterpret_cast<const Vec2*>(&delta), &sweep, false) &&
            sweep.hit.Object()->bodies->Contains(body))
            return node->id;
    }
    if (aiming)
        return reinterpret_cast<CStrId (*)(CStrId&)>(TakeId)(best);
    return g_empty_str_id;
}

struct UnkNailongAI_b59a4;
struct UnkNailongColourAI_b67a4;
struct UnkThornsAttack_l60c720;

void fn_710060c720(UnkThornsAttack_l60c720* self);
void fn_7100620ca4(UnkNailongColourAI_b67a4* self, f32 value);

// The owner's AI when it is a CNailongAIComponent.
static inline UnkNailongAI_l60d518* NailongAI(UnkThornsAttack_l60d518* self) {
    auto* ai = static_cast<ReflectedObject*>(self->actor->field_0x240);
    return ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710061f464()) ? static_cast<UnkNailongAI_l60d518*>(ai)
                                                                          : nullptr;
}

static inline void SetProgress(UnkThornsAttack_l60d518* self, f32 progress) {
    fn_7100620ca4(reinterpret_cast<UnkNailongColourAI_b67a4*>(NailongAI(self)), progress);
}

static inline void ResetAI(UnkThornsAttack_l60d518* self) {
    fn_7100621020(reinterpret_cast<UnkNailongAI_b59a4*>(NailongAI(self)));
}

static inline void ShootNode(UnkThornsAttack_l60d518* self) {
    fn_710060c720(reinterpret_cast<UnkThornsAttack_l60c720*>(self));
}

// From `from` to `to` by t, held at `to` from 1 on.
static inline f32 Ease(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    f32 rest = (1.0f - t) * from;
    return to * t + rest;
}

// State 1 winds up and passes the progress to the owner's AI; 2 waits, then picks the next node or ends; 4 shoots
// from node to node, round after round, at an interval that shortens with the rounds.
void fn_710060bd2c(UnkThornsAttack_l60d518* self, f32 dt) {
    fn_71003609a8(reinterpret_cast<UnkSpitAttack*>(self), dt);
    UnkNailongAI_l60d518* ai = NailongAI(self);
    switch (self->state) {
    case 1:
        self->windup += dt;
        if (self->windup >= self->owner->windup_time) {
            fn_710060c1bc(self, 4);
            if (ai->field_0x148c8 != 2)
                SetProgress(self, 0.0f);
        } else {
            f32 progress = self->windup / self->owner->windup_time;
            SetProgress(self, progress);
        }
        break;
    case 2:
        self->wait += dt;
        if (self->wait >= self->owner->wait_time || !fn_710110c83c(ai) || fn_7100df5740(g_unk_7101d47310)) {
            ResetAI(self);
            fn_710060c1bc(self, 5);
        } else {
            self->id = fn_710060b344(reinterpret_cast<UnkThornsAttack_b68a4*>(self));
            if (!(CStrId::Empty() == self->id)) {
                if (ReflectedObject* object = static_cast<ReflectedObject*>(self->actor->field_0x240))
                    static_cast<UnkNailongAI_l60d518*>(object)->field_0x14699 = false;
                ResetAI(self);
                fn_710060c1bc(self, 3);
            }
        }
        break;
    case 4:
        if (ai->field_0x148c8 == 2 && self->owner->field_0x110 == 1) {
            self->step_time += dt;
            f32 interval = Ease(self->owner->slow_interval, self->owner->fast_interval,
                                static_cast<f32>(self->round) / static_cast<f32>(self->owner->rounds));
            if (self->step_time >= interval) {
                self->step_time = 0.0f;
                ShootNode(self);
                self->node = self->forward ? self->node + 1 : self->node - 1;
                if (self->forward) {
                    if (self->node >= static_cast<s32>(ai->nodes.count))
                        self->node = 0;
                } else {
                    if (self->node < 0)
                        self->node = ai->nodes.count - 1;
                }
                if (self->node == self->last_node) {
                    if (self->round == self->owner->rounds) {
                        ShootNode(self);
                        self->round = 1;
                        if (self->field_0x70) {
                            ResetAI(self);
                            fn_710060c1bc(self, 5);
                            SetProgress(self, 0.0f);
                        } else {
                            fn_710060c1bc(self, 2);
                            SetProgress(self, 0.0f);
                        }
                    } else {
                        ++self->round;
                    }
                }
            }
        }
        break;
    }
}
