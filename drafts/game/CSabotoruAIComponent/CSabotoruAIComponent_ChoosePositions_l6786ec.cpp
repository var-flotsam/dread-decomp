// CSabotoruAIComponent's unit (tools/tu_map.py): chooses where the Sabotoru goes. Reads the lengths of two of its
// motions, takes the door of its spawn point and the nearer end of its path to it, picks a home position (from the
// path search, or the farther end) and writes them to the blackboard.
// Inferred names, layouts and comments are unchecked unless marked.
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
    ReflectedObject* spawn_point;  // 0x10
};

struct UnkSabotoruActor_l6786ec : UnkActor {
    u8 pad_0x380[0x398 - 0x380];
    UnkSpawner_l6786ec* spawner;  // 0x398
};
static_assert(__builtin_offsetof(UnkSabotoruActor_l6786ec, spawner) == 0x398, "layout");

// The enemy movement: the direction it moves in and its path state (kind 1, at +0x8e8).
struct UnkSabotoruMovement_l6786ec {
    u8 pad_0x0[0x58];
    CVector3D dir;  // 0x58
    u8 pad_0x64[0x971 - 0x64];
    u8 field_0x971;
    u8 pad_0x972[0x2];
    CVector2D path_pos;  // 0x974
    u8 pad_0x97c[0xa0c - 0x97c];
    u8 field_0xa0c;
};
static_assert(__builtin_offsetof(UnkSabotoruMovement_l6786ec, path_pos) == 0x974, "layout");
static_assert(__builtin_offsetof(UnkSabotoruMovement_l6786ec, field_0xa0c) == 0xa0c, "layout");

struct UnkSabotoruConfig_l6786ec {
    u8 pad_0x0[0x48c];
    f32 back_to_normality_time;  // 0x48c
};

struct UnkSabotoruAI_l6786ec {
    u8 pad_0x0[0x30];
    UnkSabotoruActor_l6786ec* actor;  // 0x30
    u8 pad_0x38[0x68 - 0x38];
    UnkPolygon2D path;  // 0x68
    u8 pad_0xb0[0x1260 - 0xb0];
    CBlackboard blackboard;  // 0x1260
    u8 pad_0x1350[0x146d8 - 0x1260 - sizeof(CBlackboard)];
    f32 field_0x146d8;
    f32 length_a;  // 0x146dc
    f32 length_b;  // 0x146e0
    f32 field_0x146e4;
    bool field_0x146e8;
    UnkVec3_l6786ec door_pos;   // 0x146ec
    UnkVec3_l6786ec go_to_pos;  // 0x146f8
    UnkVec3_l6786ec home_pos;   // 0x14704
    u8 pad_0x14710[0x14770 - 0x14710];
    UnkSabotoruConfig_l6786ec* config;  // 0x14770
};
static_assert(__builtin_offsetof(UnkSabotoruAI_l6786ec, path) == 0x68, "layout");
static_assert(__builtin_offsetof(UnkSabotoruAI_l6786ec, field_0x146d8) == 0x146d8, "layout");
static_assert(__builtin_offsetof(UnkSabotoruAI_l6786ec, door_pos) == 0x146ec, "layout");
static_assert(__builtin_offsetof(UnkSabotoruAI_l6786ec, config) == 0x14770, "layout");

// What the path search fills here (0x14 bytes).
struct UnkSearchOut_l6786ec {
    u32 field_0x0[4];
    f32 distance;

    UnkSearchOut_l6786ec() : field_0x0(), distance(-1.0f) {}
};

extern base::reflection::UnkTunable g_tunable_char_class_sabotoru_ai_component;

