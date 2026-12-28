// Unit 1127: registers the doors on the owner's navmesh cells that its box touches in a list of weak
// handles, and drops those the box has left.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkAIComponent.h"
#include "game/UnkBox2D.h"
#include "game/UnkContactPointA5_b61.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU367.h"
#include "game/malloc.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkNavComponent_b66a4;
struct UnkNavPath_b66a4;
UnkNavPath_b66a4* fn_71006f4e78(UnkNavComponent_b66a4* self);
bool fn_71008d9638(char* p0);
bool fn_71008d9b14(char* p0);

template <u32 N>
struct UnkContactBuffer {
    u32 count;
    UnkContactPointA5_b61 points[N];
};

struct UnkDoorActor_l705830;
struct UnkDoorList_l705830 {
    void* owner;
    base::global::CRntVector<WeakHandle*> handles;  // 0x8
};
bool fn_7100705830(UnkDoorList_l705830* self, UnkDoorActor_l705830* actor);

namespace {

struct UnkShape_l7053a0 {
    struct Table {
        void* slots[0x98 / 8];
        void (*vf_0x98)(UnkShape_l7053a0*);
    };
    const Table* table;
    u8 pad_0x8[0x38];
    UnkBox2D box;  // 0x40
    u8 pad_0x50[0x10];
    u8 dirty;  // 0x60

    const UnkBox2D& Bounds() {
        if (dirty)
            table->vf_0x98(this);
        return box;
    }
};

struct UnkShapeOwner_l7053a0 {
    struct Table {
        void* slots[0x2a8 / 8];
        UnkShape_l7053a0* (*vf_0x2a8)(UnkShapeOwner_l7053a0*);
    };
    const Table* table;
};

struct UnkPosed_l7053a0 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
};

struct UnkDoorOwner_l7053a0 : UnkPosed_l7053a0 {
    base::global::CStrId* Key() {
        return reinterpret_cast<base::global::CStrId*>(reinterpret_cast<u8*>(this) + 0x30);
    }
    u8 pad_0x48[0x1f8 - 0x48];
    UnkShapeOwner_l7053a0* body;  // 0x1f8
    u8 pad_0x200[0x40];
    UnkAIComponent* ai;  // 0x240
};

struct UnkLock_l7053a0 {
    u8 pad_0x0[0x30];
    UnkPosed_l7053a0* actor;  // 0x30
    u8 pad_0x38[0x794 - 0x38];
    UnkBox2D box;  // 0x794
};

// A list with its count in front. Only the first `count` elements of the storage are constructed.
template <class T>
struct UnkFixedList_l7053a0 {
    u32 count;
    alignas(T) u8 storage[sizeof(T)];

    T* begin() { return reinterpret_cast<T*>(storage); }
    T* end() { return begin() + count; }
};

struct UnkPathObject_l7053a0 {
    const base::reflection::CType* (**vtable)(UnkPathObject_l7053a0*);
    u8 pad_0x8[0x11980 - 8];
    UnkFixedList_l7053a0<u16> ids;  // 0x11980
};

struct UnkCellDoor_l7053a0 {
    u32 field_0x0;
    WeakHandle* handle;  // 0x8
    u8 pad_0x10[8];
};

struct UnkCellDoors_l7053a0 {
    u8 pad_0x0[0x124];
    u32 count;  // 0x124
    // Storage for the entries; only the first `count` are constructed.
    u8 storage[sizeof(UnkCellDoor_l7053a0)];  // 0x128

    UnkCellDoor_l7053a0* begin() { return reinterpret_cast<UnkCellDoor_l7053a0*>(storage); }
    UnkCellDoor_l7053a0* end() { return begin() + count; }
};

struct UnkCellView_l7053a0 {
    u8 pad_0x0[0x68];
    UnkCellDoors_l7053a0* doors;  // 0x68
};

struct UnkPoint_l7053a0 {
    f32 x;
    f32 y;
};

// Grows the box to a point above it.
inline void IncludeUpper(UnkBox2D& box, const UnkPoint_l7053a0& p) {
    box.x0 = p.x > box.x0 ? box.x0 : p.x;
    box.y0 = p.y > box.y0 ? box.y0 : p.y;
    box.x1 = p.x < box.x1 ? box.x1 : p.x;
    box.y1 = p.y < box.y1 ? box.y1 : p.y;
}

// Grows the box to a point below it.
inline void IncludeLower(UnkBox2D& box, const UnkPoint_l7053a0& p) {
    box.x0 = box.x0 < p.x ? box.x0 : p.x;
    box.y0 = box.y0 < p.y ? box.y0 : p.y;
    box.x1 = box.x1 > p.x ? box.x1 : p.x;
    box.y1 = box.y1 > p.y ? box.y1 : p.y;
}

// The lock's box, 250 higher and lower.
inline UnkBox2D DoorBox(const UnkLock_l7053a0* lock) {
    UnkBox2D box = lock->box;
    IncludeUpper(box, UnkPoint_l7053a0{box.x1 + 0.0f, box.y1 + 250.0f});
    IncludeLower(box, UnkPoint_l7053a0{box.x0 + 0.0f, box.y0 + -250.0f});
    return box;
}

