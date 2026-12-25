// behaviortree::CSetAnimDependsOnDirAction's unit (tools/tu_map.py, unit 452): chooses the animation by whether
// the way to the target position goes in the owner's direction, sends it, and turns the owner's view when asked
// to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <string.h>

#include <functional>

#include "../../../../src/game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAIPathSearch.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/UnkFlags_7101176ea8.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU57.h"
#include "game/UnkTimeline.h"
#include "game/UnkVec2f_A5.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::ReflectedObject;

extern "C" int rand();

// A point of the limits fn_71010fc864 reports (zero unless set).
struct UnkBigFistLimit_ovb0050 {
    f32 x, y, z;
    UnkBigFistLimit_ovb0050() : x(0.0f), y(0.0f), z(0.0f) {}
};

// The kind of limits asked for (an 8-byte slot).
struct UnkBigFistKind_ovb0050 {
    u32 value;
    u32 unk_0x4;
};

// An animation name, from a string id (CRntString_AssignStrId) or from another name.
struct UnkAnimName_l36f938 : UnkBufferString<0x100, g_inline_string_256_allocator_vtable> {
    explicit UnkAnimName_l36f938(const CStrId* id) { CRntString_AssignStrId(Str(), id); }
    UnkAnimName_l36f938(const UnkAnimName_l36f938& other) : UnkBufferString(other) {}
    UnkAnimName_l36f938& operator=(const UnkAnimName_l36f938& other) {
        CRntString_Assign(Str(), other.Str());
        return *this;
    }

    const char* Text() const { return Str()->data ? Str()->data : g_empty_text; }
    u64 Hash() const { return StringCrc64(Text(), strlen(Text())); }
};

// A value and whether it is set.
struct UnkOptionalFloat_l36f938 {
    f32 value;
    bool set;
    UnkOptionalFloat_l36f938() : set(false) {}
};

struct UnkOptionalVector_l36f938 {
    f32 x, y, z;
    bool set;
    UnkOptionalVector_l36f938() : x(0.0f), y(0.0f), z(0.0f), set(false) {}
    void Set(const Vector3& v) {
        x = v.x;
        y = v.y;
        z = v.z;
        set = true;
    }
};

// The block sent to the movement (fn_71010c7e6c), here with the direction to view.
struct UnkMovementParamsBase_l36f938 {
    void** vtable;
    UnkOptionalFloat_l36f938 field_0x8;
    UnkOptionalFloat_l36f938 field_0x10;
    UnkOptionalVector_l36f938 direction;  // 0x18
    UnkOptionalVector_l36f938 field_0x28;
    u32 field_0x38;
};

struct UnkMovementParams_l36f938 : UnkMovementParamsBase_l36f938 {
    bool field_0x3c;
    bool has_0x3c;
    bool field_0x3e;
    bool has_0x3e;
    bool field_0x40;
    bool has_0x40;
    f32 field_0x44[3];
    bool has_0x44;  // 0x50
    bool field_0x51;
    bool has_0x51;

    UnkMovementParams_l36f938() {
        vtable = g_unk_7101a24db8 + 2;
        has_0x3c = false;
        has_0x3e = false;
        has_0x40 = false;
        has_0x51 = false;
        field_0x44[0] = 0.0f;
        field_0x44[1] = 0.0f;
        field_0x44[2] = 0.0f;
        has_0x44 = false;
        field_0x38 = 1;
    }
};
static_assert(__builtin_offsetof(UnkMovementParams_l36f938, field_0x3c) == 0x3c, "layout");
static_assert(__builtin_offsetof(UnkMovementParams_l36f938, has_0x51) == 0x52, "layout");

// The request handed to the navigation, here with the direction to view.
struct UnkNavigationParams_l36f938 {
    void** vtable;
    Vector3 direction;  // 0x8
    bool has_direction;  // 0x14
    f32 field_0x18;
    bool field_0x1c;
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u32 field_0x34;

    UnkNavigationParams_l36f938() {
        field_0x1c = false;
        field_0x34 = 0;
        field_0x20 = 0;
        field_0x28 = 0;
        vtable = g_unk_7101a24b58 + 2;
        field_0x30 = false;
    }

    void SetDirection(const Vector3& value) {
        direction = value;
        has_direction = true;
    }
};
static_assert(__builtin_offsetof(UnkNavigationParams_l36f938, field_0x34) == 0x34, "layout");

// Whether two ways along the path are the same, and a way after a turn.
static inline bool IsSameWay(bool a, bool b) {
    return a == b;
}

