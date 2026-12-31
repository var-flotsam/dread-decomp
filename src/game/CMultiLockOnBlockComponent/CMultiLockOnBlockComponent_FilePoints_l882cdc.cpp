// CMultiLockOnBlockComponent's unit (tools/tu_map.py unit 1339): numbers each linked actor and files its
// "try_to_activate_point_<n>" and "relax_point_<n>" keys, not locked and not ready, in the component's map of
// points by actor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkCallbackSet_7101a33fa0.h"
#include "game/UnkTU341.h"
#include "game/UnkTU437.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// The unit's two prefixes of a point's names.
struct UnkPointPrefixes_l882cdc {
    CStrId try_to_activate_point;
    CStrId relax_point;
};
extern UnkPointPrefixes_l882cdc g_unk_717272b758 __attribute__((visibility("hidden")));

// A string built from a string id out of line and destroyed as a string.
struct UnkPointName_l882cdc {
    alignas(8) u8 storage[sizeof(CRntString)];

    explicit UnkPointName_l882cdc(const CStrId* id) {
        CRntString_ConstructFromStrId(Str(), reinterpret_cast<const UnkPooledStrId*>(id));
    }
    ~UnkPointName_l882cdc() { CRntString_Destroy(Str()); }

    CRntString* Str() { return reinterpret_cast<CRntString*>(storage); }

    // Appends the point's number.
    void Append(u32 number) { fn_710007f688(reinterpret_cast<UnkMissionLogName_ovb0079*>(Str()), number); }

    u64 Key() {
        u64 key;
        fn_7100066630(&key, Str());
        return key;
    }
};

struct UnkPointActor_l882cdc;

struct UnkPointActorHandle_l882cdc : base::RefCounted {
    UnkPointActor_l882cdc* actor;  // 0x10
};

// Resolves the link once (while its state is 1).
static inline void ResolveLink(UnkCallbackSet_7101a33fa0& link) {
    if (link.field_0x30 == 1) {
        {
            base::UnkRefPtrMember fresh = fn_7100353be8(&link.path);
            fn_710031d208(&link.owner, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        link.field_0x30 = 2;
    }
}

static inline bool HasActor(UnkCallbackSet_7101a33fa0& link) {
    ResolveLink(link);
    if (!link.owner.ptr)
        return false;
    return static_cast<UnkPointActorHandle_l882cdc*>(link.owner.ptr)->actor != nullptr;
}

static inline UnkPointActor_l882cdc* LinkedActor(UnkCallbackSet_7101a33fa0& link) {
    ResolveLink(link);
    auto* handle = static_cast<UnkPointActorHandle_l882cdc*>(link.owner.ptr);
    return handle ? handle->actor : nullptr;
}

struct UnkLockOnPoint_l882cdc {
    bool locked;
    f32 timer;     // 0x4
    u64 lock_id;   // 0x8
    u64 relax_id;  // 0x10
    bool ready;    // 0x18
};

struct UnkLockOnPointNode_l882cdc {
    UnkPointActor_l882cdc* key;
    UnkLockOnPoint_l882cdc value;       // 0x8
    UnkLockOnPointNode_l882cdc* next;   // 0x28
    UnkLockOnPointNode_l882cdc* prev;   // 0x30
    UnkLockOnPointNode_l882cdc* chain;  // 0x38

    UnkLockOnPointNode_l882cdc(UnkPointActor_l882cdc* key, const UnkLockOnPoint_l882cdc& value)
        : key(key), value(value), next(nullptr), prev(nullptr), chain(nullptr) {}
};

struct UnkLockOnPointMap_l882cdc {
    base::IAllocator* allocator;
    u32 flags;
    u32 count;
    base::global::CRntVector<UnkLockOnPointNode_l882cdc*> buckets;  // 0x10
    UnkLockOnPointNode_l882cdc* last;                               // 0x38
    UnkLockOnPointNode_l882cdc* first;                              // 0x40

    // The bucket of a key, or null while there are none.
    UnkLockOnPointNode_l882cdc** BucketOf(const UnkPointActor_l882cdc* key) {
        return buckets.count ? &buckets[(u32)(u64)key % buckets.capacity] : nullptr;
    }

    UnkLockOnPointNode_l882cdc* NewNode(UnkPointActor_l882cdc* key, const UnkLockOnPoint_l882cdc& value) {
        void* memory = allocator->Allocate(sizeof(UnkLockOnPointNode_l882cdc), 8, flags);
        return memory ? new (memory) UnkLockOnPointNode_l882cdc(key, value) : nullptr;
    }

    void Insert(UnkPointActor_l882cdc* key, const UnkLockOnPoint_l882cdc& value) {
        UnkLockOnPointNode_l882cdc** bucket = BucketOf(key);
        UnkLockOnPointNode_l882cdc* chained = *bucket;
        UnkLockOnPointNode_l882cdc* node = NewNode(key, value);
        node->chain = chained;
        *bucket = node;
        if (!first) {
            first = node;
        } else if (last) {
            node->prev = last;
            last->next = node;
        }
        last = node;
        ++count;
    }
};

struct UnkMultiLockOnBlock_l882cdc {
    u8 pad_0x0[0x40];
    u32 point_count;  // 0x40
    u8 pad_0x44[0xa8 - 0x44];
    base::global::CRntVector<UnkCallbackSet_7101a33fa0> links;  // 0xa8
    UnkLockOnPointMap_l882cdc points;                           // 0xd0
};
static_assert(__builtin_offsetof(UnkMultiLockOnBlock_l882cdc, points) == 0xd0, "layout");

void fn_7100882cdc(UnkMultiLockOnBlock_l882cdc* self) {
    for (UnkCallbackSet_7101a33fa0 link : self->links) {
        if (HasActor(link)) {
            ++self->point_count;
            UnkLockOnPoint_l882cdc point;
            UnkPointName_l882cdc name(&g_unk_717272b758.try_to_activate_point);
            name.Append(self->point_count);
            point.locked = false;
            point.timer = 0.0f;
            point.ready = false;
            point.lock_id = name.Key();
            {
                UnkPointName_l882cdc relax(&g_unk_717272b758.relax_point);
                CRntString_Assign(name.Str(), relax.Str());
            }
            name.Append(self->point_count);
            point.relax_id = name.Key();
            self->points.Insert(LinkedActor(link), point);
        }
    }
}
