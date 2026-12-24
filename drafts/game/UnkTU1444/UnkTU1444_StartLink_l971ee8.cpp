// Unit 1444 of tools/tu_map.py: starts the use of the stored smart link. It turns the owner to the link's angles
// (playing the link's "_startturn" action where there is one), then plays the link's action, finds where the owner
// has to stand for it and how far the action's motions leave it from the link's end. Returns whether the link has
// started. Inferred names, layouts and comments are unchecked unless marked.
#include <math.h>

#include "../../../src/game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkMat4f.h"
#include "game/UnkMotionRule.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1444.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU376.h"
#include "game/UnkTU54.h"
#include "game/UnkTU57.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "reflected/CCharClassIgnoreStartSmartLinkUseTrack.h"
#include "types.h"

using base::global::CStrId;
using base::math::CopyMatrix;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkEnemyMovement_f;
bool fn_71010caa64(UnkEnemyMovement_f* self);
void fn_7100077a60(Matrix44* mat, f32 a, f32 b, f32 c);
extern const f32 g_unk_710164b31c[3] __attribute__((visibility("hidden")));

// The track the state's requests go to.
static const u64 kTrack_l971ee8 = 0xf4061ff25a2163d6;

static inline bool IsNearZero(f32 v, f32 tolerance) { return v - tolerance <= 0.0f && v + tolerance >= 0.0f; }

static inline bool IsNearZero(const Vector3& v, f32 tolerance) {
    return IsNearZero(v.x, tolerance) && IsNearZero(v.y, tolerance) && IsNearZero(v.z, tolerance);
}

// The owner's movement: the way it faces, and the way it goes (slot 0x370).
struct UnkMovement_l971ee8 {
    void** vtable;
    u8 pad_0x8[0x68];
    Vector3 facing;  // 0x70

    // Faces `direction`, unless it is no direction at all.
    void SetFacing(const Vector3& direction) {
        if (!IsNearZero(direction, 0.001f))
            facing = direction;
    }
    Vector3 Direction() { return reinterpret_cast<Vector3 (*)(UnkMovement_l971ee8*)>(vtable[0x370 / 8])(this); }
    bool vf_0x340(bool flag) {
        return reinterpret_cast<bool (*)(UnkMovement_l971ee8*, bool)>(vtable[0x340 / 8])(this, flag);
    }
};
static_assert(__builtin_offsetof(UnkMovement_l971ee8, facing) == 0x70, "layout");

struct UnkAI_l971ee8 {
    void** vtable;
    u8 pad_0x8[0x16de];
    u8 snap;  // 0x16e6

    // How far from the link the owner stands for a link of `kind`.
    f32 Offset(u32 kind) { return reinterpret_cast<f32 (*)(UnkAI_l971ee8*, u32)>(vtable[0x178 / 8])(this, kind); }
    bool vf_0x278(bool* refuse) {
        return reinterpret_cast<bool (*)(UnkAI_l971ee8*, bool*)>(vtable[0x278 / 8])(this, refuse);
    }
};
static_assert(__builtin_offsetof(UnkAI_l971ee8, snap) == 0x16e6, "layout");

struct UnkOwner_l971ee8 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform transform;  // 0x38
    u8 pad_0x94[0x1f0 - 0x94];
    base::reflection::ReflectedObject* movement;  // 0x1f0
    u8 pad_0x1f8[0x20];
    void* field_0x218;
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkAI_l971ee8* ai;  // 0x240
    u8 pad_0x248[0x50];
    void* field_0x298;

    void SetAngles(const Vector3& angles, bool flag) {
        reinterpret_cast<void (*)(UnkOwner_l971ee8*, const Vector3&, bool)>(vtable[0xd8 / 8])(this, angles, flag);
    }
};
static_assert(__builtin_offsetof(UnkOwner_l971ee8, field_0x298) == 0x298, "layout");

