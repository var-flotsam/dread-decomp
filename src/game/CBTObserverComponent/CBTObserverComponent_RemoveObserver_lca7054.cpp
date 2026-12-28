// CBTObserverComponent unit: removes the observer with a numeric id from the manager's parallel arrays
// (the last one takes its place) and from every group's list, then releases it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBreakableTileGroup.h"
#include "types.h"

struct UnkObserver_lca7054 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
};

struct UnkObserverGroup_lca7054 {
    u8 pad_0x0[0x8];
    UnkObserver_lca7054** data;  // 0x8
    u32 count;                   // 0x10
    u8 pad_0x14[0x1c];
    UnkObserverGroup_lca7054* next;  // 0x30

    void Remove(UnkObserver_lca7054* observer) {
        for (u32 i = 0; i < count; ++i) {
            if (data[i] == observer) {
                __builtin_memcpy(&data[i], &data[i + 1], static_cast<u64>(count - i - 1) * sizeof(data[0]));
                --count;
                break;
            }
        }
    }
};

struct UnkObserverManager_lca7054 {
    u8 pad_0x0[0x48];
    UnkObserverGroup_lca7054* groups;  // 0x48
    u8 pad_0x50[0x40];
    UnkObserver_lca7054** values;  // 0x90
    u32* keys;                     // 0x98
    u32 count;                     // 0xa0

    UnkObserver_lca7054** End() { return &values[count]; }
    UnkObserver_lca7054** Find(u32 key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
    void MoveLastTo(u64 index) {
        values[index] = values[count - 1];
        keys[index] = keys[count - 1];
    }
    void EraseAt(u32 index) {
        if (index != count - 1)
            MoveLastTo(index);
        --count;
    }
    UnkObserver_lca7054** Erase(u32 index) {
        EraseAt(index);
        return values + index;
    }
};

struct UnkBreakableTileGroupData;

bool fn_7100ca7054(UnkObserverManager_lca7054* self, u32 id) {
    UnkObserver_lca7054** it = self->Find(id);
    if (it == self->End())
        return false;

    UnkObserver_lca7054* observer = *it;
    self->Erase(it - self->values);
    for (UnkObserverGroup_lca7054* group = self->groups; group; group = group->next)
        group->Remove(observer);
    fn_7100ca07a8(reinterpret_cast<UnkBreakableTileGroupData*>(observer));
    observer->vf_0x10();
    return true;
}
