// Unit 1118 (UnkTU1118.h): starts following a path: picks the part to begin at and, unless the owner is close
// enough to it, plans a way there over the navigation mesh into the state's own path, which is followed
// first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkNavMeshPath.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU1118.h"
#include "game/UnkTU2568.h"
#include "game/UnkTU357.h"
#include "game/UnkTU376.h"
#include "game/UnkTU55.h"
#include "game/UnkVec3fOps.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkAIStateSelect_b0169;
struct UnkFollow_l6fdd9c;
struct UnkGivenList_l6ff05c;
struct UnkListObject_b0169;
struct UnkNavMeshPathPos;
struct UnkPickState_l6ff05c;
struct UnkPlaneDir_l6fec80;
struct UnkSelector_l6fec80;
bool fn_71006fe16c(UnkAIStateSelect_b0169* self, s32 index);
void fn_71006fdd9c(UnkFollow_l6fdd9c* self);
s32 fn_71006fec80(UnkSelector_l6fec80* self, UnkListObject_b0169* list, s32 index, const s32* mode,
                  const UnkPlaneDir_l6fec80* wanted);
s32 fn_71006ff05c(UnkPickState_l6ff05c* self, UnkGivenList_l6ff05c* given, const Vector3* angle);
void fn_71002ac2f4(void* point);
void fn_71002ac624(UnkNavMeshPath* self, u16 a, u8 b, const UnkNavMeshPathPos* pos, const UnkObject_0x100* data,
                   bool f0, bool f1);

// No part.
constexpr s32 kNoPart_l6fc7c4 = -0x7fffffff;

struct UnkFollowedPath_l6fc7c4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual bool IsActive();  // 0x20
};

// The data a path point carries.
struct UnkPointData_l6fc7c4 {
    u32 field_0x0[0x40];

    UnkPointData_l6fc7c4() { fn_71002b57bc(reinterpret_cast<UnkObject_0x100*>(this)); }
    UnkPointData_l6fc7c4(const UnkPointData_l6fc7c4& other) {
        fn_71002b58c0(reinterpret_cast<UnkObject_0x100*>(this), reinterpret_cast<const UnkObject_0x100*>(&other));
    }
};

// Where a path point lies on the mesh (copied as three bytes).
struct UnkPointPlace_l6fc7c4 {
    u16 cell;
    u8 side;

    UnkPointPlace_l6fc7c4(const UnkPointPlace_l6fc7c4& other) { __builtin_memcpy(this, &other, 3); }
};

// A point of a navigation mesh path (vtable g_unk_7101a21120); the list holds them unaligned.
struct UnkPathPoint_l6fc7c4 {
    void** vtable;
    UnkPointPlace_l6fc7c4 place;  // 0x8
    Vector3 position;             // 0xc
    UnkPointData_l6fc7c4 data;    // 0x18
    u16 flags;                    // 0x118
    u8 pad_0x11a[6];

    UnkPathPoint_l6fc7c4(const UnkPathPoint_l6fc7c4& other)
        : vtable(g_unk_7101a21120 + 2), place(other.place), position(other.position), data(other.data),
          flags(other.flags) {}
    ~UnkPathPoint_l6fc7c4() { fn_71002ac2f4(this); }
};
static_assert(sizeof(UnkPathPoint_l6fc7c4) == 0x120, "UnkPathPoint_l6fc7c4 layout");
static_assert(__builtin_offsetof(UnkPathPoint_l6fc7c4, data) == 0x18, "UnkPathPoint_l6fc7c4 layout");

// What a path's list of points starts with. Slot 5 of the table counts the points.
struct UnkPathList_l6fc7c4 {
    void** vtable;

    template <class List>
    static u32 CountOf(List* list) {
        return reinterpret_cast<u32 (*)(List*)>(list->vtable[0x28 / 8])(list);
    }
    bool IsEmpty() { return CountOf(this) == 0; }
};

struct UnkPathPoints_l6fc7c4 : UnkPathList_l6fc7c4 {
    base::UnkCountedArray<UnkPathPoint_l6fc7c4, 0x108> points;  // 0x8

    u32 Count() { return CountOf(this); }
    UnkPathPoint_l6fc7c4& operator[](u64 i) { return points.begin()[i]; }
};

// A navigation mesh path (navmesh::SNavMeshPath).
struct UnkPath_l6fc7c4 {
    void** vtable;
    bool changed;                  // 0x8
    UnkPathPoints_l6fc7c4 points;  // 0x10
    u8 pad[0x12a88 - 0x10 - sizeof(UnkPathPoints_l6fc7c4)];

