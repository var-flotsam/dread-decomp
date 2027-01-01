// Unit 2702 (hint CAIComponent): one step of the AI's state machine (fn_7101101c44 calls it): decides from the
// parameters whether the AI may go for its target, keeps the reason when it may not, and picks the next state and
// its timers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBlackboard.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkOffsetScratch_b65a4.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU2704.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::ReflectedObject;

extern u8 g_unk_7172a05e7a;
extern f32 g_unk_7101cb1dbc;

// The areas an actor may be kept to.
struct UnkStepAI_l101dec;

struct UnkArea_l101dec {
    void** vtable;

    bool Contains(const CVector2D& point) {
        return reinterpret_cast<bool (*)(UnkArea_l101dec*, const CVector2D*)>(vtable[0x50 / 8])(this, &point);
    }
};

struct UnkAIStateParams_l101c44;
struct UnkAIComponent_CAIComponent;
struct UnkAIPathPoint_CAIComponent;
struct UnkAIPathCandidates;
struct UnkQuetzoaArea_A3_b75;
struct UnkObjMgrB_b189;
struct UnkRecB_b189;
struct UnkObjB_b189;
bool fn_7100ee2bd8(UnkObjMgrB_b189* self, base::global::CRntVector<UnkRecB_b189*>* out,
                   const base::math::CVector2D* pos, u32 mask, UnkObjB_b189* skip);
UnkQuetzoaArea_A3_b75* fn_7101127964(void* spawn_point);
UnkQuetzoaArea_A3_b75* fn_7101119c90(UnkAIGroup_g* group);
UnkArea_l101dec* fn_7101102fd8(UnkStepAI_l101dec* self);

// The parameters of the AI's current mode.
struct UnkStepParams_l101dec {
    void* vtable;
    f32 field_0x8;
    f32 field_0xc;  // how long state 3 lasts
    bool field_0x10;
    f32 field_0x14;
    bool field_0x18;
    bool needs_sight;  // 0x19
    bool field_0x1a;
    bool field_0x1b;
    bool field_0x1c;
    u32 sight_mode;   // 0x20
    u32 sight_parts;  // 0x24
    f32 range;        // 0x28
    bool field_0x2c;
    u32 field_0x30;
    bool keeps_to_area;  // 0x34
    bool field_0x35;
    bool field_0x36;
    bool field_0x37;
    bool needs_path;  // 0x38
    bool field_0x39;
    bool field_0x3a;
    f32 field_0x3c;
    bool field_0x40;
    bool field_0x41;
    bool field_0x42;
    f32 reach_front;  // 0x44
    f32 reach_back;   // 0x48
    bool field_0x4c;
    f32 field_0x50;
    f32 field_0x54;
    bool field_0x58;
    f32 field_0x5c;

    UnkStepParams_l101dec(const UnkStepParams_l101dec& other) asm("fn_71002d1370");
};
static_assert(sizeof(UnkStepParams_l101dec) == 0x60, "UnkStepParams_l101dec layout");
static_assert(__builtin_offsetof(UnkStepParams_l101dec, field_0x41) == 0x41, "UnkStepParams_l101dec layout");

struct UnkAI_1037bc;
f32 fn_71011037bc(UnkAI_1037bc* self, const CVector3D* request);

// The settings of the AI's character class.
struct UnkStepSettings_l101dec {
    u8 pad_0x0[0xc8];
    u32 field_0xc8;
    u8 pad_0xcc[0x368 - 0xcc];
    bool joins_group;  // 0x368
    u8 pad_0x369[0x395 - 0x369];
    bool field_0x395;
    u8 pad_0x396[0x40b - 0x396];
    bool field_0x40b;
};

struct UnkStepSpawn_l101dec {
    u8 pad_0x0[0x278];
    f32 field_0x278;
};

struct UnkStepSpawnHolder_l101dec {
    u8 pad_0x0[0x10];
    UnkStepSpawn_l101dec* component;  // 0x10
};

// What the owner has at +0x218: its vtable slot 0x370 gives the way it faces.
struct UnkStepAnimation_l101dec {
    struct VTable {
        void* unk_0x0[0x370 / 8];
        Vector3 (*facing)(UnkStepAnimation_l101dec* self);  // 0x370
    };
    VTable* vtable;
};

struct UnkStepActor_l101dec : UnkActor {
    u8 pad_0x380[0x18];
    UnkStepSpawnHolder_l101dec* spawn_holder;  // 0x398
};
static_assert(__builtin_offsetof(UnkStepActor_l101dec, spawn_holder) == 0x398, "layout");

