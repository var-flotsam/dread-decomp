// CFlockingSwarmControllerComponent unit: extends the swarm's path to a goal. The members first agree on one
// group's path; the leader's place on it, or the way it heads, starts the target path, a route over the navigation
// mesh to the goal is added to it, and points are put in where the way for the swarm's width is blocked. Then every
// member is placed on the target path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/CSwarmControllerComponent.h"
#include "game/SLogicPathNode.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU1161.h"
#include "game/UnkTU67.h"
#include "game/UnkVec3Result.h"
#include "game/UnkVec3fOps.h"
#include "game/navmesh/SNavMeshPath.h"
#include "game_s2/UnkItem50.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct Result;
struct UnkFlockingSwarm_fsc;
struct UnkFlockingSwarm_l73f888;
struct UnkSwarmController_A5_b68;
struct UnkSwarmMember_l73f888;

f32 fn_71007399c4(UnkFlockingSwarm_fsc* self, const CVector2D* pos);
// The original's unit defines it, so the compiler knows it doesn't keep the two addresses; noescape says so here.
void fn_710073a0e4(UnkSwarmUpdate_b65a4* update, __attribute__((noescape)) u32* out_rank,
                   __attribute__((noescape)) u32* order, UnkParent_71007455dc* parent);
char* fn_7101059090(char* point);
char* fn_7101059278(char* path, u32 index, char* point);
char* fn_71010599cc(char* path, u32 index, char* point);
// std::sort over the keys (fn_7100743340.cpp).
extern "C" void fn_7100743340();

// A place on the swarm's paths: the path's group and the point's index within it.
struct UnkPlace_l73a2b0 {
    u32 group;
    u32 index;

    UnkPlace_l73a2b0(u32 group_, u32 index_) : group(group_), index(index_) {}
    UnkPlace_l73a2b0(const UnkPlace_l73a2b0&) = default;
    UnkPlace_l73a2b0& operator=(const UnkPlace_l73a2b0&) = default;
    ~UnkPlace_l73a2b0() {}
};

// A path point. Its functions are called through the vtable by hand: a local's destructor does nothing.
struct UnkPathPoint_l73a2b0 {
    void** vtable;
    UnkVec3Result pos;
    f32 radius;  // 0x14: how far the swarm may spread
    f32 weight;  // 0x18

    UnkPathPoint_l73a2b0()
        : vtable(reinterpret_cast<void**>(g_unk_7101cac8f0 + 0x10)), pos(0.0f, 0.0f, 0.0f), radius(0.0f),
          weight(1.0f) {}
    explicit UnkPathPoint_l73a2b0(const UnkVec3Result& p)
        : vtable(reinterpret_cast<void**>(g_unk_7101cac8f0 + 0x10)), pos(p), radius(0.0f), weight(1.0f) {}
    UnkPathPoint_l73a2b0(const UnkPathPoint_l73a2b0& o)
        : vtable(reinterpret_cast<void**>(g_unk_7101cac8f0 + 0x10)), pos(o.pos), radius(o.radius), weight(o.weight) {}

    const UnkVec3Result* Pos() {
        return reinterpret_cast<const UnkVec3Result* (*)(UnkPathPoint_l73a2b0*)>(vtable[0x18 / 8])(this);
    }
};
static_assert(sizeof(UnkPathPoint_l73a2b0) == 0x20, "layout");

// A path point in an array.
struct UnkPathSlot_l73a2b0 : UnkPathPoint_l73a2b0 {
    ~UnkPathSlot_l73a2b0() { reinterpret_cast<void (*)(UnkPathSlot_l73a2b0*)>(vtable[1])(this); }
};

struct UnkPath_l73a2b0 {
    void** vtable;
    CRntVector<UnkPathSlot_l73a2b0> points;  // 0x8
    bool field_0x30;
    u64_a4 field_0x34;
    u64_a4 field_0x3c;
    u64_a4 field_0x44;

    UnkPath_l73a2b0(void** vtable_, u32 flags) : vtable(vtable_), points(flags), field_0x30(true), field_0x34(0),
          field_0x3c(0), field_0x44(0) {}