static inline bool Turned(bool way, bool turn) {
    return way != turn;
}

// The movement's path state (kind 1).
struct UnkPathState_l36f938 {
    u8 pad_0x0[0x89];
    bool flag_0x89;
    u8 pad_0x8a[2];
    CVector2D pos;  // 0x8c
    u8 pad_0x94[0xb8 - 0x94];
    CVector2D from;  // 0xb8
    CVector2D to;    // 0xc0
    u8 pad_0xc8[0x124 - 0xc8];
    bool flag_0x124;

    bool IsReversed() const { return Turned(flag_0x124, flag_0x89); }
};

struct UnkMovement_l36f938 {
    u8 pad_0x0[0x58];
    CVector3D dir;  // 0x58
    u8 pad_0x64[0x70 - 0x64];
    Vector3 view_dir;  // 0x70
    u8 pad_0x7c[0x8e8 - 0x7c];
    UnkPathState_l36f938 state;  // 0x8e8
};
static_assert(__builtin_offsetof(UnkMovement_l36f938, state.to) == 0x9a8, "layout");

struct UnkAI_l36f938 {
    u8 pad_0x0[0x68];
    u8 follower[8];  // 0x68, the path follower
};

struct UnkOwner_l36f938 {
    u8 pad_0x0[0x38];
    Matrix44 transform;  // 0x38
    u8 pad_0x78[0x1f0 - 0x78];
    ReflectedObject* movement;  // 0x1f0
    u8 pad_0x1f8[0x220 - 0x1f8];
    UnkStruct_7101176ea8* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkAI_l36f938* ai;  // 0x240
    u8 pad_0x248[0x298 - 0x248];
    void* navigation;  // 0x298
};

struct UnkSetAnimDependsOnDir_l36f938 {
    u8 pad_0x0[0x18];
    UnkOwner_l36f938* owner;  // 0x18
    u8 pad_0x20[0x30 - 0x20];
    CStrId sInDirAnim;          // 0x30
    CStrId sInDirAnimProp;      // 0x38
    CStrId sNotInDirAnim;       // 0x40
    CStrId sNotInDirAnimProp;   // 0x48
    CStrId sInDirIdleAnim;      // 0x50
    CStrId sInDirIdleAnimProp;  // 0x58
    CStrId sTargetPos;          // 0x60
    CVector3D target_pos;       // 0x68
    bool bForceViewDir;         // 0x74
    bool bInvertViewDir;        // 0x75
    bool bForce;                // 0x76
    bool bUpdateModel;          // 0x77
    u8 pad_0x78[0x7c - 0x78];
    s32 iMinRandSuffix;     // 0x7c
    s32 iMaxRandSuffix;     // 0x80
    s32 anim_suffix;        // 0x84
    bool anim_started;      // 0x88
    bool bSyncWithCurrent;  // 0x89
    u8 pad_0x8a[0x90 - 0x8a];
    CStrId sReturnActionDisp;       // 0x90
    base::global::CRntString anim_name;  // 0x98
    u8 pad_0xc8[0x1e0 - 0xc8];
    bool target_in_dir;     // 0x1e0
    bool uses_in_dir_anim;  // 0x1e1

    // Reads the name a blackboard property holds, when one is set.
    void ReadName(CStrId* property, UnkAnimName_l36f938* name) {
        if (property->data != &g_string_pool->empty)
            CBehavior_ReadStringProperty(reinterpret_cast<UnkStringEqualsCondition_A2_b72*>(this), property,
                                         reinterpret_cast<UnkInlineString_A2_b72*>(name));
    }
};
static_assert(__builtin_offsetof(UnkSetAnimDependsOnDir_l36f938, target_in_dir) == 0x1e0, "layout");

inline bool Differs(const f32& a, const f32& b) {
    return a - 0.001f > b || a + 0.001f < b;
}

inline bool Differs(const CVector3D& a, const CVector3D& b) {
    return Differs(a.x, b.x) || Differs(a.y, b.y) || Differs(a.z, b.z);
}

inline bool IsWithin(const f32& a, const f32& b, f32 margin) {
    return a - margin <= b && a + margin >= b;
}

inline bool IsWithin(const CVector3D& a, const CVector3D& b, f32 margin) {
    return IsWithin(a.x, b.x, margin) && IsWithin(a.y, b.y, margin) && IsWithin(a.z, b.z, margin);
}

static inline CVector3D Translation(const Matrix44& m) {
    return CVector3D{m.m[3], m.m[7], m.m[11]};
}