// The length of the translation of a timeline's motion over its whole duration.
static inline f32 MotionLength(UnkTimeline* timeline) {
    UnkStruct_71007142e8 motion;
    fn_71007142e8(&motion);
    UnkMotionTracks* tracks = timeline->tracks;
    UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
    fn_7100b8b3bc(timeline, &motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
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

// The direction a transform faces.
inline UnkVec3_l6786ec AxisZ_l6786ec(const Matrix44& m) {
    return UnkVec3_l6786ec(m.m[2], m.m[6], m.m[10]);
}

inline f32 DistanceSquared_l6786ec(const UnkVec3_l6786ec& a, const UnkVec3_l6786ec& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    f32 dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
}

// An open path has one edge fewer than vertices.
inline u32 EdgeCount_l6786ec(const UnkPolygon2D& path) {
    return path.count - (!path.closed & (path.count != 0));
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

    if (UnkNavigation* navigation = fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(self))) {
        UnkParams params;
        params.vtable = g_unk_7101a25b10 + 2;
        memset(params.field_0x8, 0, sizeof(params.field_0x8));
        params.field_0x1c = 0;
        memset(params.field_0x20, 0, sizeof(params.field_0x20));
        params.field_0x30 = 0;
        params.field_0x34 = 5;
        params.field_0x39 = 0;
        params.field_0x3b = 0;
        params.field_0x3d = 0;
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
                              0x6d7373f5fd58146aull)))
            self->length_a = MotionLength(timeline);
        if (UnkTimeline* timeline = static_cast<UnkTimeline*>(
                fn_7101176e0c(static_cast<UnkStruct_7101176ea8*>(self->actor->field_0x220), 0x6b42bf44a9418b36ull,
                              0x6d7373f5fd58146aull)))
            self->length_b = MotionLength(timeline);
    }

    CBlackboard* blackboard = &self->blackboard;
    UnkVec3_l6786ec home(0.0f, 0.0f, 0.0f);

    ReflectedObject* point = self->actor->spawner ? self->actor->spawner->spawn_point : nullptr;
    if (point && fn_710009d50c(point->refl_GetDynamicClass(), fn_7100a1b7b4())) {
        UnkSpawnPoint_l6786ec* spawn_point = static_cast<UnkSpawnPoint_l6786ec*>(point);
        UnkLinkTarget_l6786ec* door_link = DoorLink_l6786ec(spawn_point);
        if (door_link && door_link->actor)
            SetValue_l6786ec<CVector3D>(blackboard, CStrId("vDoorPos", true),
                                        Position_l6786ec(DoorLink_l6786ec(spawn_point)->actor));
        UnkVec3_l6786ec door = Position_l6786ec(DoorLink_l6786ec(spawn_point)->actor);
        self->door_pos = door;

        if (EdgeCount_l6786ec(self->path) != 0) {
            UnkVec3_l6786ec first = Flat_l6786ec(self->path.vertices[0].pos);
            UnkVec3_l6786ec last = Flat_l6786ec(self->path.vertices[self->path.count - 1].pos);
            f32 to_first = DistanceSquared_l6786ec(door, first);
            f32 to_last = DistanceSquared_l6786ec(door, last);
            if (to_first < to_last) {
                SetValue_l6786ec<CVector3D>(blackboard, CStrId("vGoToPos", true), first);
                self->go_to_pos = first;
            } else {
                SetValue_l6786ec<CVector3D>(blackboard, CStrId("vGoToPos", true), last);
                self->go_to_pos = last;
            }

            UnkLinkTarget_l6786ec* home_link = HomeLink_l6786ec(spawn_point);
            if (home_link && home_link->actor) {
                home = Position_l6786ec(HomeLink_l6786ec(spawn_point)->actor);
                if (fn_71010cc3a4(movement) == 1) {
                    bool flag = (movement->field_0xa0c != 0) != (movement->field_0x971 != 0);
                    CVector2D found = {0.0f, 0.0f};
                    u32 forward;  // unset in the original (the search sets it)
                    u32 blocked;  // unset in the original (the search sets it)
                    s32 edge_from = -1;
                    s32 edge_to = -1;
                    f32 distance = -1.0f;
                    UnkSearchOut_l6786ec out;
                    CVector2D to;
                    CVector2D dir;
                    CVector2D facing;
                    fn_710007b430(&to, &home);
                    fn_710007b430(&dir, &movement->dir);
                    UnkVec3_l6786ec axis =
                        AxisZ_l6786ec(fn_710002614c(reinterpret_cast<const Matrix44*>(self->actor->field_0x38)));
                    fn_710007b430(&facing, &axis);
                    fn_710035e8d8(reinterpret_cast<UnkAIPathFollower*>(&self->path), &movement->path_pos, &to, &dir,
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
    } else if (EdgeCount_l6786ec(self->path) != 0) {
        UnkVec3_l6786ec first = Flat_l6786ec(self->path.vertices[0].pos);
        UnkVec3_l6786ec last = Flat_l6786ec(self->path.vertices[self->path.count - 1].pos);
        f32 to_first = DistanceSquared_l6786ec(Position_l6786ec(fn_7100d7c990(self->actor)), first);
        f32 to_last = DistanceSquared_l6786ec(Position_l6786ec(fn_7100d7c990(self->actor)), last);
        if (to_first < to_last)
            home = last;
        else
            home = first;
    }

    SetValue_l6786ec<CVector3D>(blackboard, CStrId("vHomePos", true), home);
    SetValue_l6786ec<CVector3D>(blackboard, CStrId("vPlayerPos", true),
                                Position_l6786ec(fn_7100d7c990(self->actor)));
    self->home_pos = home;
    SetValue_l6786ec<f32>(blackboard, CStrId("fBackToNormalityTime", true),
                          f32(self->config->back_to_normality_time));
    const auto& tunable = reinterpret_cast<const CCharClassSabotoruAIComponent::CTunableCharClassSabotoruAIComponent&>(
        g_tunable_char_class_sabotoru_ai_component);
    self->field_0x146d8 = tunable.fDoorLife;
    self->field_0x146e4 = tunable.fTimeToStopPanic;
}