    void Clear() { reinterpret_cast<void (*)(UnkPath_l73a2b0*)>(vtable[0x18 / 8])(this); }
    u32 Count() { return reinterpret_cast<u32 (*)(UnkPath_l73a2b0*)>(vtable[0x28 / 8])(this); }
    UnkPathPoint_l73a2b0* At(u32 i) {
        return reinterpret_cast<UnkPathPoint_l73a2b0* (*)(UnkPath_l73a2b0*, u32)>(vtable[0x30 / 8])(this, i);
    }
    void Add(const UnkPathPoint_l73a2b0& point) {
        fn_7101059318(reinterpret_cast<UnkSwarmPath_l73f888*>(this), reinterpret_cast<const UnkPathPointInit*>(&point));
    }
    void AddPosition(const CVector3D* point) {
        fn_71010592b0(reinterpret_cast<UnkMinimapPath_CMinimapData*>(this), point);
    }
    void RemoveAt(u32 i) { fn_7101059a58(reinterpret_cast<UnkPathPointVec*>(this), i); }
    // Adds another path's points at the end.
    void Append(const UnkPath_l73a2b0& other) {
        for (u32 i = 0; i < other.points.count; ++i)
            fn_7101059278(reinterpret_cast<char*>(this), Count(), reinterpret_cast<char*>(&other.points.data[i]));
    }
    void RemoveLast(u32 n) {
        for (u32 i = 0; i < n; ++i)
            RemoveAt(Count() - 1);
    }
};

// A path on the stack.
struct UnkLocalPath_l73a2b0 : UnkPath_l73a2b0 {
    UnkLocalPath_l73a2b0() : UnkPath_l73a2b0(g_unk_7101cac938 + 2, 0xf) {}
    ~UnkLocalPath_l73a2b0() {
        vtable = g_unk_7101cac938 + 2;
        points.Free();
    }
};

// The route search's scratch space (fn_71002acfe4 builds it, fn_71002ad0dc releases it), with the route in it.
struct UnkRouteScratch_l73a2b0 {
    u8 pad_0x0[0x10];
    u8 route[0x12a78];  // 0x10: a path

    UnkRouteScratch_l73a2b0() { fn_71002acfe4(this); }
    ~UnkRouteScratch_l73a2b0() { fn_71002ad0dc(reinterpret_cast<UnkObject_71002ad0dc*>(this)); }
};
static_assert(sizeof(UnkRouteScratch_l73a2b0) == 0x12a88, "scratch size");

struct UnkMember_l73a2b0 {
    u8 pad_0x0[0x24];
    bool active;  // 0x24
    u8 pad_0x25[0x23];
    UnkPlace_l73a2b0 place;  // 0x48
    UnkPlace_l73a2b0 next;   // 0x50
    u8 pad_0x58[4];
    f32 lateral;  // 0x5c
    u8 pad_0x60[4];
    f32 distance;  // 0x64
    bool field_0x68;
    bool changing_group;  // 0x69
    u8 pad_0x6a[6];
    Vector3 velocity;  // 0x70
    u8 pad_0x7c[0xc];
    Vector3 heading;  // 0x88
    CVector3D side;   // 0x94
    u8 pad_0xa0[0xa8];
};
static_assert(sizeof(UnkMember_l73a2b0) == 0x148, "member size");

struct UnkMembers_l73a2b0 {
    u8 pad_0x0[0x50];
    UnkMember_l73a2b0* data;  // 0x50
    u8 pad_0x58[0xb8];
    s32 count;  // 0x110

    UnkMember_l73a2b0* At(s64 i) {
        if (i >= count)
            return nullptr;
        return data ? &data[i] : nullptr;
    }
};

struct UnkMembersHolder_l73a2b0 {
    u8 pad_0x0[0x10];
    UnkMembers_l73a2b0* members;  // 0x10
};

struct UnkGroupSource_l73a2b0 {
    void** vtable;
    u32 Current() { return reinterpret_cast<u32 (*)(UnkGroupSource_l73a2b0*)>(vtable[0x28 / 8])(this); }
};

struct UnkSwarm_l73a2b0 {
    void** vtable;
    u8 pad_0x8[0x78];
    UnkGroupSource_l73a2b0* group_source;  // 0x80
    u8 pad_0x88[0x60];
    UnkMembersHolder_l73a2b0* holder;  // 0xe8
    u8 pad_0xf0[0x1d8];
    UnkPath_l73a2b0 path;  // 0x2c8
    s32 start_index;       // 0x318
    u8 pad_0x31c[0x79];
    bool field_0x395;