    void Add(u16 cell, u8 side, const Vector3& position, const UnkPointData_l6fc7c4& data) {
        changed = true;
        fn_71002ac624(reinterpret_cast<UnkNavMeshPath*>(&points), cell, side,
                      reinterpret_cast<const UnkNavMeshPathPos*>(&position),
                      reinterpret_cast<const UnkObject_0x100*>(&data), false, false);
    }
    // Adds a point that is not on the mesh.
    void Add(const Vector3& position) {
        UnkPointData_l6fc7c4 data;
        Add(0xffff, 0xff, position, data);
        fn_71002b6094(reinterpret_cast<UnkObject_0x100*>(&data));
    }
    UnkPathPoints_l6fc7c4& Points() { return points; }
    UnkNavMeshPath* Get() { return reinterpret_cast<UnkNavMeshPath*>(this); }
};
static_assert(sizeof(UnkPath_l6fc7c4) == 0x12a88, "UnkPath_l6fc7c4 layout");

// The way the navigation mesh plans.
struct UnkPlan_l6fc7c4 {
    u8 pad_0x0[0x10];
    UnkPathPoints_l6fc7c4 points;
    u8 pad[0x12a88 - 0x10 - sizeof(UnkPathPoints_l6fc7c4)];

    UnkPlan_l6fc7c4() { fn_71002acfe4(this); }
    ~UnkPlan_l6fc7c4() { fn_71002ad0dc(reinterpret_cast<UnkObject_71002ad0dc*>(this)); }
    bool IsEmpty() { return points.IsEmpty(); }
    UnkPath_l6fc7c4& Path() { return *reinterpret_cast<UnkPath_l6fc7c4*>(this); }
};

struct UnkPlanQuery_l6fc7c4 {
    u8 pad_0x0[0x1b8];

    UnkPlanQuery_l6fc7c4() { fn_710028659c(Get()); }
    ~UnkPlanQuery_l6fc7c4() { fn_7100286624(reinterpret_cast<UnkStruct_7100286624*>(this)); }
    UnkNavQuery* Get() { return reinterpret_cast<UnkNavQuery*>(this); }
};

struct UnkFollowParams_l6fc7c4 {
    u8 pad_0x0[0x70];
    f32 offsetScale;  // 0x70
};

// Where the state counts the owner's position from.
struct UnkOffset_l6fc7c4 {
    Vector3 value;
    bool set;  // 0xc
};

// A 2D point, copied component by component.
struct UnkPoint_l6fc7c4 {
    f32 x, y;

    UnkPoint_l6fc7c4(const UnkPoint_l6fc7c4& other) : x(other.x), y(other.y) {}
    UnkPoint_l6fc7c4& operator=(const UnkPoint_l6fc7c4& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
};

struct UnkStartState_l6fc7c4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;   // 0x30
    CVector3D target;  // 0x38
    u8 pad_0x44[0x68 - 0x44];
    UnkFollowParams_l6fc7c4* params;  // 0x68
    u8 pad_0x70[0xac - 0x70];
    s32 part;  // 0xac
    s32 index;
    s32 partAfter;    // 0xb4: to go on with after the state's own path
    s32 field_0xb8;
    s32 next;         // 0xbc
    UnkPoint_l6fc7c4 point;  // 0xc0
    bool has_next;    // 0xc8
    u8 pad_0xc9[0xd4 - 0xc9];
    CVector2D pathPoint;  // 0xd4
    u8 pad_0xdc[0x198 - 0xdc];
    s32 firstPart;  // 0x198
    bool hasFirstPart;
    u8 pad_0x19d[2];
    bool direct;  // 0x19f: no way over the mesh is planned
    bool hasDirect;
    u8 pad_0x1a1[0x208 - 0x1a1];
    UnkPath_l6fc7c4 ownPath;  // 0x208
    UnkOffset_l6fc7c4 offset;  // 0x12c90
};
static_assert(__builtin_offsetof(UnkStartState_l6fc7c4, firstPart) == 0x198, "UnkStartState_l6fc7c4 layout");
static_assert(__builtin_offsetof(UnkStartState_l6fc7c4, ownPath) == 0x208, "UnkStartState_l6fc7c4 layout");
static_assert(__builtin_offsetof(UnkStartState_l6fc7c4, offset) == 0x12c90, "UnkStartState_l6fc7c4 layout");

static inline UnkNavMeshManager* NavMeshManager_l6fc7c4() {
    UnkNavMeshManager* m = g_unk_71726a4510;
    if (!m) {
        m = static_cast<UnkNavMeshManager*>(AllocateObject(sizeof(UnkNavMeshManager), 0x3f));
        fn_7100ebf278(m);
        g_unk_71726a4510 = m;
    }
    return m;
}

static inline Vector3 PositionOf_l6fc7c4(const UnkActor* owner) {
    return Vector3(owner->field_0x44, owner->field_0x54, owner->field_0x64);
}