// The stored link's working copy (fn_71002b57bc builds it, fn_71002b6094 destroys it): the cell, the side, the
// point and the kind at either end, the angles to use it at and its action's name.
struct UnkLink_l971ee8 {
    u8 field_0x0;
    u8 side;    // 0x1
    u16 cell;   // 0x2
    CVector2D start;  // 0x4
    Vector3 angles;   // 0xc
    u32 kind;         // 0x18
    u8 end_side;      // 0x1c
    u8 pad_0x1d;
    u16 end_cell;     // 0x1e
    CVector2D end;    // 0x20
    u8 pad_0x28[0xc];
    u32 end_kind;  // 0x34
    base::global::StringPoolEntry* name;  // 0x38
    bool field_0x40;
    u8 pad_0x41[0xbf];

    UnkLink_l971ee8() { fn_71002b57bc(Object()); }
    ~UnkLink_l971ee8() { fn_71002b6094(Object()); }
    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }
    const CStrId& Name() const { return reinterpret_cast<const CStrId&>(name); }
    bool IsComplete() const { return (s16)cell != -1 && (s16)end_cell != -1 && name != &g_string_pool->empty; }
};
static_assert(sizeof(UnkLink_l971ee8) == 0x100, "layout");

struct UnkState_l971ee8 {
    u8 pad_0x0[0x30];
    UnkOwner_l971ee8* owner;        // 0x30
    UnkMovement_l971ee8* movement;  // 0x38
    u8 pad_0x40[0x90];
    UnkObject_0x100 stored;  // 0xd0
    bool has_stored;         // 0x1d0
    u8 in_place;             // 0x1d1
    bool has_in_place;       // 0x1d2
    u8 snap;                 // 0x1d3
    bool has_snap;           // 0x1d4
    u8 pad_0x1d5[3];
    Vector3 start_offset;  // 0x1d8
    Vector3 end_offset;    // 0x1e4
    u8 pad_0x1f0[0xc];
    bool turned;  // 0x1fc
    bool field_0x1fd;
    u8 pad_0x1fe[6];
    bool starting;  // 0x204
};
static_assert(__builtin_offsetof(UnkState_l971ee8, starting) == 0x204, "layout");

// Set for as long as it lives.
struct UnkScopedFlag_l971ee8 {
    bool& flag;

    explicit UnkScopedFlag_l971ee8(bool& flag_) : flag(flag_) { flag = true; }
    ~UnkScopedFlag_l971ee8() { flag = false; }
};

// The block sent to the owner's +0x298 to turn it (vtable g_unk_7101a24b58).
struct UnkTurnParams_l971ee8 {
    void** vtable;
    CVector3D dir;  // 0x8
    bool has_dir;   // 0x14
    u8 pad_0x15[7];
    bool field_0x1c;
    u64 field_0x20;
    u64 field_0x28;
    bool field_0x30;
    u32 field_0x34;

    UnkTurnParams_l971ee8() {
        vtable = g_unk_7101a24b58 + 2;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 0.0f;
        has_dir = false;
        field_0x1c = false;
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = false;
        field_0x34 = 0;
    }

    void SetDirection(const Vector3& direction) {
        dir = {direction.x, direction.y, direction.z};
        has_dir = true;
    }
};
static_assert(sizeof(UnkTurnParams_l971ee8) == 0x38, "layout");

struct UnkVariant_l971ee8 {
    u8 raw[0x120];
};

// An action: its frame count, the action after it (none when -1) and its variants by key.
struct UnkAction_l971ee8 {
    u8 pad_0x0[0x14];
    u32 field_0x14;
    u8 pad_0x18[0xc];
    s32 frame_count;  // 0x24
    u8 pad_0x28[0x20];
    u64 next;  // 0x48
    u8 pad_0x50[0x30];
    UnkVariant_l971ee8* variants;  // 0x80
    u64* keys;                     // 0x88
    u32 count;                     // 0x90

