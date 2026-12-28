// behaviortree::CInPathPatrolAction's unit (tools/tu_map.py, unit 488): updates the node. While the patrol
// waits for the body to reach its target it does nothing; otherwise it reads the AI's blackboard flags,
// decides from the AI's mode (+0x1610, +0xec) whether the patrol is in range of its goal (state 2) or too
// far (state 3), checks the distance to the stored point (+0x58, radius +0x64) and the owner's path, and
// runs the state step (fn_710038b6ec) and the wait (fn_710038c8c0).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CEnemyMovement.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2702.h"
#include "game/UnkTypedValue.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkBigFistAI3_ovb0050;
struct UnkBigFistKind_ovb0050;
struct UnkBigFistLimit_ovb0050;

struct UnkPatrolBody_l38bca4 {
    void** vtable;
    u8 pad_0x8[0x68];
    Vector3 direction;  // 0x70

    // The direction it faces.
    Vector3 Facing() { return reinterpret_cast<Vector3 (*)(UnkPatrolBody_l38bca4*)>(vtable[0x370 / 8])(this); }
};

struct UnkPatrolMode_l38bca4 {
    u8 pad_0x0[0xec];
    s32 kind;  // 0xec
};

struct UnkPatrolAI_l38bca4 {
    u8 pad_0x0[0x1138];
    f32 field_0x1138;
    u8 pad_0x113c[0x121e - 0x113c];
    bool field_0x121e;
    u8 pad_0x121f[0x1260 - 0x121f];
    CBlackboard blackboard;  // 0x1260
    u8 pad_0x1350[0x1610 - 0x1350];
    UnkPatrolMode_l38bca4* mode;  // 0x1610
    u8 pad_0x1618[0x14689 - 0x1618];
    bool field_0x14689;
};
static_assert(__builtin_offsetof(UnkPatrolAI_l38bca4, mode) == 0x1610, "layout");

struct UnkPatrolPathKind_l38bca4 {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};
struct UnkPatrolPathEntry_l38bca4 {
    u8 pad_0x0[0x10];
    UnkPatrolPathKind_l38bca4* kind;  // 0x10
};
struct UnkPatrolPathRecord_l38bca4 {
    UnkPatrolPathEntry_l38bca4* entry;
};
struct UnkPatrolNav_l38bca4 {
    u8 pad_0x0[0xb0];
    UnkPatrolPathRecord_l38bca4* record;  // 0xb0
};

struct UnkPatrolMovement_l38bca4 {
    u8 pad_0x0[0x971];
    bool field_0x971;
    u8 pad_0x972[2];
    f32 x;  // 0x974
    f32 y;  // 0x978
};

struct UnkPatrolOwner_l38bca4 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1f0 - 0x68];
    base::reflection::ReflectedObject* movement;  // 0x1f0
    u8 pad_0x1f8[0x20];
    UnkPatrolBody_l38bca4* body;  // 0x218
    u8 pad_0x220[0x78];
    UnkPatrolNav_l38bca4* navigation;  // 0x298
};

struct UnkPatrol_l38bca4 {
    u8 pad_0x0[0x18];
    UnkPatrolOwner_l38bca4* owner;  // 0x18
    u8 pad_0x20[0x10];
    UnkPatrolAI_l38bca4* ai;  // 0x30
    u8 pad_0x38[0x18];
    bool field_0x50;
    u8 pad_0x51[3];
    s32 state;  // 0x54
    Vector3 point;  // 0x58
    f32 radius;     // 0x64
    u8 pad_0x68[0x31];
    bool field_0x99;
    u8 pad_0x9a[0xb];
    bool field_0xa5;
    u8 pad_0xa6[0x22];
    bool field_0xc8;
    bool field_0xc9;
};
static_assert(__builtin_offsetof(UnkPatrol_l38bca4, field_0xc9) == 0xc9, "layout");

// The other files' names for the action.
struct UnkInPathPatrolAction_l38c28c;
struct UnkInPathPatrolAction_l38c4c8;
bool fn_710038c28c(UnkInPathPatrolAction_l38c28c* self);
bool fn_710038c4c8(UnkInPathPatrolAction_l38c4c8* self);
void fn_710038b6ec(UnkPatrol_l38bca4* self, s32* state);
struct UnkInPathPatrol_l38c8c0;
void fn_710038c8c0(UnkInPathPatrol_l38c8c0* self, f32 dt);

static inline bool ReadFlag_l38bca4(CBlackboard* blackboard, const CStrId& section, const CStrId& name, bool* out) {
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        return fn_710006d11c(s, &name, out);
    return false;
}

static inline void SetFlag_l38bca4(CBlackboard* blackboard, const CStrId& section, const CStrId& name, bool* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = value;
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(const_cast<CStrId*>(&name)), &v);
        }
    }
}

static inline bool Near_l38bca4(f32 a, f32 b) {
    return a - 0.1f <= b && a + 0.1f >= b;
}

static inline bool Near_l38bca4(const Vector3& a, const Vector3& b) {
    return Near_l38bca4(a.x, b.x) && Near_l38bca4(a.y, b.y) && Near_l38bca4(a.z, b.z);
}

