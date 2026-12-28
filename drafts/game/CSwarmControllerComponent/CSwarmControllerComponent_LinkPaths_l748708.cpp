// CSwarmControllerComponent's unit: prepares the swarm's paths. It sizes the per-path arrays, makes a segment
// collider for every pair of neighbouring path points and links each path's nearest point to the ends of the
// other paths that come close enough.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <stdio.h>

#include "base/UnkAtExit.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/CRedenkiSwarmControllerComponent.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);
extern UnkGameManagerIdTable g_unk_7101d552d0;
extern u64 g_unk_7101d57848;  // the table's guard
void DestroyIdTable_l748708(void* table) asm("_ZN21UnkGameManagerIdTableD1Ev");  // its destructor, as a function

// GameManagerIdTable() with its guard named, so that it can be told from the string pool's.
inline UnkGameManagerIdTable& IdTable_l748708() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_7101d57848), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_7101d57848)) {
            new (&g_unk_7101d552d0) UnkGameManagerIdTable();
            __cxa_atexit(DestroyIdTable_l748708, &g_unk_7101d552d0, g_unk_7101a19000);
            __cxa_guard_release(&g_unk_7101d57848);
        }
    }
    return g_unk_7101d552d0;
}

struct UnkCloneSubVecTag;
struct UnkRedenkiNamedList_ovb0084;
struct UnkSwarmController_l748424;
struct UnkSwarmController_l74e028;

template <class T>
static inline void ReserveFor(CRntVector<T>& vector, u32 n) {
    vector.Reserve(n);
}
struct UnkSwarmGroup_l748708;
static inline void ReserveFor(CRntVector<UnkSwarmGroup_l748708>& vector, u32 n) {
    fn_710065b430(reinterpret_cast<CRntVector<UnkRedenkiNamedList_ovb0084>*>(&vector), n);
}

// Grows the vector to exactly `n` elements, or destroys those past it.
template <class T>
static inline void Resize(CRntVector<T>& vector, u32 n) {
    if (vector.count < n) {
        ReserveFor(vector, n);
        for (u32 i = vector.count; i < n; ++i)
            new (&vector.data[i]) T();
    } else if (vector.count > n) {
        for (u64 i = n; i < vector.count; ++i)
            vector.data[i].~T();
    } else {
        return;
    }
    vector.count = n;
}

// A vector that frees its array when it goes away.
template <class T>
struct UnkOwned_l748708 : CRntVector<T> {
    UnkOwned_l748708() : CRntVector<T>(0xf) {}
    UnkOwned_l748708(UnkOwned_l748708&& other) : CRntVector<T>(static_cast<CRntVector<T>&&>(other)) {}
    ~UnkOwned_l748708() { this->Free(); }
};

// A group of the swarm: its members, a word and a name.
struct UnkSwarmGroup_l748708 {
    CRntVector<u32> members{0xf};
    u32 field_0x28 = 3;
    UnkEmptyStrId name;  // 0x30

    ~UnkSwarmGroup_l748708() {
        reinterpret_cast<CStrId*>(&name)->Reset();
        members.Free();
    }
};
static_assert(sizeof(UnkSwarmGroup_l748708) == 0x38, "layout");

struct UnkSwarmPair_l748708 {
    void* field_0x0 = nullptr;
    s64 field_0x8 = -1;
    ~UnkSwarmPair_l748708() {}
};

// A point of a path: the path's index and the point's.
struct UnkSwarmSlot_l74e028 {
    u32 path;
    u32 index;
    ~UnkSwarmSlot_l74e028() {}
    bool operator==(const UnkSwarmSlot_l74e028& other) const { return index == other.index && path == other.path; }
};

// The controller's dictionaries: they erase by moving the last entry down and grow by their step.
template <class V>
struct UnkSlotDictionary_l748708 : CRntSmallDictionary<UnkSwarmSlot_l74e028, V> {
    UnkSlotDictionary_l748708() : CRntSmallDictionary<UnkSwarmSlot_l74e028, V>(0xe) {}