    UnkVariant_l971ee8* End() { return &variants[count]; }
    UnkVariant_l971ee8* Find(u64 key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &variants[i];
        return End();
    }
    UnkVariant_l971ee8* Get(u64 key) {
        UnkVariant_l971ee8* it = Find(key);
        return it == End() ? nullptr : it;
    }
};

static inline UnkAction_l971ee8* FindAction(UnkAnimationComponent* animation, u64 key) {
    return static_cast<UnkAction_l971ee8*>(fn_7101176d34(reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                                                         reinterpret_cast<void*>(key)));
}

static inline Vector3 Column(const Matrix44& m, int i) { return Vector3(m.m[i], m.m[4 + i], m.m[8 + i]); }

static inline bool Play(UnkState_l971ee8* self, const CStrId& name, bool flag) {
    return fn_7100972fd8(reinterpret_cast<UnkUnit1444_l972fd8*>(self), name, flag);
}

// Whether the link's action may start now.
static inline bool CanStart(UnkState_l971ee8* self) {
    return !fn_71010cab0c(self->movement) || fn_71011782ec(self->owner->animation, kTrack_l971ee8);
}

static inline bool IsSideMovement(base::reflection::ReflectedObject* movement) {
    return movement && fn_710009d50c(movement->refl_GetDynamicClass(), fn_71009b57c4());
}

// Whether the movement goes the way it faces.
static inline bool GoesForward(UnkMovement_l971ee8* movement) {
    return Dot(movement->facing, movement->Direction()) > 0.9f;
}

static inline Matrix44 Identity() {
    Matrix44 matrix;
    for (s32 i = 0; i < 16; ++i)
        matrix.m[i] = 0.0f;
    matrix.m[15] = 1.0f;
    matrix.m[10] = 1.0f;
    matrix.m[5] = 1.0f;
    matrix.m[0] = 1.0f;
    return matrix;
}

// Turns `matrix` by three angles.
static inline void Rotate(Matrix44* matrix, const Vector3& angles) {
    CopyMatrix(matrix, fn_71000127c8(fn_7100078e54(angles.x, angles.y, angles.z), *matrix));
}

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

// The unit normal of the cell side the link starts from, zero when it names none.
static inline Vector3 SideNormal(UnkNavMesh* mesh, const UnkLink_l971ee8& link) {
    if (link.side == 0xff)
        return Vector3(0.0f, 0.0f, 0.0f);
    UnkNavMeshSideSegment segment;
    segment.start.x = 0.0f;
    segment.start.y = 0.0f;
    segment.end.x = 0.0f;
    segment.end.y = 0.0f;
    segment.field_0x10 = -1.0f;
    UnkNavMeshCell* cell = fn_710027a33c(mesh, link.cell);
    {
        u8 side = link.side;
        fn_71002afea8(cell, &side, &segment);
    }
    UnkVec2Result normal = fn_7100125e78(reinterpret_cast<const UnkSegment2D*>(&segment));
    return Vector3(normal.x, normal.y, 0.0f);
}

// The action's motion over its whole length, every part.
static inline void Sample(UnkAction_l971ee8* action, UnkStruct_71007142e8* motion) {
    UnkMotionTracks* tracks = reinterpret_cast<UnkMotionTracks*>(action->variants);
    UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
    fn_7100b8b3bc(reinterpret_cast<UnkTimeline*>(action), motion, tracks, &flags.bits, 0.0f, action->frame_count);
}

// The motion's translation turned by `angles`.
static inline Vector3 MovedBy(const UnkStruct_71007142e8& motion, const Vector3& angles) {
    return fn_7100714d78(&motion.xform, reinterpret_cast<const Matrix44*>(&angles));
}

// The motion's matrix without its translation.
static inline Matrix44 RotationOf(const UnkStruct_71007142e8& motion) {
    Matrix44 rotation;
    CopyMatrix(&rotation, fn_710002614c(reinterpret_cast<const Matrix44*>(&motion.xform)));
    rotation.m[3] = 0.0f;
    rotation.m[7] = 0.0f;
    rotation.m[11] = 0.0f;
    return rotation;
}

