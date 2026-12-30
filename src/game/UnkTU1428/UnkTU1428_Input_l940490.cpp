// CMorphBallMovement's unit: reads the player's input for this frame: the stick and the button events since the
// last one. Then sets which way the ball rolls and how fast, on a wall or ceiling from the edge it is on and the
// next one, starts a jump, and says when the ball is to be left.
#include <math.h>

#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/ActionInput.h"
#include "game/CAbilityOpticCamouflage.h"
#include "game/CActorComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU0.h"
#include "game/UnkTU101.h"
#include "game/UnkTU109.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/logic/collision/CCollider.h"
#include "game/malloc.h"
#include "reflected/CCharClassIgnoreConvertToSamusTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkMorphBall_fd88;
struct UnkSpeedBooster2_b67a2;
struct UnkJumpBall_l94a4c8;
struct UnkBallTunable_l9459b8;
struct UnkPolygon2D;
struct UnkPlayer;
struct UnkAbility;
struct UnkInputBall_l940490;
struct UnkStickOwner_l0db858;
extern UnkBallTunable_l9459b8 g_tunable_morph_ball_movement;
extern const CVector2D g_unk_71016478d0 __attribute__((visibility("hidden")));
extern const CVector2D g_unk_7101647920 __attribute__((visibility("hidden")));

void fn_710093fd88(UnkMorphBall_fd88* self, const u32* a, const u32* b, f32 speed);
void fn_710033e2c8(UnkSpeedBooster2_b67a2* self, f32 amount, const CVector2D* input);
UnkAbility* fn_7100df5308(UnkPlayer* self);
bool fn_71008723fc(void* input, u32 button);
bool fn_710094a4c8(UnkJumpBall_l94a4c8* self);
struct UnkBallJump_l94a6f4;
void fn_710094a6f4(UnkBallJump_l94a6f4* self);
void fn_71010db858(UnkStickOwner_l0db858* self, NamedQueue<ActionEvent>* events, f32 prev_x, f32 prev_y);
UnkSegment2D GetAdjacentPolygonEdgeAlongDirection(UnkPolygon2D* polygon, u32 vertex, const UnkVec2Result* dir, u32* a,
                                                  u32* b);

// The stick's direction, copied word by word like base::math::Vector3.
struct UnkBallStick_l940490 {
    f32 x, y;

    UnkBallStick_l940490(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkBallStick_l940490(const UnkBallStick_l940490& o) { *this = o; }
    UnkBallStick_l940490& operator=(const UnkBallStick_l940490& o) {
        ((a_u32*)this)[0] = ((const a_u32*)&o)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&o)[1];
        return *this;
    }
};

struct UnkBallStickLength_l940490 {
    f32 value;

    UnkBallStickLength_l940490(f32 v) : value(v) {}
    UnkBallStickLength_l940490(const UnkBallStickLength_l940490& o) { *this = o; }
    UnkBallStickLength_l940490& operator=(const UnkBallStickLength_l940490& o) {
        *(a_u32*)&value = *(const a_u32*)&o.value;
        return *this;
    }
};

// The stick: its direction and how far it is pushed.
struct UnkBallStickState_l940490 {
    UnkBallStick_l940490 direction;
    UnkBallStickLength_l940490 length;

    UnkBallStickState_l940490(const UnkBallStick_l940490& d, const UnkBallStickLength_l940490& l) : direction(d), length(l) {}
    UnkBallStickState_l940490& operator=(const UnkBallStickState_l940490& o) {
        direction = o.direction;
        length = o.length;
        return *this;
    }
    void Clear() {
        direction.x = 0.0f;
        direction.y = 0.0f;
        length.value = 0.0f;
    }
};

struct UnkBallInput_l940490 {
    u8 pad_0x0[0x9ec];
    UnkBallStickState_l940490 stick;  // 0x9ec
};

// A 2D vector copied component by component.
struct UnkBallVec_l940490 : CVector2D {
    UnkBallVec_l940490() {}
    UnkBallVec_l940490(f32 x_, f32 y_) {
        x = x_;
        y = y_;
    }
    UnkBallVec_l940490(const CVector2D& o) {
        x = o.x;
        y = o.y;
    }
    UnkBallVec_l940490(const UnkBallVec_l940490& o) {
        x = o.x;
        y = o.y;
    }
    UnkBallVec_l940490& operator=(const UnkBallVec_l940490& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

// A shape: slot 0x18 gives its kind.
struct UnkBallShape_l940490 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();
    u8 pad_0x8[0xa8 - 0x8];
};
// A collection of polygons (kind 0x10).
struct UnkBallPolygons_l940490 : UnkBallShape_l940490 {
    u8 polygons[0x48];  // 0xa8
};
// A box (kind 4).
struct UnkBallBox_l940490 : UnkBallShape_l940490 {
    CVector2D low;   // 0xa8
    CVector2D high;  // 0xb0
};

struct UnkBallCollider_l940490 {
    u8 pad_0x0[0x158];
    UnkBallShape_l940490* shape;  // 0x158
};

struct UnkBallHandle_l940490 : base::RefCounted {
    UnkBallCollider_l940490* collider;  // 0x10
};

struct UnkBallRef_l940490 {
    UnkBallHandle_l940490* ptr;