    void Erase(V* entry) {
        u32 index = entry - this->values;
        V* value = &this->values[index];
        if (index != this->count - 1) {
            *value = this->values[this->count - 1];
            this->keys[index] = this->keys[this->count - 1];
        }
        --this->count;
    }
    void GrowBy(u32 n);
    void Insert(const UnkSwarmSlot_l74e028& key, const V& value) {
        if (this->count == this->capacity)
            GrowBy(this->step);
        this->keys[this->count] = key;
        this->values[this->count] = value;
        ++this->count;
    }
};

// Their growth steps, which the unit's own file defines over plain pairs of words.
struct UnkSwarmPair_ovb6;
using UnkSwarmPairs2_ovb6 = CRntSmallDictionary<UnkSwarmPair_ovb6, UnkSwarmPair_ovb6>;
using UnkSwarmWordsAndPairs_ovb6 = CRntSmallDictionary<UnkSwarmPair_ovb6, u32>;
void fn_710074e82c(UnkSwarmPairs2_ovb6* self, u32 n);
void fn_710074e938(UnkSwarmWordsAndPairs_ovb6* self, u32 n);

template <>
inline void UnkSlotDictionary_l748708<UnkSwarmSlot_l74e028>::GrowBy(u32 n) {
    fn_710074e82c(reinterpret_cast<UnkSwarmPairs2_ovb6*>(this), n + count);
}
template <>
inline void UnkSlotDictionary_l748708<f32>::GrowBy(u32 n) {
    fn_710074e938(reinterpret_cast<UnkSwarmWordsAndPairs_ovb6*>(this), n + count);
}

// What the paths' points and the paths answer.
struct UnkPathPoint_l748708 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const CVector3D* GetPosition();  // 0x18
    u8 pad_0x8[0x10];
    f32 chance;  // 0x18
};

struct UnkPath_l748708 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual u32 GetCount();                      // 0x28
    virtual UnkPathPoint_l748708* At(u32 index);  // 0x30
};

struct UnkPaths_l748708 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual u32 GetCount();                 // 0x28
    virtual UnkPath_l748708* At(u32 index);  // 0x30
};

// A collider's shape, here a segment between two points.
struct UnkSegmentShape_l748708 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetKind();  // 0x18: 1 for a segment
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void Update();  // 0x80
    u8 pad_0x8[0xa0];
    CVector2D from;  // 0xa8
    CVector2D to;    // 0xb0
    f32 field_0xb8;
};
static_assert(__builtin_offsetof(UnkSegmentShape_l748708, from) == 0xa8, "layout");

struct UnkCollider_l748708 {
    u8 pad_0x0[0x158];
    UnkSegmentShape_l748708* shape;  // 0x158
};

struct UnkCollisions_l748708;
struct UnkCollisionsVt_l748708 {
    void* pad_0x0[0x168 / 8];
    UnkCollider_l748708* (*Create)(UnkCollisions_l748708* self, const CStrId* name, const CStrId* id, const CStrId* c,
                                   const CStrId* kind, u32 layer, u32 f, u32 g, u64 h, s32 i, u64 j, s32 k, u64 l, s32 m,
                                   bool n, bool o, bool p);  // 0x168
};
struct UnkCollisions_l748708 {
    UnkCollisionsVt_l748708* vt;
};

struct UnkSwarmOwner_l748708 {
    u8 pad_0x0[0x2a0];
    base::reflection::ReflectedObject* collisions;  // 0x2a0
};

struct UnkSwarmTunables_l748708 {
    u8 pad_0x0[0x94];
    f32 linkDistance;  // 0x94
};

using UnkColliders_l748708 = UnkOwned_l748708<UnkCollider_l748708*>;
using UnkSlots_l748708 = UnkOwned_l748708<UnkSwarmSlot_l74e028>;