    UnkMembers_l73a2b0* Members() { return holder ? holder->members : nullptr; }
    UnkPath_l73a2b0* PathOf(u32 group) {
        return reinterpret_cast<UnkPath_l73a2b0* (*)(UnkSwarm_l73a2b0*, u32)>(vtable[0x1a8 / 8])(this, group);
    }
    UnkPathPoint_l73a2b0* PointAt(UnkPlace_l73a2b0* place) {
        return reinterpret_cast<UnkPathPoint_l73a2b0*>(fn_7100749e44(
            reinterpret_cast<UnkFlockingSwarm_l73f888*>(this), reinterpret_cast<UnkSwarmNodeKey_l73f888*>(place)));
    }
    void MoveToGroup(UnkMember_l73a2b0* member, u32 from, u32 to) {
        fn_7100748370(reinterpret_cast<UnkSwarmController_A5_b68*>(this), member, from);
        fn_710073912c(reinterpret_cast<UnkFlockingSwarm_l73f888*>(this),
                      reinterpret_cast<UnkSwarmMember_l73f888*>(member), to);
    }
    // Moves a member to a point of a group's path.
    void SetPlace(UnkMember_l73a2b0* member, const UnkPlace_l73a2b0& place) {
        if (place.group != member->place.group)
            MoveToGroup(member, member->place.group, place.group);
        member->place = place;
    }

    // Puts a member between two points of a group's path.
    void Place(UnkMember_l73a2b0* member, const UnkPlace_l73a2b0& place, const UnkPlace_l73a2b0& next) {
        SetPlace(member, place);
        member->next = next;
        member->changing_group = place.group != next.group;
    }
};
static_assert(__builtin_offsetof(UnkSwarm_l73a2b0, path) == 0x2c8, "layout");
static_assert(__builtin_offsetof(UnkSwarm_l73a2b0, start_index) == 0x318, "layout");
static_assert(__builtin_offsetof(UnkSwarm_l73a2b0, field_0x395) == 0x395, "layout");

// Orders the keys from the place the others are measured from.
struct UnkPlaceOrder_l73a2b0 {
    const UnkPlace_l73a2b0* from;
};

struct UnkNavSweep_l73a2b0 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkNavSweep_l73a2b0(const CVector2D& a, const CVector2D& b) : start(a), end(b) { delta = b - a; }
    UnkNavSweep_l73a2b0(const CVector3D& a, const CVector3D& b)
        : UnkNavSweep_l73a2b0(CVector2D{a.x, a.y}, CVector2D{b.x, b.y}) {}
};

// What a probe of the mesh hit: the cell and its side, the point and how far along the sweep it is.
struct UnkNavHit_l73a2b0 {
    u16 cell;
    u8 side;
    CVector3D point;  // 0x4
    CVector3D field_0x10;
    CVector3D field_0x1c;
    f32 fraction;  // 0x28
    f32 field_0x2c;

    UnkNavHit_l73a2b0()
        : cell(0xffff), side(0xff), point{0.0f, 0.0f, 0.0f}, field_0x10{0.0f, 0.0f, 0.0f},
          field_0x1c{0.0f, 0.0f, 0.0f}, fraction(0.0f), field_0x2c(0.0f) {}
};

static inline const Vector3& ToVector3_73a2b0(const UnkVec3Result& v) {
    return reinterpret_cast<const Vector3&>(v);
}
static inline const UnkVec3Result& ToVec_73a2b0(const CVector3D& v) {
    return reinterpret_cast<const UnkVec3Result&>(v);
}
static inline const CVector3D& ToVec_73a2b0(const UnkVec3Result& v) {
    return reinterpret_cast<const CVector3D&>(v);
}

static inline UnkVec3Result PositionOf_73a2b0(UnkMember_l73a2b0* member) {
    return fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(member));
}

static inline f32 Manhattan_73a2b0(const CVector2D& a, const CVector2D& b) {
    return __builtin_fabsf(a.x - b.x) + __builtin_fabsf(a.y - b.y);
}
template <class A, class B>
inline f32 Manhattan3_73a2b0(const A& a, const B& b) {
    return __builtin_fabsf(a.x - b.x) + __builtin_fabsf(a.y - b.y) + __builtin_fabsf(a.z - b.z);
}

static inline bool IsZero_73a2b0(f32 v) {
    return v - 0.1f <= 0.0f && v + 0.1f >= 0.0f;
}
inline bool IsZero_73a2b0(Vector3 v) {
    return IsZero_73a2b0(v.x) && IsZero_73a2b0(v.y) && IsZero_73a2b0(v.z);
}

// A 3D point's x and y.
struct UnkXY_l73a2b0 : CVector2D {
    explicit UnkXY_l73a2b0(const CVector3D& v) { fn_710007b430(this, &v); }
};