    UnkBallRef_l940490() : ptr(nullptr) {}
    ~UnkBallRef_l940490() {
        if (UnkBallHandle_l940490* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

inline UnkBallPolygons_l940490* AsPolygons_l940490(UnkBallShape_l940490* shape) {
    return shape->GetKind() == 0x10 ? static_cast<UnkBallPolygons_l940490*>(shape) : nullptr;
}
inline UnkBallBox_l940490* AsBox_l940490(UnkBallShape_l940490* shape) {
    return shape->GetKind() == 4 ? static_cast<UnkBallBox_l940490*>(shape) : nullptr;
}

// A collision hit (0x48 bytes).
struct UnkBallHit_l940490 {
    UnkBallRef_l940490 object;
    UnkBallRef_l940490 field_0x8;
    s32 id;  // 0x10; the polygon's handle, with the edge in the low half
    Vector3 point;
    Vector3 into;    // 0x20
    Vector3 normal;  // 0x2c
    f32 distance;    // 0x38
    u32 flags;
    u32 field_0x40;

    UnkBallHit_l940490()
        : id(-1), point(0.0f, 0.0f, 0.0f), into(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), distance(0.0f), flags(0),
          field_0x40(0) {}

    bool HasCollider() const { return object.ptr && object.ptr->collider; }
    UnkBallCollider_l940490* Collider() const { return object.ptr ? object.ptr->collider : nullptr; }
    UnkBallShape_l940490* Shape() const { return object.ptr->collider->shape; }
    u32 Edge() const { return id & 0xffff; }
};
static_assert(sizeof(UnkBallHit_l940490) == 0x48, "UnkBallHit_l940490 layout");

// The query's callback object: the closest hit so far and the query's origin.
struct UnkBallQuery_l940490 {
    void** vtable;
    UnkBallHit_l940490 hit;
    bool found;  // 0x50
    u8 pad_0x51[7];
    CVector3D origin;  // 0x58
    u64 field_0x68;

    explicit UnkBallQuery_l940490(CVector3D from) {
        vtable = g_unk_7101a20fa8 + 2;
        found = false;
        origin = from;
        field_0x68 = 0;
    }
    ~UnkBallQuery_l940490() { vtable = g_unk_7101a20ed8 + 2; }
};
static_assert(__builtin_offsetof(UnkBallQuery_l940490, field_0x68) == 0x68, "layout");

// What a cast goes along: from one point to another.
struct UnkBallCast_l940490 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkBallCast_l940490(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

struct UnkBallVertex_l940490 {
    CVector2D position;
    u32 material;
};

struct UnkBallPolygon_l940490 {
    UnkBallVertex_l940490* vertices;
    u32 count;  // 0x8
    u8 pad_0xc[0x20];
    u8 closed;  // 0x2c

    // An open polygon has one edge fewer than vertices.
    u32 EdgeCount() const { return count - (!closed & (count != 0)); }
    UnkSegment2D Edge(u32 i) const {
        return UnkSegment2D(vertices[i].position, (count - 1 == i ? vertices : &vertices[i + 1])->position);
    }
};

// A segment and its length, -1 until it is computed.
struct UnkBallSegment_l940490 {
    CVector2D start;
    CVector2D end;
    f32 length;

    UnkSegment2D* Segment() { return reinterpret_cast<UnkSegment2D*>(this); }
    // How far it goes along (x, y).
    f32 Along(f32 x, f32 y) const { return Dot(CVector2D{x, y}, end - start); }
};

struct UnkBallActorMovement_l940490 {
    void** vtable;

    UnkBallCollider_l940490* Collider() {
        return reinterpret_cast<UnkBallCollider_l940490* (*)(UnkBallActorMovement_l940490*)>(vtable[0x2a8 / 8])(this);
    }
};

struct UnkBallActor_l940490 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1d8 - 0x68];
    UnkBallInput_l940490* input;  // 0x1d8
    u8 pad_0x1e0[0x208 - 0x1e0];
    UnkBallActorMovement_l940490* movement;  // 0x208
    u8 pad_0x210[0x220 - 0x210];
    UnkAnimationComponent* animation;  // 0x220

    CVector3D Position() const { return CVector3D{x, y, z}; }
};

// The speed booster's state and the shinespark's (or what stands in for it).
struct UnkBallBoosterState_l940490 {
    u8 pad_0x0[0x10];
    s32 mode;  // 0x10
};
struct UnkBallBooster_l940490 {
    u8 pad_0x0[0x3a0];
    bool faces_right;  // 0x3a0
    u8 pad_0x3a1[0x17];
    UnkBallBoosterState_l940490* state;  // 0x3b8
};
struct UnkBallSpark_l940490 {
    u8 pad_0x0[0x20];
    UnkBallBoosterState_l940490* next;  // 0x20
    u8 pad_0x28[0xb4 - 0x28];
    s32 mode;  // 0xb4

    bool IsActive() const {
        s32 m = mode;
        if (m == 7) {
            if (!next)
                return false;
            m = next->mode;
        }
        return m == 6;
    }
};

struct UnkBallTunables_l940490 {
    u8 pad_0x0[0x3c];
    s32 field_0x3c;
};
struct UnkBallOpticTunables_l940490 {
    u8 pad_0x0[0x38];
    s32 mode;  // 0x38
};
struct UnkBallPlayerTunables_l940490 {
    u8 pad_0x0[0x3d];
    bool field_0x3d;
    u8 pad_0x3e[0x58 - 0x3e];
    f32 longest_hold;  // 0x58
};

enum { kPressed_l940490 = 1, kHeld_l940490 = 2, kLetGo_l940490 = 3 };  // an event's phase

// A point projected into the plane.
struct UnkBallPoint_l940490 : CVector2D {
    explicit UnkBallPoint_l940490(const CVector3D& v) { fn_710007b430(this, &v); }
};

struct UnkInputBall_l940490 {
    void** vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkBallActor_l940490* actor;  // 0x30
    u8 pad_0x38[8];
    CVector3D wanted;  // 0x40
    u8 pad_0x4c[0x58 - 0x4c];
    CVector3D facing;  // 0x58
    u8 pad_0x64[0x7c - 0x64];
    f32 speed;  // 0x7c
    u8 pad_0x80[0x10c - 0x80];
    CVector3D field_0x10c;
    u8 pad_0x118[0x128 - 0x118];
    UnkBallHit_l940490 floor;  // 0x128
    u8 pad_0x170[0x3a8 - 0x170];
    bool grounded;  // 0x3a8
    u8 pad_0x3a9[0x3cc - 0x3a9];
    u32 mask;  // 0x3cc
    u8 pad_0x3d0[0x6e8 - 0x3d0];
    UnkBallStickState_l940490 stick;  // 0x6e8
    u8 pad_0x6f4[0x7e4 - 0x6f4];
    bool field_0x7e4;
    u8 pad_0x7e5[0x2288 - 0x7e5];
    s32 mode;  // 0x2288
    u8 pad_0x228c[0x22c0 - 0x228c];
    ActionListener listener;  // 0x22c0; the actions since the last frame
    Vector3 direction;  // 0x2310
    f32 push;             // 0x231c
    u8 pad_0x2320[0x23b0 - 0x2320];
    bool field_0x23b0;
    u8 pad_0x23b1;
    bool field_0x23b2;
    u8 pad_0x23b3;
    f32 field_0x23b4;
    f32 buffered_jump;  // 0x23b8
    u8 pad_0x23bc[8];
    CVector2D field_0x23c4;
    u8 pad_0x23cc[0x23d6 - 0x23cc];
    bool field_0x23d6;
    bool field_0x23d7;
    bool field_0x23d8;
    u8 pad_0x23d9[0x2428 - 0x23d9];
    UnkBallPolygons_l940490* polygons;    // 0x2428
    UnkBallPolygon_l940490* polygon;      // 0x2430
    s32 edge;                             // 0x2438
    u8 pad_0x243c[4];
    UnkBallSegment_l940490 segment;       // 0x2440
    UnkBallSegment_l940490 next_segment;  // 0x2454
    Vector3 next_normal;                  // 0x2468
    Vector3 normal;                       // 0x2474
    u8 pad_0x2480[9];
    bool field_0x2489;
    bool field_0x248a;
    u8 pad_0x248b[0x2498 - 0x248b];
    bool turned_x;       // 0x2498
    bool turned_y;       // 0x2499
    u8 pad_0x249a[2];
    UnkBallStick_l940490 axis;       // 0x249c; what the ball goes by
    UnkBallStick_l940490 raw_axis;   // 0x24a4; what the stick says
    CVector2D last_axis;  // 0x24ac
    f32 since_change;     // 0x24b4
    f32 since_x;          // 0x24b8
    f32 since_y;          // 0x24bc
    bool field_0x24c0;
    u8 pad_0x24c1[3];
    Vector3 last_direction;  // 0x24c4
    u8 pad_0x24d0[0x2530 - 0x24d0];
    s32 leave_state;  // 0x2530
    u8 pad_0x2534[4];
    bool landed;  // 0x2538
    bool field_0x2539;
    bool field_0x253a;
    u8 pad_0x253b[0x2542 - 0x253b];
    bool boosting;  // 0x2542
    u8 pad_0x2543[0x2630 - 0x2543];
    bool field_0x2630;
    bool field_0x2631;
    u8 pad_0x2632[0x2644 - 0x2632];
    bool field_0x2644;
    u8 pad_0x2645[3];
    f32 field_0x2648;
    bool field_0x264c;

    void TakeHit(UnkBallHit_l940490* hit) {
        reinterpret_cast<void (*)(UnkInputBall_l940490*, UnkBallHit_l940490*)>(vtable[0x218 / 8])(this, hit);
    }
    bool IsOnWall() const {
        switch (mode) {
        case 2:
        case 4:
        case 5:
            return true;
        default:
            return false;
        }
    }
    // Whether the hit is one the movement passes over.
    inline bool Ignores(UnkBallHit_l940490* hit) {
        u64 result = 0;
        return fn_71010d9638(reinterpret_cast<UnkMove_b152*>(this), reinterpret_cast<UnkHitInfo_b152*>(hit), &result);
    }
    bool Cast(UnkTree* tree, const UnkBallCast_l940490& cast, UnkBallQuery_l940490* query) const {
        return fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&cast), query, 2);
    }
    // Ends what keeps the ball as it is (field_0x2644) when it stands still or turns.
    void ResetWhenStillOrTurned() {
        if (field_0x2644 && (speed == 0.0f || turned_x)) {
            field_0x2644 = false;
            leave_state = 0;
            field_0x2648 = -1.0f;
        }
    }
    // How far the stick is pushed along the axis it is pushed along most.
    f32 AxisSpeed() const {
        f32 x = fabsf(axis.x);
        f32 y = fabsf(axis.y);
        return x > y ? x : y;
    }
    void SetSegment(const UnkSegment2D& edge) { fn_7100125b44(segment.Segment(), &edge); }
    void SetNextSegment(const UnkSegment2D& edge) { fn_7100125b44(next_segment.Segment(), &edge); }
    void SetNextNormal() {
        UnkVec2Result n = fn_7100125e78(next_segment.Segment());
        next_normal = Vector3(n.x, n.y, 0.0f);
    }
};
static_assert(__builtin_offsetof(UnkInputBall_l940490, floor) == 0x128, "layout");
static_assert(__builtin_offsetof(UnkInputBall_l940490, direction) == 0x2310, "layout");
static_assert(__builtin_offsetof(UnkInputBall_l940490, field_0x23d6) == 0x23d6, "layout");
static_assert(__builtin_offsetof(UnkInputBall_l940490, normal) == 0x2474, "layout");
static_assert(__builtin_offsetof(UnkInputBall_l940490, last_direction) == 0x24c4, "layout");
static_assert(__builtin_offsetof(UnkInputBall_l940490, field_0x264c) == 0x264c, "layout");

inline f32 Sign_l940490(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

inline f32 LengthSq_l940490(const Vector3& v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

// The direction along the x axis, of about unit length (kept finite at zero).
inline Vector3 Along_l940490(f32 x) {
    const Vector3 v(x, 0.0f, 0.0f);
    const f32 inv = 1.0f / (sqrtf(LengthSq_l940490(v)) + 0.0001f);
    return Vector3(v.x * inv, v.y * inv, v.z * inv);
}

inline bool IsPushed_l940490(f32 v) {
    return v > 0.0f || v < 0.0f;
}

inline bool IsNearZero_l940490(const CVector2D& v, const f32& tolerance) {
    if (v.x - tolerance > 0.0f || v.x + tolerance < 0.0f)
        return false;
    return !(v.y + tolerance < 0.0f || v.y - tolerance > 0.0f);
}

inline const UnkBallPlayerTunables_l940490& PlayerTunables_l940490() {
    return reinterpret_cast<const UnkBallPlayerTunables_l940490&>(g_tunable_player_movement);
}
inline const UnkBallTunables_l940490& BallTunables_l940490() {
    return reinterpret_cast<const UnkBallTunables_l940490&>(g_tunable_morph_ball_movement);
}

// Whether the camouflage is on and set to keep the player from moving.
inline bool IsStoppedByCamouflage_l940490() {
    return reinterpret_cast<const UnkBallOpticTunables_l940490&>(g_tunable_ability_optic_camouflage).mode == 1 &&
           fn_7100df5740(g_unk_7101d47310);
}

inline bool CanJump_l940490() {
    if (reinterpret_cast<const UnkBallOpticTunables_l940490&>(g_tunable_ability_optic_camouflage).mode == 1)
        return !fn_7100df5740(g_unk_7101d47310);
    return true;
}

inline UnkManager* AreaManager_l940490() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

// Whether the shape, placed by the matrix, touches anything.
inline bool Touches_l940490(UnkTree* tree, u32 mask, UnkBallShape_l940490* shape, const UnkMatrix44_7100078c9c& m) {
    return QueryCollisionTreeForTransformedShapeOverlaps(tree, mask, reinterpret_cast<UnkShape*>(shape),
                                                         reinterpret_cast<const UnkMtx44*>(&m), nullptr, 0);
}

inline Vector3 Sideways_l940490(const Vector3& v, f32 x) {
    return Vector3(v.x + x, v.y + 0.0f, v.z + 0.0f);
}

inline CVector3D Translation_l940490(const base::math::Matrix44& m) {
    return CVector3D{m.m[3], m.m[7], m.m[11]};
}

inline bool IsSame_l940490(const Vector3& a, const Vector3& b) {
    return fabsf(a.x - b.x) < 1e-5f && fabsf(a.y - b.y) < 1e-5f && fabsf(a.z - b.z) < 1e-5f;
}

// CLEANUP(steering): barrier: four empty ones after `speed` take its absolute value before the direction is stored
void fn_7100940490(UnkInputBall_l940490* self, f32 dt) {
    if (self->boosting) {
        self->boosting = false;
        return;
    }
    if (BallTunables_l940490().field_0x3c != 2)
        self->field_0x253a = false;

    UnkBallStick_l940490 stick(0.0f, 0.0f);
    UnkBallStickLength_l940490 stick_length(0.0f);
    if (const UnkBallInput_l940490* input = self->actor->input) {
        stick = input->stick.direction;
        stick_length = input->stick.length;
    }
    const bool held_back = !PlayerTunables_l940490().field_0x3d && self->field_0x7e4 && !fn_7100df5740(g_unk_7101d47310);

    bool blocked = false;
    if (UnkBallBooster_l940490* booster = reinterpret_cast<UnkBallBooster_l940490*>(
            fn_7100df5928(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310)))) {
        fn_710033e2c8(reinterpret_cast<UnkSpeedBooster2_b67a2*>(booster), stick_length.value,
                      reinterpret_cast<const CVector2D*>(&stick));
        if (booster->state && booster->state->mode == 3) {
            if (self->grounded) {
                blocked = true;
            } else {
                const CVector2D& facing = booster->faces_right ? g_unk_71016478d0 : g_unk_7101647920;
                blocked = stick.x * facing.x + stick.y * facing.y >= 0.0f;
            }
        }
    }
    if (UnkBallSpark_l940490* spark = reinterpret_cast<UnkBallSpark_l940490*>(
            fn_7100df5308(reinterpret_cast<UnkPlayer*>(g_unk_7101d47310)))) {
        if (spark->IsActive())
            blocked = true;
    }
    if (blocked) {
        stick = UnkBallStick_l940490(0.0f, 0.0f);
        stick_length = UnkBallStickLength_l940490(0.0f);
    }
    if (stick.y <= 0.0f)
        self->field_0x2630 = true;

    UnkBallInput_l940490* pad = self->actor->input;
    const bool listens = pad && !fn_710087238c(reinterpret_cast<UnkInputComponent*>(pad));
    if (listens) {
        self->since_change += dt;
        self->since_x += dt;
        self->since_y += dt;
    }
    ActionListener& events = self->listener;
    const bool has_events = events.count != 0;
    if (!listens)
        events.count = 0;
    else if (has_events)
        self->landed = false;
    fn_71010db858(reinterpret_cast<UnkStickOwner_l0db858*>(self), &events, self->raw_axis.x, self->raw_axis.y);

    u64 i = 0;
    bool stop = false;
    bool jump_changed = false;
    bool changed = false;
    bool leave = false;
    bool jump = false;
    for (; i < events.count; ++i) {
        const ActionEvent& event = events.items[i];
        if (self->mode == 3 && event.action != EInputAction::Aim)
            continue;
        switch (event.phase) {
        case kPressed_l940490:
            switch (event.action) {
            case EInputAction::LoosingInputs:
                self->field_0x23d6 = true;
                self->field_0x23c4 = CVector2D{0.0f, 0.0f};
                self->field_0x23d7 = false;
                self->field_0x23d8 = false;
                if (self->mode != 3)
                    self->speed = 0.0f;
                self->since_change = 0.0f;
                self->stick.Clear();
                self->wanted = CVector3D{0.0f, 0.0f, 0.0f};
                self->field_0x10c = CVector3D{0.0f, 0.0f, 0.0f};
                self->field_0x23c4 = CVector2D{0.0f, 0.0f};
                self->axis = UnkBallStick_l940490(0.0f, 0.0f);
                self->raw_axis = UnkBallStick_l940490(0.0f, 0.0f);
                self->field_0x23b0 = true;
                self->field_0x2489 = true;
                self->field_0x248a = true;
                break;
            case EInputAction::MoveX:
                self->turned_x = true;
                self->since_x = 0.0f;
                self->field_0x24c0 = self->axis.y == 0.0f;
                break;
            case EInputAction::MoveY:
                self->turned_y = true;
                self->since_y = 0.0f;
                self->field_0x24c0 = self->axis.x == 0.0f;
                break;
            case EInputAction::Jump:
                jump |= CanJump_l940490() & !held_back;
                break;
            case EInputAction::Aim:
                self->field_0x2539 = true;
                break;
            case EInputAction::Convert: {
                UnkAnimationComponent* animation = self->actor->animation;
                leave = animation
                            ? !fn_710117b348(animation, CCharClassIgnoreConvertToSamusTrack::refl_GetClass())
                            : true;
                break;
            }
            default:
                break;
            }
            break;
        case kHeld_l940490:
            if (self->mode == 1)
                jump_changed |= event.action == EInputAction::Jump;
            switch (event.action) {
            case EInputAction::Aim:
                if (!self->field_0x253a) {
                    self->landed = false;
                    if (self->field_0x248a)
                        self->field_0x2539 = true;
                }
                break;
            case EInputAction::MoveX: {
                f32 before = self->raw_axis.x;
                if (IsPushed_l940490(before) && IsPushed_l940490(event.value) &&
                    Sign_l940490(before) != Sign_l940490(event.value)) {
                    self->turned_x = true;
                    self->last_direction = self->direction;
                    self->since_change = 0.0f;
                }
                self->raw_axis.x = event.value;
                if (self->field_0x2489 || !self->IsOnWall() || (self->turned_x && fabsf(event.value) >= 0.75f)) {
                    self->axis.x = event.value;
                    self->turned_x = false;
                    changed = true;
                }
                break;
            }
            case EInputAction::MoveY: {
                f32 before = self->raw_axis.y;
                if (IsPushed_l940490(before) && IsPushed_l940490(event.value) &&
                    Sign_l940490(before) != Sign_l940490(event.value)) {
                    self->turned_y = true;
                    self->last_direction = self->direction;
                    self->since_change = 0.0f;
                }
                self->raw_axis.y = event.value;
                if (self->field_0x2489 || (self->turned_y && fabsf(event.value) >= 0.75f)) {
                    self->axis.y = event.value;
                    changed = true;
                    self->turned_y = false;
                }
                break;
            }
            case EInputAction::Convert:
                stop = true;
                break;
            default:
                break;
            }
            break;
        case kLetGo_l940490:
            switch (event.action) {
            case EInputAction::Aim:
                self->field_0x2539 = false;
                break;
            case EInputAction::MoveX:
                self->last_direction = self->direction;
                self->axis.x = 0.0f;
                self->since_change = 0.0f;
                self->raw_axis.x = 0.0f;
                changed = true;
                break;
            case EInputAction::MoveY:
                self->last_direction = self->direction;
                self->axis.y = 0.0f;
                self->since_change = 0.0f;
                self->raw_axis.y = 0.0f;
                changed = true;
                break;
            default:
                break;
            }
            break;
        }
    }
    events.count = 0;
    self->field_0x2489 = false;
    self->field_0x248a = false;

    if (self->buffered_jump > 0.0f && self->grounded &&
        (!self->actor->input || !fn_71008723fc(self->actor->input, static_cast<u32>(EInputAction::Jump)))) {
        jump = true;
        self->buffered_jump = 0.0f;
    }
    if (jump) {
        if (fn_710094a4c8(reinterpret_cast<UnkJumpBall_l94a4c8*>(self)))
            fn_710094a6f4(reinterpret_cast<UnkBallJump_l94a6f4*>(self));
        else if (!self->grounded)
            self->buffered_jump = PlayerTunables_l940490().longest_hold;
    }

    if (blocked) {
        self->field_0x2631 = true;
        self->last_direction = self->direction;
        self->axis = UnkBallStick_l940490(0.0f, 0.0f);
        self->since_change = 0.0f;
        self->raw_axis.x = 0.0f;
        changed = false;
    } else if (self->field_0x2631) {
        changed = true;
        self->field_0x2631 = false;
    }

    if (BallTunables_l940490().field_0x3c == 2) {
        const bool sticks = self->field_0x253a;
        if (self->boosting || (stop | !sticks)) {
            if (sticks) {
                self->landed = false;
                if (self->field_0x248a)
                    self->field_0x2539 = true;
            }
        } else {
            fn_7100df31b8(g_unk_7101d47310, true, false, 2, g_empty_str_id, false);
        }
    }
    if (held_back) {
        changed = true;
        self->field_0x2631 = true;
        self->direction = Vector3(0.0f, 0.0f, 0.0f);
        self->last_direction = Vector3(0.0f, 0.0f, 0.0f);
        self->axis = UnkBallStick_l940490(0.0f, 0.0f);
        self->since_change = 0.0f;
        self->raw_axis.x = 0.0f;
    }
    if (!jump_changed) {
        self->field_0x23b2 = false;
        self->field_0x23b4 = 0.0f;
    }
    if (self->field_0x264c) {
        changed = true;
        self->field_0x264c = false;
    }

    UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
    UnkTree* tree = collision ? static_cast<UnkTree*>(collision->field_0x820) : nullptr;
    if (changed) {
        f32 speed;
        if (self->IsOnWall()) {
            // Which way along the wall: `along` is how far the wanted way goes the edge's own.
            const f32 axis_x = self->axis.x;
            const f32 axis_y = self->axis.y;
            const f32 same_way = axis_x * self->last_axis.x + axis_y * self->last_axis.y;
            f32 tangent_y = 0.0f;
            f32 tangent_x = 1.0f;
            if (self->floor.HasCollider()) {
                tangent_x = -self->floor.into.y;
                tangent_y = self->floor.into.x;
            }
            f32 way_y;
            f32 way_x;
            f32 along;
            if (same_way < -0.5f && self->since_change < 0.2f && LengthSq_l940490(self->last_direction) > 0.0f) {
                // Turned round just now: back the way it came.
                along = -self->last_direction.x;
                self->last_direction.x = along;
                way_x = tangent_x * along;
                way_y = tangent_y * along;
                speed = fabsf(along);
            } else {
                along = axis_x * tangent_x + axis_y * tangent_y;
                speed = self->AxisSpeed();
                way_x = axis_x;
                way_y = axis_y;
            }

            UnkBallQuery_l940490 ahead(self->actor->Position());
            bool same_surface = true;
            if (!IsNearZero_l940490(UnkBallVec_l940490(way_x, way_y), g_unk_7101647774)) {
                CVector2D unit = {way_x, way_y};
                Normalize(unit);
                const UnkBallVec_l940490 offset(unit.x * 41.5f, unit.y * 41.5f);
                UnkBallPoint_l940490 from(self->actor->Position());
                from.x = offset.x + from.x;
                from.y = offset.y + from.y;
                if (self->Cast(tree,
                               UnkBallCast_l940490(
                                   from, UnkBallVec_l940490(unit.x * 50.0f, unit.y * 50.0f) + from - offset),
                               &ahead))
                    same_surface = self->floor.HasCollider() &&
                                   AsPolygons_l940490(self->floor.Shape()) == AsPolygons_l940490(ahead.hit.Shape());
            }
            if (!same_surface && !self->Ignores(&ahead.hit)) {
                tangent_x = -ahead.hit.into.y;
                tangent_y = ahead.hit.into.x;
                along = way_x * tangent_x + way_y * tangent_y;
                speed = self->AxisSpeed();
                self->TakeHit(&ahead.hit);
            }

            if (fabsf(along) < 0.001f && speed != 0.0f) {
                if (same_way > 0.5f && LengthSq_l940490(self->last_direction) > 0.0f) {
                    along = self->last_direction.x;
                    speed = fabsf(along);
                } else if (!self->floor.HasCollider()) {
                    const f32 x = self->axis.x > 0.0f ? self->axis.x : self->axis.y;
                    self->direction = Along_l940490(x);
                    speed = fabsf(x);
                    // Keep the absolute value ahead of the three stores, as the original has it.
                    asm("" : : "X"(speed)); asm("" : : "X"(speed)); asm("" : : "X"(speed)); asm("" : : "X"(speed));
                } else if (UnkBallPolygons_l940490* polygons = AsPolygons_l940490(self->floor.Shape())) {
                    // On a polygon: along the edge it is on, or the next one.
                    UnkBallQuery_l940490 side(self->actor->Position());
                    bool forward = true;
                    {
                        UnkBallVec_l940490 offset(tangent_x * 41.5f, tangent_y * 41.5f);
                        UnkBallPoint_l940490 from(self->actor->Position());
                        from.x = offset.x + from.x;
                        from.y = offset.y + from.y;
                        UnkBallVec_l940490 reach(tangent_x * 50.0f, tangent_y * 50.0f);
                        UnkBallCast_l940490 to_front(from, reach + from - offset);
                        if (!self->Cast(tree, to_front, &side)) {
                            const UnkBallVec_l940490 twice = offset + offset;
                            from.x = from.x - twice.x;
                            from.y = from.y - twice.y;
                            UnkBallCast_l940490 to_back(from, offset + (from - reach));
                            forward = self->Cast(tree, to_back, &side);
                        }
                    }
                    UnkBallPolygon_l940490* polygon = reinterpret_cast<UnkBallPolygon_l940490*>(
                        ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(polygons->polygons), self->floor.id));
                    if (polygon) {
                        const u32 edge = self->floor.Edge();
                        if (polygon->EdgeCount() <= edge) {
                            self->polygon = nullptr;
                            self->polygons = nullptr;
                            self->edge = -1;
                            self->field_0x2489 = true;
                            return;
                        }
                        self->SetSegment(polygon->Edge(edge));
                        UnkVec2Result normal = fn_7100125e78(self->segment.Segment());
                        self->normal = Vector3(normal.x, normal.y, 0.0f);
                        bool taken = false;
                        if (side.found) {
                            UnkBallPolygons_l940490* other = AsPolygons_l940490(side.hit.Shape());
                            if (((other != nullptr) & forward) && !self->Ignores(&side.hit)) {
                                self->TakeHit(&side.hit);
                                self->SetNextSegment(fn_710012436c(
                                    reinterpret_cast<const UnkPolygonCollection2D*>(other->polygons), side.hit.id));
                                self->SetNextNormal();
                                taken = true;
                            }
                        }
                        if (!taken) {
                            UnkBallQuery_l940490 right(self->actor->Position());
                            UnkBallQuery_l940490 left(self->actor->Position());
                            UnkBallPoint_l940490 center(self->actor->Position());
                            UnkBallVec_l940490 far(tangent_x * 400.0f, tangent_y * 400.0f);
                            UnkBallCast_l940490 to_right(center, far + center);
                            bool on_right = self->Cast(tree, to_right, &right);
                            UnkBallCast_l940490 to_left(center, center - far);
                            bool on_left = self->Cast(tree, to_left, &left);
                            if (on_right || on_left) {
                                if (on_right && on_left) {
                                    if (right.hit.distance < left.hit.distance)
                                        on_left = false;
                                    else
                                        on_right = false;
                                }
                                if (on_right) {
                                    const CVector3D& point = reinterpret_cast<const CVector3D&>(right.hit.point);
                                    self->next_normal = right.hit.normal;
                                    const f32 y = self->next_normal.y;
                                    const f32 x = self->next_normal.x;
                                    UnkBallPoint_l940490 p(point);
                                    self->SetNextSegment(UnkSegment2D(CVector2D{p.x - y, p.y + x}, CVector2D{p.x + y, p.y - x}));
                                }
                                if (on_left) {
                                    const CVector3D& point = reinterpret_cast<const CVector3D&>(left.hit.point);
                                    self->next_normal = left.hit.normal;
                                    UnkBallPoint_l940490 p(point);
                                    const f32 y = self->next_normal.y;
                                    const f32 x = self->next_normal.x;
                                    self->SetNextSegment(UnkSegment2D(CVector2D{p.x - y, x + p.y}, CVector2D{y + p.x, p.y - x}));
                                }
                            } else {
                                // Nothing on either side: the first edge that turns, from the nearer end.
                                const CVector2D touched = {self->floor.point.x, self->floor.point.y};
                                CVector2D to_start = self->segment.start - touched;
                                CVector2D to_end = self->segment.end - touched;
                                const CVector2D& toward = LengthSq(to_start) < LengthSq(to_end) ? to_start : to_end;
                                u32 end;
                                u32 next = edge;
                                do {
                                    self->SetNextSegment(GetAdjacentPolygonEdgeAlongDirection(
                                        reinterpret_cast<UnkPolygon2D*>(polygon), next,
                                        reinterpret_cast<const UnkVec2Result*>(&toward), &next, &end));
                                    self->SetNextNormal();
                                } while (IsSame_l940490(self->next_normal, self->normal) && next != edge);
                            }
                        }
                        along = self->next_segment.Along(way_x, way_y);
                        if (!(same_surface || forward))
                            along = -along;
                        if (along == 0.0f && !same_surface && forward)
                            along = self->segment.Along(way_x, way_y);
                        speed = along == 0.0f ? 0.0f : self->AxisSpeed();
                    }
                } else {
                    UnkBallQuery_l940490 right(self->actor->Position());
                    UnkBallQuery_l940490 left(self->actor->Position());
                    UnkBallPoint_l940490 center(self->actor->Position());
                    UnkBallVec_l940490 far(tangent_x * 400.0f, tangent_y * 400.0f);
                    UnkBallCast_l940490 to_right(center, far + center);
                    bool on_right = self->Cast(tree, to_right, &right);
                    UnkBallCast_l940490 to_left(center, center - far);
                    bool on_left = self->Cast(tree, to_left, &left);
                    if (on_right || on_left) {
                        if (on_right && on_left) {
                            if (right.hit.distance < left.hit.distance)
                                on_left = false;
                            else
                                on_right = false;
                        }
                        if (on_right) {
                            const CVector3D& point = reinterpret_cast<const CVector3D&>(right.hit.point);
                            self->next_normal = right.hit.normal;
                            const f32 y = self->next_normal.y;
                            const f32 x = self->next_normal.x;
                            UnkBallPoint_l940490 p(point);
                            self->SetNextSegment(UnkSegment2D(CVector2D{p.x - y, p.y + x}, CVector2D{p.x + y, p.y - x}));
                        }
                        if (on_left) {
                            const CVector3D& point = reinterpret_cast<const CVector3D&>(left.hit.point);
                            self->next_normal = left.hit.normal;
                            UnkBallPoint_l940490 p(point);
                            const f32 y = self->next_normal.y;
                            const f32 x = self->next_normal.x;
                            self->SetNextSegment(UnkSegment2D(CVector2D{p.x - y, x + p.y}, CVector2D{y + p.x, p.y - x}));
                        }
                        along = self->next_segment.Along(way_x, way_y);
                        speed = along == 0.0f ? 0.0f : self->AxisSpeed();
                    } else {
                        if (UnkBallBox_l940490* box = AsBox_l940490(self->floor.Shape())) {
                            // On a box: towards the end of its side that is farther.
                            UnkBallPoint_l940490 origin(
                                Translation_l940490(fn_7100d36a2c(reinterpret_cast<UnkShape*>(self->floor.Collider()))));
                            CVector2D high = box->high;
                            high.x += origin.x;
                            high.y += origin.y;
                            CVector2D low = box->low;
                            low.x += origin.x;
                            low.y += origin.y;
                            UnkBallPoint_l940490 n(reinterpret_cast<const CVector3D&>(self->floor.normal));
                            const f32 out = way_x * n.x + way_y * n.y;
                            const f32 side = Dot(n, CVector2D{-1.0f, 0.0f});
                            if (side > 0.8f || side < -0.8f) {
                                if (fabsf(low.y - self->floor.point.y) < fabsf(high.y - self->floor.point.y))
                                    along = -(out * Sign_l940490(Dot(n, CVector2D{-1.0f, 0.0f})));
                                else
                                    along = out * Sign_l940490(Dot(n, CVector2D{-1.0f, 0.0f}));
                            } else {
                                const f32 up = Dot(n, CVector2D{0.0f, -1.0f});
                                if (fabsf(low.x - self->floor.point.x) < fabsf(high.x - self->floor.point.x))
                                    along = -(out * Sign_l940490(Dot(n, CVector2D{0.0f, -1.0f})));
                                else
                                    along = out * Sign_l940490(up);
                            }
                        } else {
                            along = self->segment.Along(way_x, way_y);
                            speed = along == 0.0f ? 0.0f : self->AxisSpeed();
                        }
                    }
                }
            }
            if (way_x * way_x + way_y * way_y > 0.0f) {
                self->last_axis.x = axis_x;
                self->last_axis.y = axis_y;
            }
            self->direction = Along_l940490(speed * Sign_l940490(along));
        } else {
            self->direction = Along_l940490(self->axis.x);
            speed = fabsf(self->axis.x);
        }

        self->push = speed > 0.1f ? (speed > 0.7f ? 1.0f : 0.5f) : 0.0f;
        if (IsStoppedByCamouflage_l940490())
            self->push = 0.0f;
        const u32* wanted = reinterpret_cast<const u32*>(&self->direction);
        fn_710093fd88(reinterpret_cast<UnkMorphBall_fd88*>(self), wanted,
                      speed > 0.3f ? wanted : reinterpret_cast<const u32*>(&self->facing), self->push);
        self->stick = UnkBallStickState_l940490(stick, stick_length);
    } else {
        self->stick.Clear();
    }

    self->ResetWhenStillOrTurned();
    if (!leave && !self->field_0x2644)
        return;

    if (self->speed == 0.0f) {
        if (self->mode != 3 && fn_710024fbc8(self))
            self->leave_state = 2;
        return;
    }
    if (!leave) {
        // Only when there is no room on both sides of where the ball is to end.
        if (!self->field_0x2644 || fn_7100eef674(AreaManager_l940490()))
            return;
        Vector3 position(0.0f, 0.0f, 0.0f);
        if (!fn_7100df34c8(g_unk_7101d47310, &position, nullptr, nullptr, nullptr, false, false))
            return;
        UnkBallActor_l940490* player = reinterpret_cast<UnkBallActor_l940490*>(fn_7100defcd4(g_unk_7101d47310));
        UnkBallCollider_l940490* collider = player->movement->Collider();
        UnkBallShape_l940490* shape = collider ? collider->shape : nullptr;
        const u32 mask = self->mask;
        if (Touches_l940490(tree, mask, shape, BuildTranslationMatrixFromVec3(Sideways_l940490(position, -50.0f))) &&
            Touches_l940490(tree, mask, shape, BuildTranslationMatrixFromVec3(Sideways_l940490(position, 50.0f))))
            return;
    }
    if (self->mode != 3 && fn_710024fbc8(self))
        self->leave_state = 3;
}

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