struct UnkSwarm_l748708;
struct UnkSwarmVt_l748708 {
    void* pad_0x0[0x1a8 / 8];
    UnkPath_l748708* (*GetPath)(UnkSwarm_l748708* self, u32 index);  // 0x1a8
};

void fn_710074e5ac(CRntVector<UnkColliders_l748708>* self, u32 n);  // Sets the count.
void fn_710074e6ec(CRntVector<UnkSlots_l748708>* self, u32 n);      // Sets the count.

// The list at `index`, growing the array to reach it.
inline UnkSlots_l748708& ListAt_l748708(CRntVector<UnkSlots_l748708>& lists, u32 index) {
    if (lists.grow_on_access && lists.count <= index) {
        u32 grown = lists.capacity;
        if (grown <= index && lists.step != 0)
            grown = lists.GrownCapacity(index);
        lists.Reserve(grown);
        fn_710074e6ec(&lists, index + 1);
    }
    return lists.data[index];
}

struct UnkSwarm_l748708 {
    UnkSwarmVt_l748708* vt;
    u8 pad_0x8[0x28];
    UnkSwarmOwner_l748708* owner;  // 0x30
    u8 pad_0x38[0x48];
    UnkPaths_l748708* paths;  // 0x80
    u8 pad_0x88[0x68];
    UnkSlotDictionary_l748708<UnkSwarmSlot_l74e028> nearest;  // 0xf0: the slot each slot leads to
    CRntVector<UnkSlots_l748708> links;         // 0x118
    CRntVector<UnkColliders_l748708> segments;  // 0x140
    CRntVector<u32> field_0x168;
    u8 pad_0x190[0x18];
    CRntVector<UnkSwarmGroup_l748708> groups;  // 0x1a8
    u8 pad_0x1d0[0x10];
    UnkSwarmTunables_l748708* tunables;  // 0x1e0
    u8 pad_0x1e8[0x48];
    CRntVector<UnkSwarmPair_l748708> pairs;  // 0x230
};

static_assert(__builtin_offsetof(UnkSwarm_l748708, links) == 0x118, "layout");
static_assert(__builtin_offsetof(UnkSwarm_l748708, groups) == 0x1a8, "layout");
static_assert(__builtin_offsetof(UnkSwarm_l748708, pairs) == 0x230, "layout");

// How far each slot is from the one it leads to.
struct UnkLinkSet_l748708 : UnkSlotDictionary_l748708<f32> {
    ~UnkLinkSet_l748708() {
        Clear();
        if (keys)
            allocator->Free(keys);
        if (values)
            allocator->Free(values);
    }
};

static inline UnkCollisions_l748708* AsCollisions(base::reflection::ReflectedObject* object) {
    if (object)
        return fn_710009d50c(object->refl_GetDynamicClass(), fn_7100723914())
                   ? reinterpret_cast<UnkCollisions_l748708*>(object)
                   : nullptr;
    return nullptr;
}

inline f32 DistanceSquared_l748708(const CVector3D& a, const CVector3D& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    f32 dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
}

// The same for the search over a path's points.
inline f32 PointDistanceSquared_l748708(const CVector3D& a, const CVector3D& b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z);
}

// Records that `from` leads to `to`, in place of a slot further away it led to before.
// NON_MATCHING(minor): x11 and x12 are swapped, and x9 and x10 where the last key moves down.
void fn_7100749ad0(UnkSwarm_l748708* self, UnkLinkSet_l748708* distances, const UnkSwarmSlot_l74e028* from,
                   const UnkSwarmSlot_l74e028* to) {
    f32* known = distances->Find(*from);
    const CVector3D* target = self->paths->At(to->path)->At(to->index)->GetPosition();
    const CVector3D* source = self->paths->At(from->path)->At(from->index)->GetPosition();
    f32 distance = DistanceSquared_l748708(*target, *source);
    if (known != distances->End()) {
        if (distance > *known)
            return;
        UnkSwarmSlot_l74e028* old_target = self->nearest.Find(*from);
        if (old_target != self->nearest.End())
            self->nearest.Erase(old_target);
        f32* old_distance = distances->Find(*from);
        if (old_distance != distances->End())
            distances->Erase(old_distance);
    }
    self->nearest.Insert(*from, *to);
    distances->Insert(*from, distance);
}