// The third column of a transform: the direction it faces.
static inline CVector3D AxisZ(const Matrix44& m) {
    return CVector3D{m.m[2], m.m[6], m.m[10]};
}

// A random number in [min, max].
static inline s32 RollBetween(s32 min, s32 max) {
    s32 end = max + 1;
    if (end == min)
        return min;
    return (rand() & 0x7fff) % (end - min) + min;
}

// Whether a string holds no text.
inline bool IsEmpty(const base::global::CRntString& text) {
    return !text.data || !text.data[0];
}

// Sends an action with the default blend time. Both flag sets travel by value.
static inline bool SendAction(void* animation, u64 action, UnkFlags_7101176ea8 flags, const void* start,
                              UnkFlags_7101176ea8 layers) {
    return CAnimationComponent_SendActionToTrack(
        animation, action, 0xf4061ff25a2163d6, reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&flags),
        &g_action_blend_time_default, start, reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&layers));
}

// Samples every part of a timeline's motion over its whole length.
static inline void SampleWhole(UnkTimeline* timeline, UnkStruct_71007142e8* motion, UnkMotionTracks* tracks,
                               const UnkFlags_71007142e8& parts) {
    UnkFlags_71007142e8 flags = parts;
    fn_7100b8b3bc(timeline, motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
}

static inline UnkTimeline* FindTimeline(UnkStruct_7101176ea8* animation, u64 action) {
    return static_cast<UnkTimeline*>(fn_7101176d34(animation, reinterpret_cast<void*>(action)));
}

inline f32 DistanceSq(const CVector3D& a, const UnkBigFistLimit_ovb0050& b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z);
}

inline Vector3 Normalized(CVector2D v) {
    f32 length = sqrtf(v.x * v.x + v.y * v.y);
    if (length != 0.0f) {
        f32 inverse = 1.0f / length;
        v.x *= inverse;
        v.y *= inverse;
    }
    return Vector3(v.x, v.y, 0.0f);
}

inline Vector3 operator*(const Vector3& v, f32 s) {
    return Vector3(v.x * s, v.y * s, v.z * s);
}

// The kind-2 limits of the AI's path.
static inline bool GetLimits(UnkAI_l36f938* ai, UnkBigFistLimit_ovb0050* first, UnkBigFistLimit_ovb0050* second) {
    UnkBigFistKind_ovb0050 kind;
    kind.value = 2;
    return fn_71010fc864(reinterpret_cast<UnkBigFistAI3_ovb0050*>(ai), &kind, first, second);
}