struct UnkStepAI_l101dec {
    void** vtable;
    u8 pad_0x8[8];
    ReflectedObject* definition;  // 0x10
    u8 pad_0x18[0x18];
    UnkStepActor_l101dec* owner;  // 0x30
    u8 pad_0x38[5];
    bool field_0x3d;
    bool field_0x3e;
    bool field_0x3f;
    u8 pad_0x40[0x20];
    bool field_0x60;
    u8 pad_0x61[0x1114 - 0x61];
    f32 field_0x1114;
    u8 pad_0x1118[0x14];
    f32 field_0x112c;
    u8 pad_0x1130[0x121e - 0x1130];
    bool idle;     // 0x121e
    bool alerted;  // 0x121f
    bool field_0x1220;
    u8 pad_0x1221[0x1260 - 0x1221];
    CBlackboard blackboard;  // 0x1260
    u8 pad_blackboard_end[0x13d8 - 0x1260 - sizeof(CBlackboard)];
    f32 field_0x13d8;
    u8 pad_0x13dc[0x1610 - 0x13dc];
    UnkStepSettings_l101dec* settings;  // 0x1610
    u8 pad_0x1618[0x19c0 - 0x1618];
    bool field_0x19c0;
    u8 pad_0x19c1[0x14699 - 0x19c1];
    bool has_attack;  // 0x14699

    void vf_0x728(UnkStepParams_l101dec* params) {
        reinterpret_cast<void (*)(UnkStepAI_l101dec*, UnkStepParams_l101dec*)>(vtable[0x728 / 8])(this, params);
    }
    // Whether it sees its target (fn_710110ab64 is one of these).
    bool vf_0x448(u32 mode, const CVector2D* offset, const CVector2D* target_offset, u32 steps, u32 parts,
                  Vector3* seen, const Vector3* origin) {
        return reinterpret_cast<bool (*)(UnkStepAI_l101dec*, u32, const CVector2D*, const CVector2D*, u32, u32, Vector3*,
                                         const Vector3*)>(vtable[0x448 / 8])(this, mode, offset, target_offset, steps,
                                                                             parts, seen, origin);
    }
};
static_assert(__builtin_offsetof(UnkStepAI_l101dec, field_0x13d8) == 0x13d8, "layout");
static_assert(__builtin_offsetof(UnkStepAI_l101dec, settings) == 0x1610, "layout");
static_assert(__builtin_offsetof(UnkStepAI_l101dec, has_attack) == 0x14699, "layout");

// The step's results, the AI's own from +0x11e4.
struct UnkStepState_l101dec {
    s32 state;
    u32 reason;  // why it may not go for the target
    bool field_0x8;
    bool field_0x9;
    bool may_attack;  // 0xa
    f32 time_out;     // 0xc
    f32 time_near;    // 0x10
    f32 time_idle;    // 0x14
    f32 time_behind;  // 0x18
    f32 time_inside;  // 0x1c
    Vector3 target;   // 0x20
    Vector3 place;    // 0x2c
};

// The members of an AI group, behind the handles it lists.
struct UnkStepMember_l101dec {
    u8 pad_0x0[0x10];
    UnkStepActor_l101dec* actor;  // 0x10
};
struct UnkStepGroup_l101dec {
    u8 pad_0x0[0x90];
    UnkStepMember_l101dec** members;  // 0x90
    u32 count;                        // 0x98
};

struct UnkStepPlayer_l101dec {
    u8 pad_0x0[0xd8];
    f32 field_0xd8;
};

// A record of a sub-area: its id first.
struct UnkStepSubArea_l101dec {
    u64 id;
};

struct UnkStepSubAreaManager_l101dec {
    u8 pad_0x0[0x3f0];
    UnkStepSubArea_l101dec* current;  // 0x3f0
};

static inline const CVector3D& Plain(const Vector3& v) { return reinterpret_cast<const CVector3D&>(v); }

static inline Vector3 Position(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

inline CVector3D Away_l101dec(const Vector3& from, const UnkActor* actor) {
    const Vector3 to = Position(actor);
    return CVector3D{from.x - to.x, from.y - to.y, from.z - to.z};
}

static inline Vector3 Forward(const Matrix44& m) { return Vector3(m.m[2], m.m[6], m.m[10]); }

// A place on the plane the game is played on.
struct UnkPlanePoint_l101dec : CVector2D {
    explicit UnkPlanePoint_l101dec(const Vector3& v) { fn_710007b430(this, &Plain(v)); }
};

static inline UnkStepSubAreaManager_l101dec* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return reinterpret_cast<UnkStepSubAreaManager_l101dec*>(manager);
}