bool fn_7100971ee8(UnkUnit1444_Event* state) {
    UnkState_l971ee8* self = reinterpret_cast<UnkState_l971ee8*>(state);
    UnkScopedFlag_l971ee8 starting(self->starting);
    if (!fn_71011782ec(self->owner->animation, kTrack_l971ee8) ||
        static_cast<UnkAction_l971ee8*>(fn_7101177d2c(self->owner->animation, kTrack_l971ee8))->field_0x14 != 0) {
        UnkTrackQuery query;
        query.cls = CCharClassIgnoreStartSmartLinkUseTrack::refl_GetClass();
        query.result = nullptr;
        query.value = -1.0f;
        fn_710117b08c(self->owner->animation, &query);
        if (query.result)
            return false;
    }

    UnkLink_l971ee8 link;
    if (self->has_stored)
        fn_71002b5c90(link.Object(), &self->stored);
    if (!self->has_stored || !link.IsComplete())
        return false;

    u8 snap = self->has_snap ? self->snap : 0;
    // The link's angles as seen from the way the movement goes.
    UnkMat4f frame =
        fn_7100079c60(&static_cast<const Vector3&>(self->movement->Direction()),
                      &static_cast<const Vector3&>(Column(self->owner->transform.GetMatrix(), 1)));
    fn_7100077bbc(&frame);
    Matrix44 relative =
        fn_71000127c8(fn_7100078314(reinterpret_cast<const Matrix44*>(&frame)), fn_7100078fc8(Vector3(link.angles)));
    Vector3 turn = fn_7100079b18(reinterpret_cast<Transform*>(&relative), 0.0f);

    bool turning = false;
    if (!IsNearZero(turn, 0.1f) && !fn_71010caa64(reinterpret_cast<UnkEnemyMovement_f*>(self->movement))) {
        if (self->turned) {
            self->owner->ai->snap = snap;
            self->owner->SetAngles(Vector3(link.angles), true);
        } else {
            UnkBufferString<0x100, g_inline_string_256_allocator_vtable> name;
            CRntString_AssignStrId(name.Str(), &link.name);
            CRntString_AppendCString(name.Str(), "_startturn");
            CStrId id(*name.Str(), true);
            UnkAnimationComponent* animation = self->owner->animation;
            if (animation && fn_7101176e78(reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                                           reinterpret_cast<void*>(id.data->Key()), nullptr)) {
                turning = Play(self, id, false);
                if (GoesForward(self->movement)) {
                    void* target = self->owner->field_0x298;
                    UnkTurnParams_l971ee8 params;
                    params.SetDirection(-self->movement->Direction());
                    fn_71006f4b0c(target, &params, 0);
                    self->movement->SetFacing(-self->movement->Direction());
                }
            } else {
                UnkAction_l971ee8* action = FindAction(self->owner->animation, link.name->Key());
                u8 in_place = self->has_in_place ? self->in_place : 0;
                UnkVariant_l971ee8* variant = nullptr;
                if (in_place && action)
                    variant = action->Get(0x4f403ef0516a1314);
                if (variant || (action && action->Get(0x812f56e120664fcf))) {
                    turning = Play(self, link.Name(), true);
                } else if (fabsf(turn.y) > 3.1f) {
                    if (GoesForward(self->movement)) {
                        void* target = self->owner->field_0x298;
                        UnkTurnParams_l971ee8 params;
                        params.SetDirection(-self->movement->Direction());
                        fn_71006f4b0c(target, &params, 0);
                        self->movement->SetFacing(-self->movement->Direction());
                    }
                    self->turned = self->movement->vf_0x340(false);
                } else {
                    self->field_0x1fd = true;
                }
            }
        }
    }

    bool allowed = true;
    bool ok = true;
    if (!turning) {
        if (CanStart(self)) {
            UnkAI_l971ee8* ai = self->owner->ai;
            bool refuse = true;
            allowed = !(ai->vf_0x278(&refuse) && refuse);
        }
        if (allowed) {
            ok = false;
            if (CanStart(self)) {
                CopyMatrix(&relative, fn_71000127c8(fn_7100078314(&self->owner->transform.GetMatrix()),
                                                    fn_7100078fc8(Vector3(link.angles))));
                turn = fn_7100079b18(reinterpret_cast<Transform*>(&relative), 0.0f);
                if ((IsNearZero(turn, 0.1f) || IsSideMovement(self->owner->movement)) &&
                    Play(self, link.Name(), false))
                    ok = true;
            }
        }
    }

    if (allowed && ok) {
        if (!IsSideMovement(self->owner->movement)) {
            if (turning) {
                // Still turning: the opposite way round, about the link's own up axis.
                Matrix44 rotation = Identity();
                fn_7100077a60(&rotation, link.angles.x, link.angles.y, link.angles.z);
                Matrix44 opposite;
                {
                    Vector3 side = -Column(rotation, 0);
                    Vector3 up = Column(rotation, 1);
                    Vector3 front = -Column(rotation, 2);
                    fn_71000769f0(&opposite, &side, &up, &front, g_unk_710164b31c);
                }
                self->owner->ai->snap = snap;
                self->owner->SetAngles(fn_7100076acc(reinterpret_cast<const Transform*>(&opposite)), true);
            } else {
                self->owner->ai->snap = snap;
                self->owner->SetAngles(Vector3(link.angles), true);
            }
        }

        UnkNavMesh* mesh = NavMeshManager()->navmesh;
        if (mesh && link.cell != 0xffff && link.end_cell != 0xffff) {
            f32 start_distance = 0.0f;
            f32 end_distance = 0.0f;
            if (self->owner->field_0x218) {
                start_distance = self->owner->ai->Offset(link.kind);
                end_distance = self->owner->ai->Offset(link.end_kind);
            }
            UnkSegment2D path(link.start, link.end);
            Vector3 normal = SideNormal(mesh, link);
            Vector3 start = Vector3(link.start.x, link.start.y, 0.0f) + normal * start_distance;
            if (link.field_0x40)
                self->start_offset = Vector3(0.0f, 0.0f, 0.0f);
            else
                self->start_offset = start - self->owner->transform.GetTranslation();

            UnkAction_l971ee8* action = nullptr;
            if (link.name != &g_string_pool->empty && self->owner && self->owner->animation)
                action = FindAction(self->owner->animation, link.name->Key());
            if (action) {
                // Follows the action and the ones after it, each from where the last one ends.
                Matrix44 heading = Identity();
                Rotate(&heading, link.angles);
                CVector2D point;
                fn_710007b430(&point, reinterpret_cast<const CVector3D*>(&start));
                CVector2D reached;
                while (action) {
                    UnkStruct_71007142e8 motion;
                    fn_71007142e8(&motion);
                    Sample(action, &motion);
                    Vector3 moved = MovedBy(motion, fn_7100079b18(reinterpret_cast<Transform*>(&heading), 0.0f));
                    reached.x = moved.x + point.x;
                    reached.y = moved.y + point.y;
                    point = reached;
                    CopyMatrix(&heading, fn_71000127c8(heading, RotationOf(motion)));
                    action = action->next != ~0ull ? FindAction(self->owner->animation, action->next) : nullptr;
                }

                CVector2D up;
                Vector3 axis = Column(heading, 1);
                fn_710007b430(&up, reinterpret_cast<const CVector3D*>(&axis));
                CVector2D stand = {reached.x - up.x * end_distance, reached.y - up.y * end_distance};
                self->end_offset = Vector3(link.end.x - stand.x, link.end.y - stand.y, 0.0f);
            }
        }

        if (!link.field_0x40) {
            if (UnkNavMesh* mesh = NavMeshManager()->navmesh) {
                SideNormal(mesh, link);
                self->owner->ai->Offset(link.kind);
            }
        }
    }
    return allowed & ok;
}