// Whether the lock's box meets `bounds`.
inline bool Touches(const UnkLock_l7053a0* lock, const UnkBox2D& bounds) {
    UnkBox2D box = DoorBox(lock);
    UnkContactBuffer<4> contacts;
    contacts.count = 0;
    return fn_710012b330(&box, &bounds, &contacts, true);
}

struct UnkHandleRef_l7053a0 {
    WeakHandle* handle;

    UnkHandleRef_l7053a0(const UnkHandleRef_l7053a0& other) : handle(nullptr) { AssignRef(&handle, other.handle); }
    ~UnkHandleRef_l7053a0() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
};

using UnkHandleRefs_l7053a0 = base::global::CRntVector<UnkHandleRef_l7053a0>;

inline void MoveNextDown(UnkHandleRefs_l7053a0& handles, u64 index) {
    UnkHandleRef_l7053a0* at = &handles.data[index];
    new (at) UnkHandleRef_l7053a0(at[1]);
    (&handles.data[index])[1].~UnkHandleRef_l7053a0();
}

inline void EraseAt(UnkHandleRefs_l7053a0& handles, u32 index) {
    if (index < handles.count) {
        handles.data[index].~UnkHandleRef_l7053a0();
        for (u32 i = index; i < handles.count - 1; ++i)
            MoveNextDown(handles, i);
        handles.count = handles.count - 1;
    }
}

inline UnkNavMeshManager* GetNavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

}  // namespace

struct UnkPartC_l5421d8;

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71007053a0(UnkPartC_l5421d8* part, f32) {
    UnkDoorList_l705830* self = reinterpret_cast<UnkDoorList_l705830*>(part);
    UnkNavMesh* navmesh = GetNavMeshManager()->navmesh;
    if (!navmesh)
        return;
    UnkShapeOwner_l7053a0* body = static_cast<UnkDoorOwner_l7053a0*>(self->owner)->body;
    if (!body)
        return;
    UnkShape_l7053a0* shape = body->table->vf_0x2a8(body);
    if (!shape)
        return;
    const UnkBox2D& bounds = shape->Bounds();

    if (UnkAIComponent* ai = static_cast<UnkDoorOwner_l7053a0*>(self->owner)->ai) {
        if (UnkNavigation* navigation = fn_71010fccf8(ai)) {
            UnkPathObject_l7053a0* path = reinterpret_cast<UnkPathObject_l7053a0*>(
                fn_71006f4e78(reinterpret_cast<UnkNavComponent_b66a4*>(navigation)));
            if (path && fn_710009d50c(path->vtable[0](path), fn_71002acd74())) {
                for (u16 id : path->ids) {
                    UnkCellDoors_l7053a0* doors =
                        reinterpret_cast<UnkCellView_l7053a0*>(fn_710027a33c(navmesh, id))->doors;
                    if (!doors)
                        continue;
                    for (UnkCellDoor_l7053a0& entry : *doors) {
                        WeakHandle* handle = entry.handle;
                        if (!handle || !handle->target)
                            continue;
                        UnkDoorLock* door = fn_71002af860(handle->target);
                        if (!door || !fn_71008d0db4(reinterpret_cast<UnkDoorLife_l8d0250*>(door)))
                            continue;
                        UnkLock_l7053a0* lock = reinterpret_cast<UnkLock_l7053a0*>(door);
                        UnkPosed_l7053a0* actor = lock->actor;
                        if (fn_71008d9b14(reinterpret_cast<char*>(door))) {
                            if (!fn_71008d9638(reinterpret_cast<char*>(door)) &&
                                !(actor->x > static_cast<UnkDoorOwner_l7053a0*>(self->owner)->x))
                                continue;
                        } else if (!(actor->x < static_cast<UnkDoorOwner_l7053a0*>(self->owner)->x)) {
                            continue;
                        }
                        if (Touches(lock, bounds) &&
                            fn_7100705830(self, reinterpret_cast<UnkDoorActor_l705830*>(actor)))
                            fn_71008d0740(reinterpret_cast<UnkDoorLife_b44a2*>(door), true,
                                          static_cast<UnkDoorOwner_l7053a0*>(self->owner)->Key());
                    }
                }
            }
        }
    }

    UnkHandleRefs_l7053a0& handles = reinterpret_cast<UnkHandleRefs_l7053a0&>(self->handles);
    if (handles.count != 0) {
        for (UnkHandleRef_l7053a0* it = handles.data; handles.data + handles.count != it;) {
            WeakHandle* handle = it->handle;
            if (handle && handle->target) {
                if (UnkDoorLock* door = fn_71002af860(handle->target)) {
                    if (!Touches(reinterpret_cast<UnkLock_l7053a0*>(door), bounds)) {
                        fn_71008d0740(reinterpret_cast<UnkDoorLife_b44a2*>(door), false,
                                      static_cast<UnkDoorOwner_l7053a0*>(self->owner)->Key());
                        u32 index = static_cast<u32>(it - handles.data);
                        EraseAt(handles, index);
                        it = handles.data + index;
                        continue;
                    }
                }
            }
            ++it;
        }
    }
}
