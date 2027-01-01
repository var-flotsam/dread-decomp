// UnkTU811 (CEmmyAIComponent's unit): plans the E.M.M.I.'s patrol route. Wandering it only names its next goal;
// otherwise it searches a path to a random goal of the current key's lists, or tries their goals in order while some
// are blocked.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cfloat>
#include <new>

#include "base/UnkCountedArray.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/UnkInnerVec.h"
#include "game/UnkTU811.h"
#include "reflected/CCharClassEmmyAIComponent.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

extern "C" int rand();

struct UnkRegistered_l6fa9a0;
struct UnkRegistry_l6fa9a0;
struct UnkEmmyPatrol_ovb0118;
struct UnkEmmyComp_b0275;
struct UnkPathSearch_l560600;
struct UnkPathRequest_l560600;
struct UnkPathOwner_b56a3;
struct UnkPathList_b56a3;
void fn_7100560600(UnkPathSearch_l560600* self, const UnkPathRequest_l560600* request);  // starts a search
bool fn_71005608ec(UnkEmmyComp_b0275* self);                                             // steps it
void fn_7100560a78(UnkPathOwner_b56a3* self, UnkPathList_b56a3* list);                   // copies a path found
void fn_710056041c(UnkOuterVec* self, const UnkInnerVec* value);                         // appends a list

// An object of the patrol graph.
struct UnkPatrolItem_l5554a0;
// The object of the graph nearest to a point.
UnkRegistered_l6fa9a0* fn_71006fa9a0(UnkRegistry_l6fa9a0* self, const base::math::CVector2D* point, bool force, u32 mode);

// One list of object ids.
struct UnkPatrolIds_l5554a0 {
    CRntVector<u32> ids;

    UnkPatrolIds_l5554a0(UnkPatrolIds_l5554a0&& other) : ids(static_cast<CRntVector<u32>&&>(other.ids)) {}
    ~UnkPatrolIds_l5554a0() { ids.Free(); }
};
static_assert(sizeof(UnkPatrolIds_l5554a0) == 0x28, "UnkPatrolIds_l5554a0 layout");

// The lists filed under one key, and how often they are gone through before the next key's.
struct UnkPatrolLists_l5554a0 {
    CRntVector<UnkPatrolIds_l5554a0> lists;
    u32 repeats;  // 0x28
};

// Parallel arrays of values and their keys.
template <class T>
struct UnkPatrolIndex_l5554a0 {
    T* values;                    // 0x0
    u32* keys;                    // 0x8
    u32 count;                    // 0x10
    u32 capacity;                 // 0x14
    u32 step;                     // 0x18
    u32 flags;                    // 0x1c
    base::IAllocator* allocator;  // 0x20

    // The position of `key`, or the count when it is not filed.
    u64 IndexOf(u32 key) const {
        u64 i = 0;
        for (; i != count; ++i) {
            if (keys[i] == key)
                break;
        }
        return i;
    }
    T* Find(u32 key) {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i] == key)
                return &values[i];
        }
        return &values[count];
    }
    bool Contains(u32 key) { return Find(key) != &values[count]; }
    T& operator[](u32 key) {
        const u64 i = IndexOf(key);
        return values[i];
    }
};

struct UnkPatrolGraph_l5554a0 {
    u8 pad_0x0[0x18];
    UnkPatrolIndex_l5554a0<UnkPatrolLists_l5554a0> records;  // 0x18
    UnkPatrolIndex_l5554a0<UnkPatrolItem_l5554a0*> index;    // 0x40
    u8 pad_0x68[0x30];
    CRntVector<u32> keys;  // 0x98

    UnkPatrolItem_l5554a0* Get(u32 id) { return index.Contains(id) ? index[id] : nullptr; }
    UnkPatrolItem_l5554a0* Nearest(const base::math::CVector2D* point, bool tunnels) {
        return reinterpret_cast<UnkPatrolItem_l5554a0*>(
            fn_71006fa9a0(reinterpret_cast<UnkRegistry_l6fa9a0*>(this), point, tunnels, 1));
    }
};
static_assert(__builtin_offsetof(UnkPatrolGraph_l5554a0, keys) == 0x98, "UnkPatrolGraph_l5554a0 layout");

// A step of the route: an object with the step after it and what it takes to get there.
struct UnkRouteStep_l5554a0 {
    void** vtable;
    UnkPatrolItem_l5554a0* item;   // 0x8
    UnkRouteStep_l5554a0* parent;  // 0x10
    f32 cost;                      // 0x18
    f32 estimate;                  // 0x1c

    explicit UnkRouteStep_l5554a0(UnkPatrolItem_l5554a0* item)
        : vtable(g_unk_7101a48c20 + 2), item(item), parent(nullptr), cost(FLT_MAX), estimate(FLT_MAX) {}
    UnkRouteStep_l5554a0(const UnkRouteStep_l5554a0& other)
        : vtable(g_unk_7101a48c20 + 2),
          item(other.item),
          parent(other.parent),
          cost(other.cost),
          estimate(other.estimate) {}
};

