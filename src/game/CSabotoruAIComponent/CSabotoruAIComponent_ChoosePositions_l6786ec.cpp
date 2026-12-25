// CSabotoruAIComponent's unit (tools/tu_map.py): fills in the positions the Sabotoru's blackboard holds. Keeps the
// lengths of two of its motions, takes the door of its spawn point, the end of the polygon at +0x68 nearer to it and
// a home position (from fn_710035e8d8, or the farther end).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <string.h>

#include <functional>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIComponent.h"
#include "game/UnkAIPathSearch.h"
#include "game/UnkActor.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU365.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTimeline.h"
#include "game/UnkTypedValue.h"
#include "game/behaviortree/CBehavior.h"
#include "game_s2/UnkParams.h"
#include "reflected/CCharClassSabotoruAIComponent/CTunableCharClassSabotoruAIComponent.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::reflection::ReflectedObject;

struct UnkActorTarget;
struct UnkStruct_7101176ea8;
struct UnkMotionTracks;
struct UnkAIPathFollower;

// The AI component as its blackboard update declares this function.
struct UnkSabotoruUpdAI_A3_b75 {
    u8 pad_0x0[0x30];
    UnkActor* actor;
    u8 pad_0x38[0x1260 - 0x38];
    CBlackboard blackboard;  // 0x1260
    u8 pad_0x1350[0x146e8 - 0x1260 - sizeof(CBlackboard)];
    bool field_0x146e8;
};

