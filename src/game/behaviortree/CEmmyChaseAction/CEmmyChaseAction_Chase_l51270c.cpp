// CEmmyChaseAction's unit: one chase step: decides whether the E.M.M.I. may chase, runs the
// chase update, counts the time in its grab mode and, when the target's shape overlaps the box ahead of the
// E.M.M.I., starts the contact attack.
#include "base/math/Matrix44.h"
#include "base/UnkVtableList.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAIAttackComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CAttack.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU394.h"
#include "game/behaviortree/CEmmyChaseAction.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkCommanderPlayer_b67a2;
struct UnkEmmyAI_b57a3;
struct UnkScorpiusAI_b69a4;

const base::reflection::CClass* fn_7100c164e8();  // CCharClassEmmyIgnoreChaseModeReachableTrack::refl_GetClass
const base::reflection::CClass* fn_7100c317d8();  // CCharClassIgnoreLaunchEmmyGrabByDistanceTrack::refl_GetClass
bool fn_710054c504(UnkEmmyAI_b57a3* self, bool flag);

extern CStrId g_unk_71726de3f0;  // the name of the attack started on contact

// A list of nodes (link at +8) freed through the allocator.
struct UnkQueryNodeList_l51270c : base::UnkVtableList<void> {
    ~UnkQueryNodeList_l51270c() {
        vtable = g_unk_7101a21540 + 0x10;
        void* n = head;
        while (n) {
            void* next = *reinterpret_cast<void**>(static_cast<char*>(n) + 8);
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

// A counted reference released on destruction.
struct UnkQueryRef_l51270c {
    UnkRefObject* p;
    ~UnkQueryRef_l51270c() {
        if (p) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

// The query an attack check takes: built by fn_71002c6f80 from the actor and the parameters.
struct UnkAttackQuery_l51270c {
    UnkQueryRef_l51270c ref;
    u8 pad_0x8[0x20];
    UnkQueryNodeList_l51270c nodes;  // 0x28

    UnkAttackQuery_l51270c(UnkActor* actor, void* params) {
        fn_71002c6f80(reinterpret_cast<UnkAttackQuery_ovb0115*>(this), actor, params);
    }
};

struct UnkAttack_l51270c {
    void** vtable;

    bool Check(UnkAttackQuery_l51270c* query, u32 mode) {
        return reinterpret_cast<bool (*)(UnkAttack_l51270c*, UnkAttackQuery_l51270c*, u32)>(
            vtable[0x58 / 8])(this, query, mode);
    }
};

struct UnkChaseTuning_l51270c {
    u8 pad_0x0[0xdc];
    f32 reach;  // 0xdc
};

struct UnkCharClass_l51270c {
    void** vtable;

    const base::reflection::CType* GetClass() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkCharClass_l51270c*)>(vtable[0])(this);
    }
    UnkChaseTuning_l51270c* Tuning() {
        return reinterpret_cast<UnkChaseTuning_l51270c* (*)(UnkCharClass_l51270c*)>(vtable[0xd8 / 8])(this);
    }
};

struct UnkEmmyAI_l51270c {
    void** vtable;
    u8 pad_0x8[0x8];
    UnkCharClass_l51270c* char_class;  // 0x10
    u8 pad_0x18[0x1150];
    u8 attack_params[0x265b8];  // 0x1168
    bool busy;                  // 0x27720
    u8 pad_0x27721[0x27ab];
    s32 mode;  // 0x29ecc
    u8 pad_0x29ed0[0x20];
    s32 chase_state;  // 0x29ef0

    const base::reflection::CType* GetClass() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkEmmyAI_l51270c*)>(vtable[0])(this);
    }
    bool CanChase() { return reinterpret_cast<bool (*)(UnkEmmyAI_l51270c*)>(vtable[0x7f0 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkEmmyAI_l51270c, busy) == 0x27720, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l51270c, mode) == 0x29ecc, "layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l51270c, chase_state) == 0x29ef0, "layout");

struct UnkStateEntry_l51270c {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

struct UnkStateSlot_l51270c {
    u8 pad_0x0[0x10];
    UnkStateEntry_l51270c* entry;  // 0x10
};

struct UnkStateList_l51270c {
    UnkStateSlot_l51270c* first;  // 0x0
    u8 pad_0x8[0x20];
    void* active;  // 0x28
};

struct UnkStateOwner_l51270c {
    u8 pad_0x0[0xb0];
    UnkStateList_l51270c* states;  // 0xb0
};

struct UnkEmmyOwner_l51270c {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38 (a view: the translation sits inside it)
    u8 pad_0x78[0x1a8];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkEmmyAI_l51270c* ai;  // 0x240
    u8 pad_0x248[0x30];
    UnkCommanderPlayer_b67a2* attacks;  // 0x278
    u8 pad_0x280[0x18];
    UnkStateOwner_l51270c* field_0x298;  // 0x298
};
static_assert(__builtin_offsetof(UnkEmmyOwner_l51270c, ai) == 0x240, "layout");
static_assert(__builtin_offsetof(UnkEmmyOwner_l51270c, field_0x298) == 0x298, "layout");

struct UnkEmmyChaseAction_l51270c {
    u8 pad_0x0[0x18];
    UnkEmmyOwner_l51270c* owner;  // 0x18
    u8 pad_0x20[0x10];
    s32 state;  // 0x30
    u8 pad_0x34[0xc];
    f32 grab_time;  // 0x40
};

// The target's 2D bounds, refreshed on demand.
struct UnkBounds_l51270c {
    void** vtable;
    u8 pad_0x8[0x38];
    f32 min_x;  // 0x40
    f32 min_y;  // 0x44
    f32 max_x;  // 0x48
    f32 max_y;  // 0x4c
    u8 pad_0x50[0x10];
    bool dirty;  // 0x60

    void Refresh() { reinterpret_cast<void (*)(UnkBounds_l51270c*)>(vtable[0x98 / 8])(this); }
};

struct Box2_l51270c {
    f32 min_x, min_y, max_x, max_y;

    void Add(const CVector2D& p) {
        min_x = min_x < p.x ? min_x : p.x;
        min_y = min_y < p.y ? min_y : p.y;
        max_x = max_x > p.x ? max_x : p.x;
        max_y = max_y > p.y ? max_y : p.y;
    }
};

template <const base::reflection::CClass* (*Class)(), class T>
static inline bool IsA(T* obj) {
    return fn_710009d50c(obj->GetClass(), reinterpret_cast<const base::reflection::CType*>(Class()));
}

// The object as an E.M.M.I. AI, or null when it is not one.
static inline UnkEmmyAI_l51270c* AsEmmyAI(UnkEmmyAI_l51270c* obj) {
    return IsA<fn_710053b934>(obj) ? obj : nullptr;
}

static inline CVector3D MakeVector(f32 x, f32 y, f32 z) {
    return {x, y, z};
}

static inline UnkActor* AsActor(UnkEmmyOwner_l51270c* owner) {
    return reinterpret_cast<UnkActor*>(owner);
}

static inline Box2_l51270c PointBox(const CVector2D& p) {
    return Box2_l51270c{p.x, p.y, p.x, p.y};
}

// Whether the owner's navigation is in its state 5 with something active.
static inline bool HasActiveState5(UnkEmmyOwner_l51270c* owner) {
    if (UnkStateOwner_l51270c* navigation = owner->field_0x298) {
        UnkStateList_l51270c* states = navigation->states;
        return states->first && states->first->entry && states->first->entry->kind == 5 && states->active;
    }
    return false;
}

void fn_710051270c(UnkEmmyChaseAction3_ovb0001* action, f32 dt) {
    UnkEmmyChaseAction_l51270c* self = reinterpret_cast<UnkEmmyChaseAction_l51270c*>(action);
    UnkEmmyAI_l51270c* ai = self->owner->ai;
    if (!ai || !IsA<fn_710053b934>(ai))
        return;
    UnkCharClass_l51270c* charClass = ai->char_class;
    if (!charClass || !IsA<fn_710051e010>(charClass))
        return;

    u32 chase = 0;
    if (!ai->busy && ai->chase_state == 1) {
        UnkAnimationComponent* animation = self->owner->animation;
        if (!animation || !fn_710117b348(animation, fn_7100c164e8())) {
            if (ai->CanChase())
                chase = 1;
            else
                chase = fn_710054c504(reinterpret_cast<UnkEmmyAI_b57a3*>(ai), false);
        }
    }

    fn_7100511f04(reinterpret_cast<UnkEmmyChaseAction_l512b94*>(self), chase, false, dt);

    UnkEmmyAI_l51270c* current = AsEmmyAI(self->owner->ai);
    if (current->mode == 2)
        self->grab_time += dt;
    else
        self->grab_time = 0.0f;

    UnkActor* target = fn_7100d7c990(AsActor(self->owner));
    if (!target)
        return;
    UnkFlagged* movement = static_cast<UnkFlagged*>(target->field_0x1f8);
    if (!chase || !movement || self->state != 1 || ai->chase_state != 1)
        return;

    UnkBounds_l51270c* bounds =
        reinterpret_cast<UnkBounds_l51270c*>(fn_7100976588(movement));
    if (bounds->dirty)
        bounds->Refresh();
    f32 minX = bounds->min_x;
    f32 minY = bounds->min_y;
    f32 maxY = bounds->max_y;
    f32 maxX = bounds->max_x;

    UnkActor* owner = AsActor(self->owner);
    CVector2D pos;
    {
        CVector3D world = MakeVector(owner->field_0x44, owner->field_0x54, owner->field_0x64);
        fn_710007b430(&pos, &world);
    }
    CVector2D dir;
    {
        const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
        CVector3D forward = MakeVector(m.m[2], m.m[6], m.m[10]);
        fn_710007b430(&dir, &forward);
    }

    // The box ahead of the owner, 50 further while its navigation is in its state 5 with something active.
    Box2_l51270c box = PointBox(pos);
    f32 reach = charClass->Tuning()->reach;
    if (HasActiveState5(self->owner)) {
        CVector2D tip = pos + dir * (reach + 50.0f);
        box.Add(tip + CVector2D{0.0f, 210.0f});
        box.Add(tip - CVector2D{0.0f, 90.0f});
        if (!(maxY >= box.min_y && minX <= box.max_x && maxX >= box.min_x && minY <= box.max_y))
            return;
    } else {
        CVector2D tip = pos + dir * reach;
        box.Add(tip + CVector2D{0.0f, 210.0f});
        box.Add(tip - CVector2D{0.0f, 90.0f});
        if (!(maxY >= box.min_y && minX <= box.max_x && maxX >= box.min_x && minY <= box.max_y))
            return;
    }

    UnkEmmyAI_l51270c* emmy = self->owner->ai;
    if (!emmy || !IsA<fn_710053b934>(emmy))
        return;
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation || fn_7101179c3c(animation, 0xf4061ff25a2163d6ULL))
        return;
    animation = self->owner->animation;
    if (animation && fn_710117b348(animation, fn_7100c317d8()))
        return;

    ++g_unk_71726de3f0.data->reads;
    auto* attack = static_cast<UnkAttack_l51270c*>(fn_7101109df4(
        reinterpret_cast<UnkScorpiusAI_b69a4*>(emmy),
        const_cast<base::global::CRntString*>(&g_unk_71726de3f0.data->String())));
    bool ok;
    {
        UnkAttackQuery_l51270c query(AsActor(self->owner), emmy->attack_params);
        ok = attack->Check(&query, 0);
    }
    if (ok) {
        UnkCommanderPlayer_b67a2* attacks = self->owner->attacks;
        if (attacks)
            fn_7101134420(attacks, attack, true, 0, nullptr, -1.0f);
    }
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