// The point a slot names, or null.
inline UnkPathPoint_l748708* PointAt_l748708(UnkSwarm_l748708* self, const UnkSwarmSlot_l74e028& slot) {
    UnkPath_l748708* path = self->vt->GetPath(self, slot.path);
    if (path && slot.index < path->GetCount())
        return path->At(slot.index);
    return nullptr;
}

// The slot after one on its path, the first again after the last.
inline UnkSwarmSlot_l74e028 NextSlot_l748708(UnkSwarm_l748708* self, const UnkSwarmSlot_l74e028& slot) {
    if (UnkPath_l748708* path = self->vt->GetPath(self, slot.path)) {
        u32 count = path->GetCount();
        u32 index = slot.index;
        u32 following = index == count - 1 ? 0 : index + 1;
        return {slot.path, count ? following : index};
    }
    return slot;
}

// A cell of the navigation mesh with what holds it closed.
struct UnkCellHolds_l748708 {
    u8 pad_0x0[0x18];
    u8 holds[8];  // 0x18
};
struct UnkHeldCell_l748708 {
    u8 pad_0x0[0x68];
    UnkCellHolds_l748708* holds;  // 0x68
};

static inline bool IsHeld(UnkNavMeshCell* cell) {
    return fn_710002fb70(reinterpret_cast<UnkHeldCell_l748708*>(cell)->holds->holds);
}