// Collects the sub-areas at a place.
static inline bool FindSubAreas(UnkStepSubAreaManager_l101dec* manager, base::global::CRntVector<UnkRecB_b189*>* out,
                                const CVector2D& place) {
    return fn_7100ee2bd8(reinterpret_cast<UnkObjMgrB_b189*>(manager), out, &place, 4, nullptr);
}

static inline u64 SubAreaId(UnkRecB_b189* area) { return reinterpret_cast<UnkStepSubArea_l101dec*>(area)->id; }

static inline UnkStepSpawn_l101dec* Spawn(const UnkStepActor_l101dec* owner) {
    return owner->spawn_holder ? owner->spawn_holder->component : nullptr;
}

// The area of the owner's spawn point, or of its group.
static inline UnkArea_l101dec* SpawnArea(const UnkStepActor_l101dec* owner) {
    if (UnkStepSpawn_l101dec* spawn = Spawn(owner)) {
        if (UnkQuetzoaArea_A3_b75* area = fn_7101127964(spawn))
            return reinterpret_cast<UnkArea_l101dec*>(area);
        if (UnkAIGroup_g* group = fn_71011277a4(spawn))
            return reinterpret_cast<UnkArea_l101dec*>(fn_7101119c90(group));
    }
    return nullptr;
}

static inline bool ReadBool(CBlackboard* blackboard, const base::global::CStrId& section,
                            const base::global::CStrId& name, bool* out) {
    CBlackboard::CSection* found = fn_7101047270(blackboard, section);
    return found && fn_710006d11c(found, &name, out);
}

static inline bool IsPartial(f32 value) { return value > 0.0f && value < 1.0f; }

static inline f32 Radius(const UnkActor* actor) {
    return actor->field_0x1f8 ? fn_7100977b20(actor->field_0x1f8) : actor->field_0x37c;
}

// Whether the owner's body comes within the reach of a place, given by the way to it.
static inline bool IsWithin(f32 reach, const CVector3D& away, const UnkActor* owner) {
    if (!(reach > -0.001f))
        return false;
    const f32 distance = LengthSq(away);
    const f32 sum = reach + Radius(owner);
    return distance < sum * sum;
}

// Keeps the reason when a check fails, and gives the check's result back.
static inline bool Checked(bool passes, UnkStepState_l101dec* state, u32 reason) {
    if (passes)
        return true;
    state->reason = reason;
    return false;
}

static inline bool IsSubArea(UnkRecB_b189* area, const UnkStepSubArea_l101dec* other) {
    return SubAreaId(area) == other->id;
}

// Whether a check is passed over: the outcome is settled, or its parameter is off.
static inline bool Skips(bool certain, bool gone, bool ok, bool wanted) { return (certain | (gone | !ok)) || !wanted; }

// Two conditions that are both worked out before the first is tested.
static inline bool Both(bool a, bool b) { return a && b; }
static inline bool Either(bool a, bool b) { return a || b; }

// Whether a time is set and not over its limit.
static inline bool IsUpTo(f32 value, f32 limit) { return value > 0.0f && value <= limit; }

