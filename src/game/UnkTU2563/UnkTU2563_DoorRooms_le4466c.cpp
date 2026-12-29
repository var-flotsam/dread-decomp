// Unit 2563 (CMinimapData): for every door, records the heat and freeze rooms that hold a point 150 units out from
// the middle of either of the door's two frames.

#include <new>
#include <type_traits>

#include "base/UnkCloneRecords.h"
#include "base/UnkCollectionIter.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU2563.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkDoorFrame_le4466c {
    CVector2D min;
    CVector2D max;

    CVector2D Middle() const { return (min + max) * 0.5f; }
};

// A door's record: its two frames and the rooms it leads into.
struct UnkDoorRecord_le4466c {
    u8 pad_0x0[0x8];
    UnkDoorFrame_le4466c left;   // 0x8
    UnkDoorFrame_le4466c right;  // 0x18
    u8 pad_0x28[0x10];
    base::UnkStrIdVec rooms;  // 0x38

    ~UnkDoorRecord_le4466c() { fn_7100e4a1d0(reinterpret_cast<UnkRecord60*>(this)); }

    bool HasRoom(const CStrId& room) const {
        for (u32 i = 0; i < rooms.count; ++i)
            if (rooms.data[i] == room)
                return true;
        return false;
    }
    // UnkStrIdVec::PushBack, with the id copied by its copy constructor.
    void Push(const CStrId& room) {
        const u32 n = rooms.count;
        u32 capacity = rooms.capacity;
        if (capacity <= n && rooms.step != 0)
            capacity = (n / rooms.step + 1) * rooms.step;
        if ((s32)n >= (s32)capacity)
            for (;;) {
            }
        rooms.Reserve(capacity);
        new (&rooms.data[rooms.count]) CStrId(room);
        ++rooms.count;
    }
    void AddRoom(const CStrId& room) {
        if (!HasRoom(room))
            Push(room);
    }
};
static_assert(sizeof(UnkDoorRecord_le4466c) == 0x60, "UnkDoorRecord_le4466c layout");

struct UnkMinimapDoors_le4466c {
    u8 pad_0x0[0x6140];
    CRntSmallDictionary<CStrId, UnkDoorRecord_le4466c> doors;  // 0x6140
};

struct UnkRoomShape_le4466c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual bool Contains(const CVector2D* point);  // 0x50
};

struct UnkRoomOwner_le4466c {
    u8 pad_0x0[0x30];
    CStrId id;  // 0x30
};

struct UnkRoomTracker_le4466c {
    u8 pad_0x0[0x18];
    UnkRoomOwner_le4466c* owner;  // 0x18
    u8 pad_0x20[0x10];
    UnkRoomShape_le4466c* shape;  // 0x30
};

struct UnkRoomComponent_le4466c : ReflectedObject {
    u8 pad_0x8[0x10];
    void* owner;  // 0x18
};

struct UnkRoomHandle_le4466c {
    u8 pad_0x0[0x10];
    UnkRoomComponent_le4466c* component;  // 0x10
};

struct UnkRoomHandleList_le4466c {
    UnkRoomHandle_le4466c** data;
    u32 count;
};

// The heat rooms' and the freeze rooms' handles.
struct UnkHandleList_b0223;
UnkHandleList_b0223* fn_7100a26740();
char* fn_7100a23208();

// CRntVector with its elements kept as bytes: only the accessors know their type. (The original keeps one copy of the
// old array through a growth; with an array of typed pointers the compiler makes two.)
template <class T>
struct UnkRawVector_le4466c : CRntVector<std::aligned_storage_t<sizeof(T), alignof(T)>> {
    using Slot = std::aligned_storage_t<sizeof(T), alignof(T)>;
    using CRntVector<Slot>::CRntVector;

    T* begin() { return reinterpret_cast<T*>(this->data); }
    T* end() { return reinterpret_cast<T*>(this->data + this->count); }
    void Add(const T& value) { this->PushBackCopy(reinterpret_cast<const Slot&>(value)); }
};

using UnkRoomTrackers_le4466c = UnkRawVector_le4466c<UnkRoomTracker_le4466c*>;

// Appends the tracker of every component of the class GetClass gives.
template <const CClass* (*GetClass)()>
inline void CollectTrackers_le4466c(UnkRoomTrackers_le4466c& trackers, UnkRoomHandleList_le4466c* list) {
    for (UnkRoomHandle_le4466c **h = list->data, **end = list->data + list->count; h != end; ++h) {
        UnkRoomHandle_le4466c* handle = *h;
        if (!handle)
            continue;
        UnkRoomComponent_le4466c* component = handle->component;
        if (!component || !fn_710009d50c(component->refl_GetDynamicClass(), GetClass()))
            continue;
        UnkRoomTracker_le4466c* tracker = reinterpret_cast<UnkRoomTracker_le4466c*>(fn_710028aca8(component->owner));
        if (tracker)
            trackers.Add(tracker);
    }
}

// A position in the doors' table: the record it stands at, by reference.
struct UnkDoorIter_le4466c {
    base::UnkIterValue<UnkDoorRecord_le4466c, CStrId> current;

    UnkDoorIter_le4466c(const CStrId* key, UnkDoorRecord_le4466c* door) { current.SetRef(key, door); }

    UnkDoorIter_le4466c& operator++() {
        ++current.ref.index;
        ++current.ref.element;
        return *this;
    }
    bool operator!=(const UnkDoorIter_le4466c& other) const { return current.ref.index != other.current.ref.index; }
};

void fn_7100e4466c(UnkMinimapDoors_le4466c* self) {
    UnkRoomTrackers_le4466c trackers(0xf);
    trackers.Reserve(10);
    CollectTrackers_le4466c<fn_7100a259f4>(trackers, reinterpret_cast<UnkRoomHandleList_le4466c*>(fn_7100a26740()));
    CollectTrackers_le4466c<fn_7100a226c4>(trackers, reinterpret_cast<UnkRoomHandleList_le4466c*>(fn_7100a23208()));

    for (UnkDoorIter_le4466c it(self->doors.keys, self->doors.values);
         it != UnkDoorIter_le4466c(self->doors.keys + self->doors.count, self->doors.values + self->doors.count);
         ++it) {
        const UnkDoorRecord_le4466c& door = it.current.Element();
        CVector2D left = door.left.Middle() - CVector2D{150.0f, 0.0f};
        CVector2D right = door.right.Middle() + CVector2D{150.0f, 0.0f};
        CStrId leftRoom;
        CStrId rightRoom;
        for (UnkRoomTracker_le4466c **t = trackers.begin(), **end = trackers.end(); t != end; ++t) {
            UnkRoomTracker_le4466c* tracker = *t;
            UnkRoomShape_le4466c* shape = tracker->shape;
            if (!shape)
                continue;
            if (shape->Contains(&left)) {
                leftRoom = tracker->owner->id;
                it.current.Element().AddRoom(leftRoom);
            }
            if (shape->Contains(&right)) {
                rightRoom = tracker->owner->id;
                it.current.Element().AddRoom(rightRoom);
            }
        }
    }

    trackers.Free();
}

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