// Whether the way from a slot to the next one on its path is open: both are on the mesh, in cells nothing holds.
bool fn_7100749ebc(UnkSwarmController_l74e028* controller, UnkSwarmSlot_l74e028* slot) {
    UnkSwarm_l748708* self = reinterpret_cast<UnkSwarm_l748708*>(controller);
    UnkSwarmSlot_l74e028 next = NextSlot_l748708(self, *slot);
    UnkPathPoint_l748708* point = PointAt_l748708(self, *slot);
    UnkPathPoint_l748708* next_point = PointAt_l748708(self, next);
    CVector2D from;
    fn_710007b430(&from, point->GetPosition());
    CVector2D to;
    fn_710007b430(&to, next_point->GetPosition());

    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(sizeof(UnkNavMeshManager), 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    UnkNavMesh* mesh = manager->navmesh;
    u16 from_cell = CNavMesh_FindCellIndexAtPoint(mesh, &from, 0);
    u16 to_cell = CNavMesh_FindCellIndexAtPoint(mesh, &to, 0);
    if (from_cell == 0xffff || to_cell == 0xffff)
        return false;
    UnkNavMeshCell* first = fn_710027a328(mesh, from_cell);
    UnkNavMeshCell* second = fn_710027a328(mesh, to_cell);
    return !IsHeld(first) && !IsHeld(second);
}

// Where the way on from `to` is not open, both paths' lists take the other's slot.
static inline void Connect(UnkSwarm_l748708* self, UnkSwarmSlot_l74e028& from, UnkSwarmSlot_l74e028& to) {
    if (PointAt_l748708(self, to)->chance > 0.0f && !fn_7100749ebc(reinterpret_cast<UnkSwarmController_l74e028*>(self), &to)) {
        ListAt_l748708(self->links, from.path).PushBackCopy(to);
        ListAt_l748708(self->links, to.path).PushBackCopy(from);
    }
}

// NON_MATCHING(minor): the loop that fills the new groups has its offset and counter instructions in another order.
void fn_7100748708(UnkSwarmController_l748424* controller) {
    UnkSwarm_l748708* self = reinterpret_cast<UnkSwarm_l748708*>(controller);
    u32 count = self->paths->GetCount();
    Resize(self->groups, count + 1);
    Resize(self->pairs, count + 1);
    for (u32 i = 0; i < count + 1; ++i)
        reinterpret_cast<UnkSwarmGroup_l748708*>(fn_71007410a4(reinterpret_cast<UnkArray_fs*>(&self->groups), i))
            ->members.Clear();

    UnkCollisions_l748708* collisions = AsCollisions(self->owner->collisions);
    self->segments.Clear();
    if (count)
        fn_710074e5ac(&self->segments, count);
    self->field_0x168.Clear();
    self->nearest.Clear();
    self->links.Clear();
    if (count)
        fn_710074e6ec(&self->links, count);

    UnkLinkSet_l748708 set;
    if (count <= 1)
        return;
    f32 link_distance = self->tunables->linkDistance;
    f32 max_distance = link_distance * link_distance;
    for (u32 i = 0; i < count; ++i) {
        UnkPath_l748708* path = self->paths->At(i);
        for (u32 j = 0; j < path->GetCount() - 1; ++j) {
            char text[16];
            sprintf(text, "path%dseg%d", i, j);
            CStrId name(text, true);
            const CStrId* kind = &IdTable_l748708().field_0x1e70;
            UnkCollider_l748708* collider = collisions->vt->Create(collisions, &name, &name, &CStrId::Empty(), kind, 0x2000, 0, 1,
                                                                   0, -1, 0, -1, 0, -1, false, false, true);
            if (!collider)
                continue;
            fn_7100d35a98(reinterpret_cast<UnkEntry*>(collider), false);
            UnkSegmentShape_l748708* shape = collider->shape;
            if (shape && shape->GetKind() == 1) {
                CVector2D from;
                fn_710007b430(&from, path->At(j)->GetPosition());
                CVector2D to;
                fn_710007b430(&to, path->At(j + 1)->GetPosition());
                shape->from.x = from.x;
                shape->from.y = from.y;
                shape->to.x = to.x;
                shape->to.y = to.y;
                shape->field_0xb8 = -1.0f;
                shape->Update();
                self->segments[i].PushBackCopy(collider);
            }
        }

        for (u32 k = 0; k < count; ++k) {
            if (k == i)
                continue;
            UnkPath_l748708* other = self->paths->At(k);
            u32 last = other->GetCount() - 1;
            CVector3D start = *other->At(0)->GetPosition();
            CVector3D end = *other->At(last)->GetPosition();
            u32 near_start = 0;
            u32 near_end = 0;
            f32 start_distance = 3.40282347e+38f;
            f32 end_distance = 3.40282347e+38f;
            for (u32 p = 0; p < path->GetCount(); ++p) {
                UnkPathPoint_l748708* point = path->At(p);
                f32 to_start = PointDistanceSquared_l748708(start, *point->GetPosition());
                f32 to_end = PointDistanceSquared_l748708(end, *point->GetPosition());
                if (to_start < start_distance) {
                    start_distance = to_start;
                    near_start = p;
                }
                if (to_end < end_distance) {
                    end_distance = to_end;
                    near_end = p;
                }
            }

            UnkSwarmSlot_l74e028 here = {i, 0};
            UnkSwarmSlot_l74e028 there = {k, 0};
            bool start_apart = true;
            if (start_distance < max_distance) {
                start_apart = false;
                here.index = near_start;
                there.index = 0;
                fn_7100749ad0(self, &set, &here, &there);
                fn_7100749ad0(self, &set, &there, &here);
                Connect(self, here, there);
            }
            if (end_distance < max_distance && (near_start != near_end || start_apart)) {
                here.index = near_end;
                there.index = last;
                fn_7100749ad0(self, &set, &here, &there);
                fn_7100749ad0(self, &set, &there, &here);
                Connect(self, here, there);
            }
        }
    }
}
