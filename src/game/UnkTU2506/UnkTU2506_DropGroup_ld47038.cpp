// Unit 2506: removes a collider's group from the group array, first taking the collider's record out of the
// group of every object it touches (both sides are told; a group left empty goes too).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGroupArray_ovb0244.h"
#include "game/UnkTU2506.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkDispatcher;
struct UnkEvent_d35cfc;

s32 fn_7100d35e34(UnkDispatcher* self, UnkEvent_d35cfc* event);
char* fn_7100d4a2e4(char*, char*);
char* fn_7100d4b638(char* p0, char* p1);
void fn_7100d4b4b0(UnkSlotGroup_ovb0244* self);
UnkSlotGroup_ovb0244* fn_7100d47434(UnkGroupArray_ovb0244* self, UnkSlotGroup_ovb0244* group);

// A counted reference to a weak handle; two of them are equal when they reach the same object.
struct UnkWeakRef_ld47038 {
    WeakHandle* handle;

    explicit UnkWeakRef_ld47038(WeakHandle* h) : handle(h) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkWeakRef_ld47038() {
        if (handle) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
    UnkWeakTarget* Get() const { return handle ? handle->target : nullptr; }
};

// A contact with the object of the first reference; what the listeners are told starts at the second.
struct UnkSlotRecord_ld47038 {
    UnkWeakRef_ld47038 object;
    u8 event[0x60];  // 0x8
    f32 value;       // 0x68
    u32 field_0x6c;

    UnkSlotRecord_ld47038& operator=(UnkSlotRecord_ld47038& other) {
        if (this != &other) {
            fn_7100d4a2e4(reinterpret_cast<char*>(&object), reinterpret_cast<char*>(&other.object));
            fn_7100d4b638(reinterpret_cast<char*>(event), reinterpret_cast<char*>(other.event));
            value = other.value;
        }
        return *this;
    }
};
static_assert(sizeof(UnkSlotRecord_ld47038) == 0x70);

// Up to 128 records, stored in place after their count.
struct UnkSlotGroup_ld47038 {
    u32 count;
    u8 storage[128 * sizeof(UnkSlotRecord_ld47038)];  // 0x4

    UnkSlotRecord_ld47038* begin() { return reinterpret_cast<UnkSlotRecord_ld47038*>(&storage); }
    UnkSlotRecord_ld47038* end() { return begin() + count; }
    // The last record takes the removed one's place.
    void Remove(UnkSlotRecord_ld47038* record) {
        *record = *(end() - 1);
        fn_7100d4b4b0(reinterpret_cast<UnkSlotGroup_ovb0244*>(this));
    }
};
static_assert(sizeof(UnkSlotGroup_ld47038) == 0x3804);

// Groups keyed by a weak reference, in two parallel arrays; Find gives End() when there is none.
struct UnkGroupMap_ld47038 {
    UnkSlotGroup_ld47038* groups;
    UnkWeakRef_ld47038* keys;
    u32 count;

    UnkSlotGroup_ld47038* End() { return &groups[count]; }
    UnkSlotGroup_ld47038* Find(const UnkWeakRef_ld47038& key) {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i].Get() == key.Get())
                return &groups[i];
        }
        return End();
    }
    UnkSlotGroup_ld47038* Find(UnkWeakTarget* object) {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i].Get() == object)
                return &groups[i];
        }
        return End();
    }
    // The group of the object a record touches.
    UnkSlotGroup_ld47038* FindTouched(const UnkSlotRecord_ld47038& record) { return Find(record.object); }
    void Erase(UnkSlotGroup_ld47038* group) {
        fn_7100d47434(reinterpret_cast<UnkGroupArray_ovb0244*>(this), reinterpret_cast<UnkSlotGroup_ovb0244*>(group));
    }
    void Erase(UnkWeakTarget* object) { Erase(Find(object)); }
};

struct UnkOwner_ld47038 {
    u8 pad_0x0[0xf0];
    UnkGroupMap_ld47038 map;  // 0xf0
};

static inline void Tell(UnkWeakTarget* object, UnkSlotRecord_ld47038& record) {
    fn_7100d35e34(reinterpret_cast<UnkDispatcher*>(object), reinterpret_cast<UnkEvent_d35cfc*>(record.event));
}

void fn_7100d47038(UnkTU2506Owner_ld46ca0* self, UnkCollider_ld46ca0* collider) {
    UnkGroupMap_ld47038& map = reinterpret_cast<UnkOwner_ld47038*>(self)->map;
    UnkWeakTarget* object = reinterpret_cast<UnkWeakTarget*>(collider);
    UnkSlotGroup_ld47038* group = map.Find(object);
    if (group == map.End())
        return;

    UnkWeakRef_ld47038 key(GetWeakHandle(object));
    for (UnkSlotRecord_ld47038& record : *group) {
        UnkSlotGroup_ld47038* other = map.FindTouched(record);
        if (other == map.End())
            continue;
        for (UnkSlotRecord_ld47038& mirror : *other) {
            if (mirror.object.Get() == key.Get()) {
                Tell(key.Get(), record);
                Tell(record.object.Get(), mirror);
                other->Remove(&mirror);
                if (other->count == 0)
                    map.Erase(other);
                break;
            }
        }
    }
    map.Erase(object);
}