void fn_710036f938(UnkSetAnimDependsOnDir_l36f938* self) {
    Vector3 target(0.0f, 0.0f, 0.0f);
    CBehavior_LoadVector3DValue(reinterpret_cast<UnkSelf*>(self), &self->sTargetPos,
                                reinterpret_cast<CVector3D*>(&target));
    ReflectedObject* object = self->owner->movement;
    if (object && !fn_710009d50c(object->refl_GetDynamicClass(), fn_71010c74e0()))
        object = nullptr;
    UnkMovement_l36f938* movement = reinterpret_cast<UnkMovement_l36f938*>(object);
    self->target_pos.x = target.x;
    self->target_pos.y = target.y;
    self->target_pos.z = target.z;

    UnkAnimName_l36f938 name(&self->sInDirAnim);
    bool in_dir = true;
    if (Differs(self->target_pos, g_unk_710164779c)) {
        self->uses_in_dir_anim = true;
        self->ReadName(&self->sInDirAnimProp, &name);
        if (UnkAI_l36f938* ai = self->owner->ai) {
            bool at_target = IsWithin(self->target_pos, Translation(self->owner->transform), 0.01f);
            const bool can_search = movement && !at_target;
            if (can_search && fn_71010cc3a4(movement) == 1) {
                bool flag = movement->state.flag_0x89;
                bool path_flag = flag;
                UnkAIPathFollower* follower = reinterpret_cast<UnkAIPathFollower*>(ai->follower);
                UnkVec2f_A5 point(0.0f, 0.0f);
                bool blocked;
                s32 edge_from = -1;
                s32 edge_to = -1;
                f32 distance = -1.0f;
                UnkAIPathSearchOut out;
                const CVector2D* from = &movement->state.pos;
                {
                    CVector2D to;
                    fn_710007b430(&to, &self->target_pos);
                    CVector2D dir;
                    fn_710007b430(&dir, &movement->dir);
                    CVector3D axis = AxisZ(fn_710002614c(&self->owner->transform));
                    CVector2D facing;
                    fn_710007b430(&facing, &axis);
                    fn_710035e8d8(follower, from, &to, &dir, &facing, flag, reinterpret_cast<CVector2D*>(&point),
                                  reinterpret_cast<u32*>(&path_flag), 0.0f, &blocked,
                                  reinterpret_cast<f32*>(&edge_from), reinterpret_cast<f32*>(&edge_to),
                                  reinterpret_cast<u32*>(&distance), &out,
                                  std::function<void()>());
                }

                if (IsSameWay(flag, path_flag)) {
                    in_dir = true;
                } else {
                    name = UnkAnimName_l36f938(&self->sNotInDirAnim);
                    self->uses_in_dir_anim = false;
                    self->ReadName(&self->sNotInDirAnimProp, &name);
                    in_dir = false;
                }

                // In place when the animation would carry the owner past the limit it faces.
                if (self->uses_in_dir_anim && self->sInDirIdleAnim.data != &g_string_pool->empty) {
                    UnkAnimName_l36f938 idle_name(name);
                    idle_name = UnkAnimName_l36f938(&self->sInDirIdleAnim);
                    self->ReadName(&self->sInDirIdleAnimProp, &idle_name);
                    if (UnkTimeline* timeline = FindTimeline(self->owner->animation, name.Hash())) {
                        UnkStruct_71007142e8 motion;
                        fn_71007142e8(&motion);
                        SampleWhole(timeline, &motion, timeline->tracks, UnkFlagsAll_71007142e8());
                        f32 advance = motion.xform.m[2][3];
                        UnkBigFistLimit_ovb0050 first;
                        UnkBigFistLimit_ovb0050 second;
                        if (GetLimits(ai, &first, &second)) {
                            CVector3D start{movement->state.pos.x, movement->state.pos.y, 0.0f};
                            f32 reach = advance * advance;
                            f32 left = flag ? DistanceSq(start, second) : DistanceSq(start, first);
                            if (left < reach)
                                name = UnkAnimName_l36f938(&self->sInDirIdleAnim);
                        }
                    }
                }
            }
        }
    }

    CRntString_Assign(&self->anim_name, name.Str());
    self->target_in_dir = in_dir;
    UnkStruct_7101176ea8* animation = self->owner ? self->owner->animation : nullptr;
    if (!IsEmpty(self->anim_name) && animation) {
        if (self->iMinRandSuffix >= 0 && self->iMaxRandSuffix >= 0) {
            self->anim_suffix = RollBetween(self->iMinRandSuffix, self->iMaxRandSuffix);
            fn_710007f634(&self->anim_name, self->anim_suffix);
        }
        u32 flags = self->bForce;
        u64 action = self->anim_name.key;
        if (SendAction(animation, action, self->bUpdateModel ? flags | 0x80 : flags,
                       self->bSyncWithCurrent ? static_cast<const void*>(&g_anim_time_ref_from_playing_fraction)
                                              : static_cast<const void*>(&g_anim_time_ref_start),
                       base::global::timeline::AllLayers().bits)) {
            if (UnkTimeline* timeline = FindTimeline(self->owner->animation, action)) {
                UnkStruct_71007142e8 motion;
                fn_71007142e8(&motion);
                SampleWhole(timeline, &motion, timeline->tracks, UnkFlagsAll_71007142e8());
                fn_71003954fc(reinterpret_cast<UnkSelf*>(self), &self->sReturnActionDisp, motion.xform.m[2][3]);
            }
            self->anim_started = true;
        }
    }

    if (self->bForceViewDir && self->anim_started && fn_71010cc3a4(movement) == 1) {
        const UnkPathState_l36f938& state = movement->state;
        bool reversed = Turned(state.IsReversed(), self->target_in_dir);
        CVector2D along{state.to.x - state.from.x, state.to.y - state.from.y};
        Vector3 way = !reversed ? Normalized(along) : Normalized(along) * -1.0f;
        Vector3 dir = way;
        if (self->bInvertViewDir)
            dir = way * -1.0f;
        if (void* navigation = self->owner->navigation) {
            UnkMovementParams_l36f938 params;
            params.direction.Set(dir);
            fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(movement), &params, 0);
            if (!IsWithin(reinterpret_cast<const CVector3D&>(dir), CVector3D{0.0f, 0.0f, 0.0f}, 0.001f))
                movement->view_dir = dir;
            UnkNavigationParams_l36f938 request;
            request.SetDirection(dir);
            fn_71006f4b0c(navigation, &request, 0);
        }
    }
}