// A vector copied member by member.
struct UnkVec3_l6786ec : CVector3D {
    UnkVec3_l6786ec() {}
    UnkVec3_l6786ec(f32 vx, f32 vy, f32 vz) {
        x = vx;
        y = vy;
        z = vz;
    }
    UnkVec3_l6786ec(const UnkVec3_l6786ec& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
    UnkVec3_l6786ec& operator=(const UnkVec3_l6786ec& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

// What a link of the spawn point leads to.
struct UnkLinkTarget_l6786ec {
    u8 pad_0x0[0x10];
    UnkActor* actor;  // 0x10
};

struct UnkSpawnPoint_l6786ec : ReflectedObject {
    u8 pad_0x8[0x3b8 - 0x8];
    u8 door_link[0x40];  // 0x3b8
    u8 home_link[0x40];  // 0x3f8
};
static_assert(__builtin_offsetof(UnkSpawnPoint_l6786ec, door_link) == 0x3b8, "layout");
static_assert(__builtin_offsetof(UnkSpawnPoint_l6786ec, home_link) == 0x3f8, "layout");

struct UnkSpawner_l6786ec {
    u8 pad_0x0[0x10];
    ReflectedObject* field_0x10;
};

struct UnkSabotoruActor_l6786ec : UnkActor {
    u8 pad_0x380[0x398 - 0x380];
    UnkSpawner_l6786ec* field_0x398;
};
static_assert(__builtin_offsetof(UnkSabotoruActor_l6786ec, field_0x398) == 0x398, "layout");

struct UnkSabotoruMovement_l6786ec {
    u8 pad_0x0[0x58];
    CVector3D field_0x58;
    u8 pad_0x64[0x971 - 0x64];
    u8 field_0x971;
    u8 pad_0x972[0x2];
    CVector2D field_0x974;
    u8 pad_0x97c[0xa0c - 0x97c];
    u8 field_0xa0c;
};
static_assert(__builtin_offsetof(UnkSabotoruMovement_l6786ec, field_0x974) == 0x974, "layout");
static_assert(__builtin_offsetof(UnkSabotoruMovement_l6786ec, field_0xa0c) == 0xa0c, "layout");

struct UnkSabotoruConfig_l6786ec {
    u8 pad_0x0[0x48c];
    f32 back_to_normality_time;  // 0x48c
};

// The state at +0x146d8.
struct UnkSabotoruState_l6786ec {
    f32 door_life;
    f32 length_a;            // 0x4
    f32 length_b;            // 0x8
    f32 time_to_stop_panic;  // 0xc
    bool field_0x10;
    UnkVec3_l6786ec door_pos;   // 0x14
    UnkVec3_l6786ec go_to_pos;  // 0x20
    UnkVec3_l6786ec home_pos;   // 0x2c
    u8 pad_0x38[0x60];
    UnkSabotoruConfig_l6786ec* field_0x98;
};
static_assert(__builtin_offsetof(UnkSabotoruState_l6786ec, field_0x98) == 0x98, "layout");

struct UnkSabotoruAI_l6786ec {
    u8 pad_0x0[0x30];
    UnkSabotoruActor_l6786ec* actor;  // 0x30
    u8 pad_0x38[0x68 - 0x38];
    UnkPolygon2D field_0x68;
    u8 pad_0xb0[0x1260 - 0xb0];
    CBlackboard blackboard;  // 0x1260
    u8 pad_0x1350[0x146d8 - 0x1260 - sizeof(CBlackboard)];
    UnkSabotoruState_l6786ec state;  // 0x146d8
};
static_assert(__builtin_offsetof(UnkSabotoruAI_l6786ec, field_0x68) == 0x68, "layout");
static_assert(__builtin_offsetof(UnkSabotoruAI_l6786ec, state) == 0x146d8, "layout");

// What fn_710035e8d8 fills here (0x14 bytes).
struct UnkSearchOut_l6786ec {
    u32 field_0x0[4];
    f32 field_0x10;

    UnkSearchOut_l6786ec() : field_0x0(), field_0x10(-1.0f) {}
};

extern UnkTunable g_tunable_char_class_sabotoru_ai_component;

// Fills in a timeline's motion over its whole duration.
static inline void EvaluateMotion(UnkTimeline* timeline, UnkStruct_71007142e8& motion) {
    UnkMotionTracks* tracks = timeline->tracks;
    UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
    fn_7100b8b3bc(timeline, &motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
}

// The length of a motion's translation.
static inline f32 TranslationLength(const UnkStruct_71007142e8& motion) {
    f32 x = motion.xform.m[0][3];
    f32 y = motion.xform.m[1][3];
    f32 z = motion.xform.m[2][3];
    return sqrtf(x * x + y * y + z * z);
}

inline UnkVec3_l6786ec Position_l6786ec(const UnkActor* actor) {
    return UnkVec3_l6786ec(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

inline UnkVec3_l6786ec Flat_l6786ec(const CVector2D& pos) {
    return UnkVec3_l6786ec(pos.x, pos.y, 0.0f);
}

inline UnkVec3_l6786ec AxisZ_l6786ec(const Matrix44& m) {
    return UnkVec3_l6786ec(m.m[2], m.m[6], m.m[10]);
}

inline f32 DistanceSq_l6786ec(const UnkVec3_l6786ec& a, const UnkVec3_l6786ec& b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z);
}

// An open polygon has one edge fewer than vertices.
inline u32 EdgeCount_l6786ec(const UnkPolygon2D& polygon) {
    return polygon.count - (!polygon.closed & (polygon.count != 0));
}

inline UnkLinkTarget_l6786ec* DoorLink_l6786ec(UnkSpawnPoint_l6786ec* spawn_point) {
    return reinterpret_cast<UnkLinkTarget_l6786ec*>(
        *fn_71003b0c4c(reinterpret_cast<UnkZiplineLink_b49*>(spawn_point->door_link)));
}

inline UnkLinkTarget_l6786ec* HomeLink_l6786ec(UnkSpawnPoint_l6786ec* spawn_point) {
    return reinterpret_cast<UnkLinkTarget_l6786ec*>(
        *fn_71002a76a4(reinterpret_cast<UnkBreakablePart*>(spawn_point->home_link)));
}

template <typename T>
inline void SetValue_l6786ec(CBlackboard* blackboard, const CStrId& name, const T& value) {
    if (CBlackboard::CSection* section = fn_71010472e0(blackboard, g_unk_71726b7cb8)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<T>();
            v.value = const_cast<T*>(&value);
            fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(const_cast<CStrId*>(&name)), &v);
        }
    }
}

void fn_71006786ec(UnkSabotoruUpdAI_A3_b75* ai) {
    UnkSabotoruAI_l6786ec* self = reinterpret_cast<UnkSabotoruAI_l6786ec*>(ai);
    UnkSabotoruState_l6786ec& state = self->state;

    if (UnkNavigation* navigation = fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(self))) {
        UnkParams params;
        params.field_0x1c = 0;
        memset(params.field_0x20, 0, sizeof(params.field_0x20));
        params.field_0x30 = 0;
        params.vtable = g_unk_7101a25b10 + 2;
        memset(params.field_0x8, 0, sizeof(params.field_0x8));
        params.field_0x39 = 0;
        params.field_0x3b = 0;
        params.field_0x3d = 0;
        params.field_0x34 = 5;
        fn_71006f4b0c(navigation, &params, 0);
    }

    ReflectedObject* mv = static_cast<ReflectedObject*>(self->actor->field_0x1f0);
    ReflectedObject* movement_obj = mv && fn_710009d50c(mv->refl_GetDynamicClass(), fn_71010c74e0()) ? mv : nullptr;
    UnkSabotoruMovement_l6786ec* movement = reinterpret_cast<UnkSabotoruMovement_l6786ec*>(movement_obj);

    if (UnkActorTarget* animation = static_cast<UnkActorTarget*>(self->actor->field_0x220)) {
        fn_7101178e08(animation, 0xb, false, false, -1.0f);
        fn_7101178e08(animation, 0xc, false, false, -1.0f);
        fn_710117662c(animation, 6, 0, false, false, -1.0f);
        if (UnkTimeline* timeline = static_cast<UnkTimeline*>(
                fn_7101176e0c(static_cast<UnkStruct_7101176ea8*>(self->actor->field_0x220), 0x332385cc80908506ull,
                              0x6d7373f5fd58146aull))) {
            UnkStruct_71007142e8 motion;
            fn_71007142e8(&motion);
            EvaluateMotion(timeline, motion);
            state.length_a = TranslationLength(motion);
        }
        if (UnkTimeline* timeline = static_cast<UnkTimeline*>(
                fn_7101176e0c(static_cast<UnkStruct_7101176ea8*>(self->actor->field_0x220), 0x6b42bf44a9418b36ull,
                              0x6d7373f5fd58146aull))) {
            UnkStruct_71007142e8 motion;
            fn_71007142e8(&motion);
            EvaluateMotion(timeline, motion);
            state.length_b = TranslationLength(motion);
        }
    }

    CBlackboard* blackboard = &self->blackboard;
    UnkVec3_l6786ec home(0.0f, 0.0f, 0.0f);

    ReflectedObject* point = self->actor->field_0x398 ? self->actor->field_0x398->field_0x10 : nullptr;
    if (point && fn_710009d50c(point->refl_GetDynamicClass(), fn_7100a1b7b4())) {
        UnkSpawnPoint_l6786ec* spawn_point = static_cast<UnkSpawnPoint_l6786ec*>(point);
        UnkLinkTarget_l6786ec* door_link = DoorLink_l6786ec(spawn_point);
        if (door_link && door_link->actor)
            SetValue_l6786ec<CVector3D>(blackboard, CStrId("vDoorPos", true),
                                        Position_l6786ec(DoorLink_l6786ec(spawn_point)->actor));
        UnkVec3_l6786ec door = Position_l6786ec(DoorLink_l6786ec(spawn_point)->actor);
        state.door_pos = door;

        if (EdgeCount_l6786ec(self->field_0x68) != 0) {
            UnkVec3_l6786ec first = Flat_l6786ec(self->field_0x68.vertices[0].pos);
            UnkVec3_l6786ec last = Flat_l6786ec(self->field_0x68.vertices[self->field_0x68.count - 1].pos);
            f32 to_first = DistanceSq_l6786ec(door, first);
            f32 to_last = DistanceSq_l6786ec(door, last);
            if (to_first < to_last) {
                SetValue_l6786ec<CVector3D>(blackboard, CStrId("vGoToPos", true), first);
                state.go_to_pos = first;
            } else {
                SetValue_l6786ec<CVector3D>(blackboard, CStrId("vGoToPos", true), last);
                state.go_to_pos = last;
            }

            UnkLinkTarget_l6786ec* home_link = HomeLink_l6786ec(spawn_point);
            if (home_link && home_link->actor) {
                home = Position_l6786ec(HomeLink_l6786ec(spawn_point)->actor);
                if (fn_71010cc3a4(movement) == 1) {
                    bool flag = (movement->field_0xa0c != 0) != (movement->field_0x971 != 0);
                    CVector2D found = {0.0f, 0.0f};
                    u32 forward;  // unset in the original
                    u32 blocked;  // unset in the original
                    s32 edge_from = -1;
                    s32 edge_to = -1;
                    f32 distance = -1.0f;
                    UnkSearchOut_l6786ec out;
                    const CVector2D& from = movement->field_0x974;
                    CVector2D to;
                    CVector2D dir;
                    CVector2D facing;
                    fn_710007b430(&to, &home);
                    fn_710007b430(&dir, &movement->field_0x58);
                    UnkVec3_l6786ec axis =
                        AxisZ_l6786ec(fn_710002614c(reinterpret_cast<const Matrix44*>(self->actor->field_0x38)));
                    fn_710007b430(&facing, &axis);
                    fn_710035e8d8(reinterpret_cast<UnkAIPathFollower*>(&self->field_0x68), &from, &to, &dir,
                                  &facing, flag, &found, &forward, 0.0f, reinterpret_cast<bool*>(&blocked),
                                  reinterpret_cast<f32*>(&edge_from), reinterpret_cast<f32*>(&edge_to),
                                  reinterpret_cast<u32*>(&distance), reinterpret_cast<UnkAIPathSearchOut*>(&out),
                                  std::function<void()>());
                    home = Flat_l6786ec(found);
                }
            } else if (to_first < to_last) {
                home = last;
            } else {
                home = first;
            }
        }
    } else if (EdgeCount_l6786ec(self->field_0x68) != 0) {
        UnkVec3_l6786ec first = Flat_l6786ec(self->field_0x68.vertices[0].pos);
        UnkVec3_l6786ec last = Flat_l6786ec(self->field_0x68.vertices[self->field_0x68.count - 1].pos);
        f32 to_first = DistanceSq_l6786ec(Position_l6786ec(fn_7100d7c990(self->actor)), first);
        f32 to_last = DistanceSq_l6786ec(Position_l6786ec(fn_7100d7c990(self->actor)), last);
        if (to_first < to_last)
            home = last;
        else
            home = first;
    }

    SetValue_l6786ec<CVector3D>(blackboard, CStrId("vHomePos", true), home);
    SetValue_l6786ec<CVector3D>(blackboard, CStrId("vPlayerPos", true),
                                Position_l6786ec(fn_7100d7c990(self->actor)));
    state.home_pos = home;
    SetValue_l6786ec<f32>(blackboard, CStrId("fBackToNormalityTime", true),
                          f32(state.field_0x98->back_to_normality_time));
    const auto& tunable = reinterpret_cast<const CCharClassSabotoruAIComponent::CTunableCharClassSabotoruAIComponent&>(
        g_tunable_char_class_sabotoru_ai_component);
    state.door_life = tunable.fDoorLife;
    state.time_to_stop_panic = tunable.fTimeToStopPanic;
}