static inline f32 DistanceXY_73a2b0(const CVector3D& a, const CVector3D& b) {
    CVector2D p;
    fn_710007b430(&p, &a);
    CVector2D q;
    fn_710007b430(&q, &b);
    return Length(p - q);
}

static inline UnkNavMeshManager* NavMeshManager_73a2b0() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline bool Probe_73a2b0(UnkNavMeshManager* manager, const UnkNavSweep_l73a2b0& sweep, UnkNavHit_l73a2b0* hit,
                                f32 width) {
    return fn_7100ebfa7c(manager, reinterpret_cast<const UnkSweep2D*>(&sweep), reinterpret_cast<Result*>(hit), width, 0,
                         -1.0f);
}

static inline bool IsOffMesh_73a2b0(UnkNavMesh* mesh, const CVector3D& point) {
    CVector2D xy;
    fn_710007b430(&xy, &point);
    return CNavMesh_FindCellIndexAtPoint(mesh, &xy, 0) == 0xffff;
}

// How far the swarm may spread at a point, once.
static inline void EnsureRadius_73a2b0(UnkSwarm_l73a2b0* self, UnkPath_l73a2b0* path, u32 i) {
    if (i >= path->Count())
        return;
    UnkPathPoint_l73a2b0& point = path->points.data[i];
    if (point.radius > 0.0f)
        return;
    CVector2D xy;
    fn_710007b430(&xy, &ToVec_73a2b0(*point.Pos()));
    point.radius = fn_71007399c4(reinterpret_cast<UnkFlockingSwarm_fsc*>(self), &xy);
}

static inline Vector3 Norm_73a2b0(const Vector3& v) {
    return v * (1.0f / (Length(v) + 0.0001f));
}

// The angle whose cosine is given, 0 for one that is not a number.
static inline f32 AngleOf_73a2b0(f32 cosine) {
    f32 angle;
    if (cosine >= 1.0f)
        angle = 0.0f;
    else if (cosine <= -1.0f)
        angle = 3.14159265f;
    else
        angle = acosf(cosine);
    return angle == angle ? angle : 0.0f;
}

// A list on the stack, freed at its end.
template <class T>
struct UnkLocalList_l73a2b0 : CRntVector<T> {
    explicit UnkLocalList_l73a2b0(u32 flags) : CRntVector<T>(flags) {}
    ~UnkLocalList_l73a2b0() { this->Free(); }
};