void fn_7101101dec(UnkStepAI_l101dec* self, const UnkAIStateParams_l101c44* params_, f32 dt, bool flag, s32* state_) {
    UnkStepState_l101dec* state = reinterpret_cast<UnkStepState_l101dec*>(state_);
    state->reason = 15;
    state->may_attack = false;
    state->field_0x8 = false;
    state->field_0x9 = false;

    bool gone = false;
    bool certain = false;
    bool ok = true;
    bool forced_out = flag;
    UnkActor* target = fn_7100d7c990(self->owner);
    if (!target) {
        state->reason = 14;
        forced_out = true;
        gone = true;
    } else if (self->settings->field_0x40b || self->has_attack) {
        forced_out = true;
        certain = true;
    }

    Vector3 target_pos = Position(target);
    UnkStepParams_l101dec params(*reinterpret_cast<const UnkStepParams_l101dec*>(params_));
    self->vf_0x728(&params);

    const bool any_time = params.field_0x10;
    const bool in_play = fn_7100df5740(g_unk_7101d47310);
    if (!certain && !gone && !any_time && in_play) {
        const bool skip = forced_out || g_unk_7172a05e7a != 0;
        ok = false;
        if (!skip && !(self->field_0x1114 < g_unk_7101cb1dbc) &&
            (state->state == 0 || state->state == 2 || state->state == 3)) {
            if (static_cast<UnkStepPlayer_l101dec*>(fn_7100df57f4(g_unk_7101d47310))->field_0xd8 < params.field_0x14) {
                ok = true;
            } else {
                gone = true;
                forced_out = true;
            }
        }
        if (!ok)
            state->reason = 9;
    }
    if (!Skips(certain, gone, true, params.field_0x58)) {
        if (self->field_0x60 || IsUpTo(self->field_0x112c, params.field_0x5c))
            certain = true;
    }

    UnkStepAnimation_l101dec* animation = static_cast<UnkStepAnimation_l101dec*>(self->owner->field_0x218);
    Vector3 facing = animation ? animation->vtable->facing(animation)
                               : Forward(fn_710002614c(reinterpret_cast<const Matrix44*>(self->owner->field_0x38)));
    const CVector3D away = Away_l101dec(target_pos, self->owner);
    const f32 along = Dot(away, Plain(facing));
    const bool in_front = !(along < -0.001f);
    if (!Skips(certain, gone, ok, params.field_0x18)) {
        ok = Checked(in_front, state, 4);
    }
    if (Both(params.field_0x50 > 0.0f, params.field_0x54 > 0.0f)) {
        const bool outside = !(LengthSq(away) <= params.field_0x50 * params.field_0x50);
        const bool reset = outside || in_front;
        const f32 time = state->time_behind + dt;
        state->time_behind = reset ? 0.0f : time;
        if ((state->reason == 4 || ok) && !gone && !certain && !in_front)
            ok = Checked(state->time_behind >= params.field_0x54, state, 11);
    }
    if (!Skips(certain, gone, ok, params.field_0x37)) {
        ok = Checked(self->field_0x3f, state, 7);
    }
    if (!Skips(certain, gone, ok, params.keeps_to_area)) {
        UnkArea_l101dec* area;
        if (self->idle || self->field_0x3d || (self->alerted && self->settings->field_0x395))
            area = fn_7101102fd8(self);
        else
            area = SpawnArea(self->owner);
        bool own = false;
        if (Both(self->field_0x112c > 0.0f, params.field_0x3a))
            own = self->field_0x112c < params.field_0x3c;
        UnkStepSpawn_l101dec* spawn = Spawn(self->owner);
        if (!Either(own, !spawn) && spawn->field_0x278 >= 0.0f && state->time_inside > spawn->field_0x278)
            own = true;
        if (own)
            area = fn_7101102fd8(self);
        if (area) {
            UnkPlanePoint_l101dec place(target_pos);
            ok = Checked(area->Contains(place), state, 8);
        }
    }
    if (!Skips(certain, gone, ok, params.field_0x2c)) {
        u32 kind = params.field_0x30;
        if (kind == 0x7fffffff)
            kind = self->settings->field_0xc8;
        // Whether the owner is in the sub-area the player is in.
        bool found = false;
        if (fn_7100d7bea0(self->owner, kind)) {
            if (UnkStepSubArea_l101dec* current = SubAreaManager()->current) {
                base::global::CRntVector<UnkRecB_b189*> areas(0xf);
                if (FindSubAreas(SubAreaManager(), &areas, UnkPlanePoint_l101dec(Position(self->owner)))) {
                    for (UnkRecB_b189* area : areas) {
                        if (IsSubArea(area, current)) {
                            found = true;
                            break;
                        }
                    }
                }
                areas.Free();
            }
        }
        ok = Checked(found, state, 5);
    }
    if (!gone && ok && !certain) {
        const f32 range = params.range * params.range;
        ok = Checked(DistanceSq(Plain(target_pos), Plain(Position(self->owner))) < range, state, 6);
    }
    if (!Skips(certain, gone, ok, params.needs_sight)) {
        if (self->vf_0x448(params.sight_mode, &g_unk_7101647780, &g_unk_7101647780, 3, params.sight_parts, &target_pos,
                           nullptr)) {
            ok = true;
        } else {
            state->reason = 0;
            ok = false;
        }
    }
    if (!Skips(certain, gone, ok, params.field_0x1a)) {
        ok = Checked(IsPartial(self->field_0x112c), state, 1);
    }
    ok = ok && Checked(!fn_7101053a7c(g_unk_7101d47310->field_0x1040), state, 0);
    if (!Skips(certain, gone, ok, params.field_0x1b)) {
        ok = Checked(self->field_0x3e, state, 2);
    }
    if (!Skips(certain, gone, ok, params.field_0x1c)) {
        ok = Checked(IsPartial(self->field_0x112c) || IsPartial(self->field_0x13d8), state, 3);
    }
    if (!Skips(certain, gone, ok, params.field_0x41)) {
        // The same, going through all of them.
        bool found = false;
        if (SubAreaManager()->current) {
            base::global::CRntVector<UnkRecB_b189*> areas(0xf);
            if (FindSubAreas(SubAreaManager(), &areas, UnkPlanePoint_l101dec(Position(self->owner)))) {
                for (UnkRecB_b189* area : areas) {
                    if (IsSubArea(area, SubAreaManager()->current))
                        found = true;
                }
            }
            areas.Free();
        }
        if (found) {
            ok = true;
        } else {
            state->reason = 13;
            if (params.field_0x42)
                forced_out = true;
            ok = false;
        }
    }
    if (!Skips(certain, gone, ok, params.needs_path)) {
        UnkOffsetScratch_b65a4 path;
        if (self->field_0x19c0 ||
            fn_7101103080(reinterpret_cast<UnkAIComponent_CAIComponent*>(self), &path, nullptr, nullptr)) {
            ok = true;
        } else {
            state->reason = 7;
            ok = false;
        }
    }
    if (ok && !gone)
        state->may_attack = true;

    // An AI of the same kind in its group that goes for the target takes this one along.
    if (!gone && !ok && !certain) {
        if (self->settings->joins_group) {
            if (UnkStepSpawn_l101dec* spawn = Spawn(self->owner)) {
                UnkStepGroup_l101dec* group = reinterpret_cast<UnkStepGroup_l101dec*>(fn_71011277a4(spawn));
                if (group && group->count) {
                    for (UnkStepMember_l101dec **it = group->members, **end = it + group->count; it != end; ++it) {
                        UnkStepMember_l101dec* member = *it;
                        if (!member || !member->actor || member->actor == self->owner)
                            continue;
                        auto* ai = static_cast<UnkStepAI_l101dec*>(member->actor->field_0x240);
                        if (!ai || reinterpret_cast<ReflectedObject*>(ai)->refl_GetDynamicClass() !=
                                       reinterpret_cast<ReflectedObject*>(self)->refl_GetDynamicClass())
                            continue;
                        ReflectedObject* definition = ai->definition;
                        UnkStepSettings_l101dec* settings =
                            fn_710009d50c(definition->refl_GetDynamicClass(), fn_7100408b2c())
                                ? reinterpret_cast<UnkStepSettings_l101dec*>(definition)
                                : nullptr;
                        if (settings->joins_group && ai->field_0x1220) {
                            ok = true;
                            state->field_0x8 = true;
                            break;
                        }
                    }
                }
            }
        }
    }

    UnkArea_l101dec* area = fn_7101102fd8(self);
    UnkStepSpawn_l101dec* spawn = Spawn(self->owner);
    if (area && spawn && spawn->field_0x278 >= 0.0f && area->Contains(UnkPlanePoint_l101dec(Position(target))))
        state->time_inside += dt;
    else
        state->time_inside = 0.0f;

    s32 next;
    if ((certain || ok) && !gone) {
        bool near = false;
        if (!forced_out && !(self->field_0x112c >= 0.001f && self->field_0x112c <= 0.1f)) {
            bool held = false;
            if (!(ReadBool(&self->blackboard, g_unk_71726b7cb8, GameManagerIdTable().field_0x8e8, &held) && held)) {
                if (!Either(IsWithin(along < -0.001f ? params.reach_back : params.reach_front, away, self->owner),
                            self->idle)) {
                    const f32 time = fn_71011037bc(reinterpret_cast<UnkAI_1037bc*>(self),
                                                       reinterpret_cast<const CVector3D*>(&params));
                    near = time > 0.0f && state->time_near < time;
                }
            }
        }
        if (near) {
            state->time_near += dt;
            next = 2;
        } else {
            state->time_out = 0.0f;
            state->time_idle = 0.0f;
            state->target = target_pos;
            state->place = Position(self->owner);
            next = 0;
        }
    } else if (self->idle && !forced_out && params.field_0xc > 0.001f && state->time_idle < params.field_0xc) {
        state->time_idle += dt;
        next = 3;
    } else {
        state->time_out += dt;
        state->time_near = 0.0f;
        next = 1;
    }
    state->state = next;
}