// The step as the route holds it.
struct UnkRouteNode_l5554a0 {
    UnkRouteStep_l5554a0 step;
    UnkRouteNode_l5554a0* next;  // 0x20

    explicit UnkRouteNode_l5554a0(const UnkRouteStep_l5554a0& step) : step(step), next(nullptr) {}
};
static_assert(sizeof(UnkRouteNode_l5554a0) == 0x28, "UnkRouteNode_l5554a0 layout");

// The route: a list of steps.
struct UnkRoute_l5554a0 {
    u8 pad_0x0[0x10];
    u32 count;                    // 0x10
    UnkRouteNode_l5554a0* head;   // 0x18
    UnkRouteNode_l5554a0* tail;   // 0x20
    base::IAllocator* allocator;  // 0x28
    u32 flags;                    // 0x30

    void Clear() {
        for (UnkRouteNode_l5554a0* node = head; node;) {
            UnkRouteNode_l5554a0* next = node->next;
            allocator->Free(node);
            node = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
    void PushFront(const UnkRouteStep_l5554a0& step) {
        void* p = allocator->Allocate(sizeof(UnkRouteNode_l5554a0), 8, flags);
        if (!p)
            return;
        UnkRouteNode_l5554a0* node = new (p) UnkRouteNode_l5554a0(step);
        if (count == 0) {
            head = node;
            tail = node;
            count = 1;
        } else {
            node->next = head;
            head = node;
            ++count;
        }
    }
};

typedef base::UnkCountedArray<CStrId, 100> UnkBlockedIds_l5554a0;

// Releases the blocked ids.
static inline void ClearBlocked(UnkBlockedIds_l5554a0& ids) {
    for (u32 i = 0; i < ids.count; ++i)
        ids.begin()[i].~CStrId();
    ids.count = 0;
}

// What a search is asked for.
struct UnkPatrolRequest_l5554a0 {
    u64 field_0x0;
    bool tunnels;                    // 0x8
    u32 mode;                        // 0xc
    UnkPatrolItem_l5554a0* target;   // 0x10
    UnkPatrolItem_l5554a0* origin;   // 0x18
    UnkBlockedIds_l5554a0* blocked;  // 0x20

    UnkPatrolRequest_l5554a0(UnkPatrolItem_l5554a0* target, UnkPatrolItem_l5554a0* origin)
        : field_0x0(0), mode(1), target(target), origin(origin), blocked(nullptr) {}
};

struct UnkPatrolSearch_l5554a0 {
    u8 pad_0x0[0x15f0];
    s32 state;  // 0x15f0
};

struct UnkPatrolFinder_l5554a0 {
    u8 pad_0x0[0x16d0];
    UnkPatrolSearch_l5554a0 search;  // 0x16d0
};

struct UnkPatrolAI_l5554a0 {
    u8 pad_0x0[0x296c0];
    UnkPatrolFinder_l5554a0* finder;  // 0x296c0
    u8 pad_0x296c8[0x29ee0 - 0x296c8];
    CCharClassEmmyAIComponent* tuning;  // 0x29ee0
    u8 pad_0x29ee8[0x2a5a8 - 0x29ee8];
    UnkBlockedIds_l5554a0 blocked;  // 0x2a5a8
};
static_assert(__builtin_offsetof(UnkPatrolAI_l5554a0, blocked) == 0x2a5a8, "UnkPatrolAI_l5554a0 layout");

struct UnkPatrol_l5554a0 {
    CRntVector<UnkPatrolIds_l5554a0> pending;  // 0x0: what is left of the current key's lists
    u8 pad_0x28[8];
    u32 repeats;                    // 0x30: how often the key's lists are still gone through
    UnkPatrolGraph_l5554a0* graph;  // 0x38
    u32 keyIndex;                   // 0x40
    UnkRoute_l5554a0 route;         // 0x48
    bool wandering;                 // 0x80
    UnkPatrolAI_l5554a0* ai;        // 0x88

    u32 Key() const { return graph->keys[keyIndex]; }
    void Wrap() {
        if (keyIndex >= graph->keys.count)
            keyIndex = 0;
    }
};

static_assert(__builtin_offsetof(UnkPatrol_l5554a0, ai) == 0x88, "UnkPatrol_l5554a0 layout");

// Makes the path the request asks for the route.
static inline void Search(UnkPatrolFinder_l5554a0* finder, const UnkPatrolRequest_l5554a0& request, UnkRoute_l5554a0& route) {
    if (!finder)
        return;
    UnkPatrolSearch_l5554a0* search = &finder->search;
    fn_7100560600(reinterpret_cast<UnkPathSearch_l560600*>(search),
                  reinterpret_cast<const UnkPathRequest_l560600*>(&request));
    while (fn_71005608ec(reinterpret_cast<UnkEmmyComp_b0275*>(search))) {
    }
    if (search->state == 3)
        fn_7100560a78(reinterpret_cast<UnkPathOwner_b56a3*>(search), reinterpret_cast<UnkPathList_b56a3*>(&route));
    else
        route.Clear();
}

// Takes the list at `index` out, moving the later ones down.
static inline void Erase(CRntVector<UnkPatrolIds_l5554a0>& lists, u32 index) {
    if (index < lists.count) {
        lists.data[index].~UnkPatrolIds_l5554a0();
        for (u32 i = index; i < lists.count - 1; ++i) {
            UnkPatrolIds_l5554a0* ids = lists.data + i;
            new (ids) UnkPatrolIds_l5554a0(static_cast<UnkPatrolIds_l5554a0&&>(ids[1]));
            (lists.data + i)[1].~UnkPatrolIds_l5554a0();
        }
        lists.count = lists.count - 1;
    }
}

// Takes a random list out of the pending ones, filled again when they are used up, and one of its ids at random.
static inline u32 Draw(UnkPatrol_l5554a0* self) {
    const UnkPatrolLists_l5554a0& record = self->graph->records[self->Key()];
    if (self->pending.count == 0) {
        for (const UnkPatrolIds_l5554a0 *it = record.lists.begin(), *end = record.lists.end(); it != end; ++it)
            fn_710056041c(reinterpret_cast<UnkOuterVec*>(&self->pending), reinterpret_cast<const UnkInnerVec*>(it));
        if (self->repeats == 0)
            self->repeats = record.repeats;
    }
    const u32 i = static_cast<u32>(rand()) % self->pending.count;
    const CRntVector<u32>& ids = self->pending[i].ids;
    const u32 id = ids[static_cast<u32>(rand()) % ids.count];
    Erase(self->pending, i);
    return id;
}

// Searches the current key's objects in order until one has a path.
static inline void Follow(UnkPatrol_l5554a0* self, const base::math::CVector2D* target) {
    const UnkPatrolLists_l5554a0& record = self->graph->records[self->Key()];
    for (const UnkPatrolIds_l5554a0 *it = record.lists.begin(), *end = record.lists.end(); it != end; ++it) {
        for (u32 i = 0;; ++i) {
            if (self->route.count != 0)
                return;
            if (i >= it->ids.count)
                break;
            const u32 id = it->ids[i];
            UnkPatrolItem_l5554a0* item = self->graph->Get(id);
            UnkPatrolItem_l5554a0* nearest = self->graph->Nearest(target, self->ai->tuning->bCanUseTunnels);
            if (item && nearest) {
                UnkPatrolAI_l5554a0* ai = self->ai;
                UnkPatrolRequest_l5554a0 request(nearest, item);
                request.tunnels = ai->tuning->bCanUseTunnels;
                request.blocked = &ai->blocked;
                Search(self->ai->finder, request, self->route);
            }
        }
    }
}

// CLEANUP(steering): asm("" ::: "memory") before the last ClearBlocked: self->ai is read again on every way there.
void fn_71005554a0(UnkEmmyPatrol_ovb0118* patrol, const base::math::CVector2D* target, bool wander) {
    UnkPatrol_l5554a0* self = reinterpret_cast<UnkPatrol_l5554a0*>(patrol);
    if (!self->ai->tuning->plans_patrol_route)
        return;
    if (self->graph && self->graph->keys.count != 0) {
        u32 first = -1;
        for (;;) {
            self->Wrap();
            if (!wander && self->ai->blocked.count != 0) {
                self->pending.Clear();
                self->repeats = 0;
                if (first == static_cast<u32>(-1)) {
                    first = self->keyIndex;
                } else if (first == self->keyIndex) {
                    // Every key was tried.
                    ClearBlocked(self->ai->blocked);
                    continue;
                }
                Follow(self, target);
            } else {
                const u32 id = Draw(self);
                UnkPatrolItem_l5554a0* item = self->graph->Get(id);
                if (wander) {
                    self->route.Clear();
                    self->route.PushFront(UnkRouteStep_l5554a0(item));
                } else {
                    UnkPatrolItem_l5554a0* nearest = self->graph->Nearest(target, self->ai->tuning->bCanUseTunnels);
                    if (item && nearest) {
                        UnkPatrolRequest_l5554a0 request(nearest, item);
                        request.tunnels = self->ai->tuning->bCanUseTunnels;
                        Search(self->ai->finder, request, self->route);
                    }
                }
            }
            self->wandering = wander;
            if (self->pending.count == 0) {
                if (self->repeats == 0 || --self->repeats == 0)
                    ++self->keyIndex;
            }
            if (self->ai->blocked.count == 0)
                break;
            if (self->route.count != 0) {
                ClearBlocked(self->ai->blocked);
                break;
            }
        }
    }
    // A memory barrier: self->ai is read again after it (see above the function).
    asm("" ::: "memory");
    ClearBlocked(self->ai->blocked);
}