inline bool IsNearZero_l6fc7c4(const Vector3& v) {
    return IsNear(v.x, 0.0f) && IsNear(v.y, 0.0f) && IsNear(v.z, 0.0f);
}

inline f32 DistanceSq_l6fc7c4(const CVector2D& a, const CVector2D& b) {
    const f32 x = a.x - b.x;
    const f32 y = a.y - b.y;
    return x * x + y * y;
}

static inline bool SelectPart_l6fc7c4(UnkStartState_l6fc7c4* self, s32 part) {
    return fn_71006fe16c(reinterpret_cast<UnkAIStateSelect_b0169*>(self), part);
}

void fn_71006fc7c4(UnkStartState_l6fc7c4* self, UnkReadyObject_l6fe894* ready) {
    auto* path = reinterpret_cast<UnkFollowedPath_l6fc7c4*>(ready);
    if (!path || !path->IsActive())
        return;
    UnkOffset_l6fc7c4& offset = self->offset;
    const s32 oldPart = self->part;
    const UnkPoint_l6fc7c4 oldPoint = self->point;
    self->field_0xb8 = kNoPart_l6fc7c4;
    self->has_next = false;
    {
        const Vector3 position = PositionOf_l6fc7c4(self->owner) + offset.value;
        fn_710007b444(&self->point, reinterpret_cast<const UnkVec3*>(&position));
    }
    s32 part = self->hasFirstPart ? self->firstPart
                                  : fn_71006ff05c(reinterpret_cast<UnkPickState_l6ff05c*>(self), nullptr, nullptr);
    self->next = fn_71006fec80(reinterpret_cast<UnkSelector_l6fec80*>(self),
                               reinterpret_cast<UnkListObject_b0169*>(path), part, nullptr, nullptr);
    if (!SelectPart_l6fc7c4(self, part)) {
        offset.set = false;
        return;
    }

    if (!(self->hasDirect && self->direct)) {
        const f32 reach = self->owner->field_0x218 ? fn_7100977b20(self->owner->field_0x218) : 0.0f;
        CVector2D position;
        {
            const Vector3 from = PositionOf_l6fc7c4(self->owner) + offset.value;
            fn_710007b430(&position, reinterpret_cast<const CVector3D*>(&from));
        }
        if (DistanceSq_l6fc7c4(position, self->pathPoint) > reach) {
            UnkPlanQuery_l6fc7c4 query;
            InitNavQueryFromActor(reinterpret_cast<UnkStruct_7100286798*>(&query),
                                  reinterpret_cast<UnkActor_7100286798*>(self->owner));
            fn_7100286920(query.Get(), &position, 0xffff, 0xff);
            fn_7100286964(query.Get(), &self->pathPoint, 0xffff, nullptr);
            UnkPlan_l6fc7c4 plan;
            if (fn_7100ebfa6c(NavMeshManager_l6fc7c4(), query.Get(), &plan)) {
                UnkPath_l6fc7c4& ownPath = self->ownPath;
                fn_71002adc8c(&ownPath);
                fn_71002ad978(ownPath.Get(), self->owner);
                fn_71002ad688(ownPath.Get(), reinterpret_cast<UnkWeakTarget*>(NavMeshManager_l6fc7c4()->navmesh));
                if (!plan.IsEmpty()) {
                    if (!IsNearZero_l6fc7c4(offset.value))
                        ownPath.Add(PositionOf_l6fc7c4(self->owner));
                    for (u64 i = 0; i < plan.Path().Points().Count(); ++i) {
                        if (i == 0 && !IsNearZero_l6fc7c4(offset.value)) {
                            // The first point is where the owner is: moved by the offset.
                            ownPath.Add(PositionOf_l6fc7c4(self->owner) + offset.value * self->params->offsetScale);
                        } else {
                            const UnkPathPoint_l6fc7c4 point(plan.Path().Points()[i]);
                            ownPath.Add(point.place.cell, point.place.side, point.position, point.data);
                        }
                    }
                }
                // Go to the own path's first part, and on to the picked one from there.
                const s32 ownPart = 1 - ownPath.Points().Count();
                if (ownPart < 0) {
                    self->partAfter = part;
                    self->field_0xb8 = kNoPart_l6fc7c4;
                    self->has_next = false;
                    self->point.x = position.x;
                    self->point.y = position.y;
                    part = ownPart;
                }
            }
        }
    }
    if (part >= 0 || SelectPart_l6fc7c4(self, part)) {
        if (oldPart != kNoPart_l6fc7c4)
            self->point = oldPoint;
        fn_71006fdd9c(reinterpret_cast<UnkFollow_l6fdd9c*>(self));
        self->target = CVector3D{self->point.x, self->point.y, 0.0f};
    }
    offset.set = false;
}