bool fn_710073a2b0(UnkSwarm_l73a2b0* self, const CVector3D* goal, UnkPath_l73a2b0* target, bool any_side) {
    auto* update = reinterpret_cast<UnkSwarmUpdate_b65a4*>(self);
    auto* leader = reinterpret_cast<UnkMember_l73a2b0*>(fn_7100739c64(update));
    const u32 current = self->group_source->Current();
    const u32 leader_group = leader->next.group;

    // How many members stand in each group, and another group than the current one that has some.
    const u32 group_count = current + 1;
    UnkLocalList_l73a2b0<u32> counts(0xf);
    if (group_count != 0) {
        counts.Reserve(group_count);
        for (u32 i = 0; i < group_count; ++i)
            counts.PushBack(0);
    }
    u32 other = current;
    {
        UnkMembers_l73a2b0* members = self->Members();
        for (s32 i = 0; i < members->count; ++i) {
            UnkMember_l73a2b0* member = &members->data[i];
            if (!member->active)
                continue;
            u32 group = member->place.group;
            ++*fn_710008c504(&counts, group);
            if (current != group && other == current)
                other = group;
            group = member->next.group;
            ++*fn_710008c504(&counts, group);
            if (current != group && other == current)
                other = group;
        }
    }

    // Members both in the current group and in the one the leader goes to: the current group's path is extended with
    // the points of the other one that they stand on, and they all join the current group.
    if (other != current && counts.GrowAt(current) != 0) {
        if (current == leader_group)
            return false;
        UnkPlace_l73a2b0 from = leader->next;
        if (other != from.group)
            return false;

        CRntVector<UnkPlace_l73a2b0> places(0xf);
        for (s32 i = 0; i < self->holder->members->count; ++i) {
            UnkMember_l73a2b0* member = self->Members()->At(i);
            if (!member->active)
                continue;
            UnkPlace_l73a2b0 place = member->place;
            if (current != place.group)
                places.PushBackCopy(place);
            const UnkPlace_l73a2b0& next = member->next;
            if (current != next.group)
                places.PushBackCopy(next);
        }
        if (places.count != 0) {
            UnkPlaceOrder_l73a2b0 order = {&from};
            reinterpret_cast<void (*)(UnkPlace_l73a2b0*, UnkPlace_l73a2b0*, UnkPlaceOrder_l73a2b0&)>(fn_7100743340)(
                places.begin(), places.end(), order);

            UnkPlace_l73a2b0* start = &places.data[0];
            const u32 first = start->index;
            const u32 base = self->path.points.count;
            const u32 group = from.group;
            UnkPath_l73a2b0* old_path = self->PathOf(group);
            const u32 old_count = old_path->Count();
            if (UnkPathPoint_l73a2b0* point = self->PointAt(start))
                self->path.Add(UnkPathPoint_l73a2b0(*point));
            u32 last = start->index;
            for (u32 i = 1; i < places.count; ++i) {
                const UnkPlace_l73a2b0& stop = places.data[i];
                while (stop.index != last) {
                    last = last + 1 < old_count ? last + 1 : 0;
                    self->path.Add(UnkPathPoint_l73a2b0(old_path->points.data[last]));
                }
            }
            for (s32 i = 0; i < self->holder->members->count; ++i) {
                UnkMember_l73a2b0* member = self->Members()->At(i);
                if (!member->active)
                    continue;
                if (current != member->place.group && group == member->place.group) {
                    u32 index = member->place.index;
                    index = index + base - first + (first > index ? old_count : 0);
                    self->MoveToGroup(member, group, current);
                    member->place = UnkPlace_l73a2b0(current, index);
                }
                if (current != member->next.group && group == member->next.group) {
                    u32 index = member->next.index;
                    index = index + base - first + (first > index ? old_count : 0);
                    member->next = UnkPlace_l73a2b0(current, index);
                    member->changing_group = current != member->place.group;
                }
            }
        }
        if (places.data) {
            places.allocator->Free(places.data);
            places.Clear();
        }
    }

    UnkPath_l73a2b0* path = self->PathOf(leader->next.group);
    if (!path)
        return false;
    const u32 path_count = path->Count();
    u32 rank;
    u32 order;
    fn_710073a0e4(update, &rank, &order, reinterpret_cast<UnkParent_71007455dc*>(leader));
    UnkVec3Result pos = PositionOf_73a2b0(leader);
    if (rank >= target->Count() || order >= target->Count()) {
        // Start afresh: a line through the leader, along the way it moves or faces.
        self->start_index = -1;
        order = 1;
        rank = 0;
        const Vector3& velocity = leader->velocity;
        Vector3 dir;
        if (IsZero_73a2b0(velocity)) {
            dir = leader->heading;
            if (IsZero_73a2b0(dir))
                return false;
        } else {
            dir = Norm_73a2b0(velocity);
        }
        Vector3 front = dir * 20.0f + ToVector3_73a2b0(pos);
        Vector3 back = ToVector3_73a2b0(pos) - dir * 50.0f;
        target->Clear();
        target->AddPosition(reinterpret_cast<const CVector3D*>(&back));
        target->AddPosition(reinterpret_cast<const CVector3D*>(&front));

        const Vector3 line = front - back;
        const Vector3 ahead = Norm_73a2b0(line);
        const CVector3D side = {-ahead.y, ahead.x, 0.0f};
        for (s32 i = 0; i < self->holder->members->count; ++i) {
            UnkMember_l73a2b0* member = self->Members()->At(i);
            if (!member->active)
                continue;
            UnkVec3Result at = PositionOf_73a2b0(member);
            Vector3 way = front - ToVector3_73a2b0(at);
            f32 distance = Length(way);
            member->heading = way * (1.0f / distance);
            member->distance = distance;

            Vector3 off = ToVector3_73a2b0(at) - back;
            f32 angle = AngleOf_73a2b0(Dot(line, off) / (Length(off) * Length(line)));
            f32 lateral = __builtin_fabsf(sinf(angle) * Length(off));
            member->side = side;
            member->lateral = lateral;
            self->Place(member, UnkPlace_l73a2b0(current, 0), UnkPlace_l73a2b0(current, 1));
        }
    }
    const s32 start = self->start_index;
    if (start >= static_cast<s32>(order) && start < static_cast<s32>(target->Count())) {
        order = self->start_index;
        const UnkVec3Result* point = target->At(order)->Pos();
        pos.x = point->x;
        pos.y = point->y;
        pos.z = point->z;
    }

    CVector2D to;
    fn_710007b430(&to, goal);
    CVector2D from;
    fn_710007b430(&from, &ToVec_73a2b0(pos));
    UnkRouteScratch_l73a2b0 scratch;
    UnkPath_l73a2b0& route = reinterpret_cast<UnkPath_l73a2b0&>(scratch.route);
    if (!fn_710073cbe4(reinterpret_cast<UnkRedenkiSwarm_ovb0084*>(self), &from, &to,
                       reinterpret_cast<UnkRedenkiScratch_ovb0084*>(&scratch), any_side))
        return false;
    if (route.Count() == 2) {
        UnkPathPoint_l73a2b0* a = route.At(0);
        UnkPathPoint_l73a2b0* b = route.At(1);
        const UnkVec3Result* p = a->Pos();
        const UnkVec3Result* q = b->Pos();
        if (Manhattan3_73a2b0(*p, *q) < 20.0f)
            return true;
    }

    if (path != target) {
        // Copy the part of the path the swarm is on.
        target->Clear();
        if (rank >= path->Count() || order >= path->Count())
            return false;
        UnkPathPoint_l73a2b0 point(path->points.data[rank]);
        target->Add(point);
        u32 i = rank + 1 == path_count ? 0 : rank + 1;
        if (i != order) {
            u32 left = order;
            while (i != order) {
                if (i >= path->Count())
                    break;
                const UnkPathPoint_l73a2b0& source = path->points.data[i];
                point.pos.x = source.pos.x;
                point.pos.y = source.pos.y;
                point.pos.z = source.pos.z;
                const UnkVec3Result* p = target->At(target->Count() - 1)->Pos();
                CVector3D last = ToVec_73a2b0(*p);
                i = i + 1 == path_count ? 0 : i + 1;
                const CVector3D* q = reinterpret_cast<const CVector3D*>(fn_7101059090(reinterpret_cast<char*>(&point)));
                if (IsZero_73a2b0(Manhattan3_73a2b0(last, *q)))
                    --left;
                else
                    target->Add(point);
            }
            order = left;
        }
    } else {
        if (rank != 0) {
            // Keep the points from the swarm's rank to its order.
            UnkLocalPath_l73a2b0 kept;
            for (u32 i = rank; i < order; i = i < target->Count() ? i + 1 : 1)
                kept.Add(UnkPathPoint_l73a2b0(target->points.data[i]));
            target->Clear();
            target->Append(kept);
        } else if (order != 0 && order < target->Count()) {
            target->RemoveLast(target->Count() - order);
        } else {
            target->Clear();
            UnkMembers_l73a2b0* members = self->Members();
            for (s32 i = 0; i < members->count; ++i)
                self->Place(&members->data[i], UnkPlace_l73a2b0(current, 0), UnkPlace_l73a2b0(current, 1));
        }

        // Drop the points close to the one before them.
        const s32 member_count = self->holder->members->count;
        for (u32 i = 0; i < target->Count() - 1; ++i) {
            const UnkVec3Result* p = target->points.data[i].Pos();
            CVector3D kept = ToVec_73a2b0(*p);
            while (i + 1 < target->Count()) {
                const CVector3D gap = ToVec_73a2b0(*target->points.data[i + 1].Pos()) - kept;
                if (__builtin_fabsf(gap.x) + __builtin_fabsf(gap.y) + __builtin_fabsf(gap.z) > 10.0f)
                    break;
                if (i < rank)
                    --rank;
                if (i < order)
                    --order;
                for (s32 k = 0; k < member_count; ++k) {
                    UnkMember_l73a2b0* member = self->Members()->At(k);
                    UnkPlace_l73a2b0 place = member->place;
                    if (i == place.index) {
                        if (i + 2 < target->Count()) {
                            const UnkVec3Result* next = target->At(i + 2)->Pos();
                            member->distance = Length(ToVec_73a2b0(*next) - ToVec_73a2b0(PositionOf_73a2b0(member)));
                        } else {
                            member->distance = 0.5f;
                        }
                    } else if (i < place.index) {
                        UnkPlace_l73a2b0 before(place.group, place.index - 1);
                        member->place = before;
                        member->next = place;
                        member->changing_group = member->place.group != member->next.group;
                    }
                }
                target->RemoveAt(i + 1);
            }
        }
    }

    self->field_0x395 = true;
    if (Manhattan_73a2b0(to, from) < 1.0f) {
        target->AddPosition(goal);
    } else {
        const u32 old_count = target->Count();
        for (u32 i = 0; i < route.Count(); ++i) {
            UnkPathPoint_l73a2b0 point;
            fn_71010590c0(reinterpret_cast<UnkPathPoint_l4e1d14*>(&point), route.At(i)->Pos());
            point.radius = 0.0f;
            target->Add(point);
        }

        // Where the way beside the path is blocked, put in a point clear of the obstacle.
        UnkNavMeshManager* manager = NavMeshManager_73a2b0();
        UnkNavMesh* mesh = manager->navmesh;
        u32 i = old_count;
        u32 added = 0;
        while (static_cast<s32>(i) < static_cast<s32>(target->Count())) {
            if (static_cast<s32>(i) > 0) {
                {
                    UnkPathPoint_l73a2b0& before = target->points.data[i - 1];
                    UnkPathPoint_l73a2b0& after = target->points.data[i];
                    const UnkVec3Result* p = before.Pos();
                    const UnkVec3Result* q = after.Pos();
                    if (Manhattan3_73a2b0(*p, *q) < 10.0f) {
                        target->RemoveAt(i);
                        continue;
                    }
                }
                EnsureRadius_73a2b0(self, target, i);
                UnkPathPoint_l73a2b0& a = target->points.data[i - 1];
                UnkPathPoint_l73a2b0& b = target->points.data[i];
                UnkVec3Result pa = *a.Pos();
                f32 ra = a.radius;
                UnkVec3Result pb = *b.Pos();
                f32 rb = b.radius;
                CVector3D line = ToVec_73a2b0(pb) - ToVec_73a2b0(pa);
                f32 length = Length(line);
                CVector3D dir = {line.x / length, line.y / length, line.z / length};
                CVector3D side = {-dir.y, dir.x, dir.z};

                CVector3D end_a = side * ra + ToVec_73a2b0(pa);
                if (IsOffMesh_73a2b0(mesh, end_a)) {
                    UnkNavSweep_l73a2b0 sweep(ToVec_73a2b0(pa), end_a);
                    UnkNavHit_l73a2b0 hit;
                    if (Probe_73a2b0(manager, sweep, &hit, 10.0f)) {
                        end_a = {hit.point.x, hit.point.y, hit.point.z};
                        ra = DistanceXY_73a2b0(ToVec_73a2b0(pa), end_a);
                        a.radius = ra;
                    }
                }
                CVector3D end_b = side * rb + ToVec_73a2b0(pb);
                if (IsOffMesh_73a2b0(mesh, end_b)) {
                    UnkNavSweep_l73a2b0 sweep(ToVec_73a2b0(pb), end_b);
                    UnkNavHit_l73a2b0 hit;
                    if (Probe_73a2b0(manager, sweep, &hit, 10.0f)) {
                        end_b = {hit.point.x, hit.point.y, hit.point.z};
                        rb = DistanceXY_73a2b0(ToVec_73a2b0(pb), end_b);
                        b.radius = rb;
                    }
                }
                UnkNavSweep_l73a2b0 left(end_a, end_b);
                UnkNavHit_l73a2b0 left_hit;
                bool left_blocked = Probe_73a2b0(manager, left, &left_hit, 0.0f);

                end_a = ToVec_73a2b0(pa) - side * ra;
                if (IsOffMesh_73a2b0(mesh, end_a)) {
                    UnkNavSweep_l73a2b0 sweep(ToVec_73a2b0(pa), end_a);
                    UnkNavHit_l73a2b0 hit;
                    if (Probe_73a2b0(manager, sweep, &hit, 10.0f)) {
                        end_a = {hit.point.x, hit.point.y, hit.point.z};
                        a.radius = DistanceXY_73a2b0(ToVec_73a2b0(pa), end_a);
                    }
                }
                end_b = ToVec_73a2b0(pb) - side * rb;
                if (IsOffMesh_73a2b0(mesh, end_b)) {
                    UnkNavSweep_l73a2b0 sweep(ToVec_73a2b0(pb), end_b);
                    UnkNavHit_l73a2b0 hit;
                    if (Probe_73a2b0(manager, sweep, &hit, 10.0f)) {
                        end_b = {hit.point.x, hit.point.y, hit.point.z};
                        b.radius = DistanceXY_73a2b0(ToVec_73a2b0(pb), end_b);
                    }
                }
                UnkNavSweep_l73a2b0 right(end_a, end_b);
                UnkNavHit_l73a2b0 right_hit;
                bool right_blocked = Probe_73a2b0(manager, right, &right_hit, 0.0f);

                if (left_blocked || right_blocked) {
                    CVector3D normal = {0.0f, 0.0f, 0.0f};
                    const UnkNavHit_l73a2b0* hit;
                    if (right_blocked && (!left_blocked || right_hit.fraction < left_hit.fraction)) {
                        normal.x = right.delta.y;
                        normal.y = -right.delta.x;
                        hit = &right_hit;
                    } else {
                        normal.x = -left.delta.y;
                        normal.y = left.delta.x;
                        hit = &left_hit;
                    }
                    const CVector3D found = hit->point;
                    f32 along = Dot(dir, found - ToVec_73a2b0(pa));
                    CVector3D between = ToVec_73a2b0(pa) + dir * along;
                    const u16 cell_index = hit->cell;
                    u8 side_index = hit->side;
                    const UnkNavMeshCell* cell = fn_710027a328(mesh, cell_index);
                    UnkNavMeshSideSegment edge;
                    edge.start = CVector2D{0.0f, 0.0f};
                    edge.end = CVector2D{0.0f, 0.0f};
                    edge.field_0x10 = -1.0f;
                    fn_71002afea8(cell, &side_index, &edge);
                    CVector2D edge_dir = edge.end - edge.start;
                    CVector2D normal_xy;
                    fn_710007b430(&normal_xy, &normal);
                    const bool to_start = Dot(edge_dir, normal_xy) > 0.0f;
                    const CVector2D corner = {to_start ? edge.start.x : edge.end.x,
                                              to_start ? edge.start.y : edge.end.y};
                    const CVector3D away = {corner.x - hit->point.x, corner.y - hit->point.y, 0.0f - hit->point.z};
                    between.x += away.x;
                    between.y += away.y;
                    between.z += away.z;
                    f32 from_a = Manhattan_73a2b0(UnkXY_l73a2b0(between), UnkXY_l73a2b0(ToVec_73a2b0(pa)));
                    f32 from_b = Manhattan_73a2b0(UnkXY_l73a2b0(between), UnkXY_l73a2b0(ToVec_73a2b0(pb)));
                    if (from_a > 10.0f && from_b > 10.0f) {
                        UnkPathPoint_l73a2b0 point(ToVec_73a2b0(between));
                        fn_71010599cc(reinterpret_cast<char*>(target), i, reinterpret_cast<char*>(&point));
                        if (added == 25)
                            return false;
                        ++added;
                        if (target->Count() <= 50)
                            continue;
                        return false;
                    }
                }
            } else {
                EnsureRadius_73a2b0(self, target, i);
            }
            ++i;
            added = 0;
        }
    }

    // Place every member on the target path.
    for (s32 i = 0; i < self->holder->members->count; ++i) {
        UnkMember_l73a2b0* member = self->holder->members->At(i);
        if (!member->active)
            continue;
        UnkPlace_l73a2b0 place = member->place;
        u32 index = current == place.group ? place.index - rank : 0;
        u32 next_index = index + 1;
        if (next_index >= target->Count()) {
            if (index == 0) {
                next_index = 1;
            } else {
                next_index = index;
                --index;
            }
        }
        self->Place(member, UnkPlace_l73a2b0(current, index), UnkPlace_l73a2b0(current, next_index));
        UnkPathPoint_l73a2b0* here = target->At(index);
        UnkPathPoint_l73a2b0* there = target->At(next_index);
        const UnkVec3Result* q = there->Pos();
        const UnkVec3Result* p = here->Pos();
        CVector3D way;
        if (!(__builtin_fabsf(q->x - p->x) + __builtin_fabsf(q->y - p->y) < 1.0f)) {
            way = ToVec_73a2b0(*q) - ToVec_73a2b0(*p);
        } else {
            if (next_index < target->Count() - 1) {
                self->SetPlace(member, UnkPlace_l73a2b0(current, index + 1));
                member->changing_group = false;
                member->next = UnkPlace_l73a2b0(current, next_index + 1);
                const UnkVec3Result* next = target->At(next_index + 1)->Pos();
                way = ToVec_73a2b0(*next) - ToVec_73a2b0(PositionOf_73a2b0(member));
            } else {
                q = there->Pos();
                p = target->At(index)->Pos();
                way = ToVec_73a2b0(*q) - ToVec_73a2b0(*p);
            }
        }
        f32 length = Length(way);
        member->side = {-(way.y / length), way.x / length, 0.0f};
        member->distance = length;
    }
    return true;
}