static inline Vector3 Position_l38bca4(const UnkPatrolOwner_l38bca4* owner) {
    return Vector3(owner->x, owner->y, owner->z);
}

static inline f32 DistanceSq_l38bca4(const Vector3& a, const Vector3& b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z);
}

static inline Vector3 Difference_l38bca4(const Vector3& a, const Vector3& b) {
    return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline f32 LengthSq_l38bca4(const Vector3& v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

// Whether the owner's navigation follows a path of kind 5.
static inline bool OnPathOfKind5_l38bca4(const UnkPatrolOwner_l38bca4* owner) {
    if (!owner || !owner->navigation || !owner->navigation->record || !owner->navigation->record->entry)
        return false;
    return owner->navigation->record->entry->kind->kind == 5;
}

// Sets the state for a target out of the patrol's range (3) or in it (2), where +0x99 also sets +0xa5.
static inline void SetRange_l38bca4(UnkPatrol_l38bca4* self, bool out) {
    self->field_0x50 = false;
    if (out) {
        self->state = 3;
    } else {
        self->state = 2;
        if (self->field_0x99)
            self->field_0xa5 = true;
    }
}

u32 fn_710038bca4(UnkPatrol_l38bca4* self, f32 dt) {
    if (self->field_0xc8 && self->state == 2 &&
        !Near_l38bca4(self->owner->body->Facing(), self->owner->body->direction))
        return 2;
    UnkPatrolAI_l38bca4* ai = self->ai;
    if (!ai)
        return 6;
    if (self->field_0xa5) {
        if (fn_710038c28c(reinterpret_cast<UnkInPathPatrolAction_l38c28c*>(self))) {
            self->field_0xa5 = false;
            self->field_0x50 = false;
            self->state = 2;
        }
    } else {
        bool goes = false;
        {
            CBlackboard* blackboard = &ai->blackboard;
            bool value = false;
            bool asked = ReadFlag_l38bca4(blackboard, g_unk_71726b7cb8, GameManagerIdTable().field_0x8e8, &value) &&
                         value && !self->field_0xc9;
            bool other = false;
            if (asked) {
                goes = true;
            } else if (ReadFlag_l38bca4(blackboard, g_unk_71726b7cb8, GameManagerIdTable().field_0x8f0, &other) && other) {
                const CStrId& name = GameManagerIdTable().field_0x8f0;
                bool off = false;
                SetFlag_l38bca4(blackboard, g_unk_71726b7cb8, name, &off);
                goes = true;
            } else if (self->ai->field_0x121e && self->field_0x99) {
                goes = fn_710038c4c8(reinterpret_cast<UnkInPathPatrolAction_l38c4c8*>(self)) && !self->field_0xc9;
            }
        }
        if (self->ai->field_0x14689) {
            self->ai->field_0x14689 = false;
            goes = true;
        }
        if (goes) {
            s32 kind = self->ai->mode->kind;
            if (kind == 1) {
                f32 distance = -1.0f;
                if (fn_71010fc778(self->ai, &distance) && distance > -0.001f)
                    SetRange_l38bca4(self, distance > 150.0f);
            } else if (kind == 2) {
                Vector3 first(0.0f, 0.0f, 0.0f);
                Vector3 second(0.0f, 0.0f, 0.0f);
                s32 wanted = 2;
                if (fn_71010fc864(reinterpret_cast<UnkBigFistAI3_ovb0050*>(self->ai),
                                  reinterpret_cast<UnkBigFistKind_ovb0050*>(&wanted),
                                  reinterpret_cast<UnkBigFistLimit_ovb0050*>(&first),
                                  reinterpret_cast<UnkBigFistLimit_ovb0050*>(&second))) {
                    base::reflection::ReflectedObject* object = self->owner->movement;
                    if (object)
                        object = fn_710009d50c(object->refl_GetDynamicClass(), fn_71010c74e0()) ? object : nullptr;
                    auto* movement = reinterpret_cast<UnkPatrolMovement_l38bca4*>(object);
                    if (fn_71010cc3a4(movement) == 1) {
                        Vector3 end;
                        if (movement->field_0x971)
                            end = first;
                        else
                            end = second;
                        f32 distance = DistanceSq_l38bca4(Vector3(movement->x, movement->y, 0.0f), end);
                        SetRange_l38bca4(self, distance > 22500.0f);
                    }
                }
            } else {
                self->field_0x50 = false;
            }
        }
    }

    if (self->field_0x50) {
        Vector3 toPoint = Difference_l38bca4(self->point, Position_l38bca4(self->owner));
        if (LengthSq_l38bca4(toPoint) < self->radius * self->radius) {
            self->field_0x50 = false;
            self->state = 1;
            fn_710038b6ec(self, &self->state);
        }
        if (self->field_0x50 && (OnPathOfKind5_l38bca4(self->owner) || self->ai->field_0x1138 < 0.1f))
            self->field_0x50 = false;
    }
    if (!self->field_0x50)
        fn_710038b6ec(self, &self->state);
    fn_710038c8c0(reinterpret_cast<UnkInPathPatrol_l38c8c0*>(self), dt);
    return 2;
}
