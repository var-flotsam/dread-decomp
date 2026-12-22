// Unit 2626: drops every entry of a keyed sound-handle table whose sound has ended, gathering the
// keys first in a static list. Names and layouts are placeholders.
#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "base/snd/SoundHandle.h"
#include "game/UnkTU101.h"
#include "types.h"

struct UnkSoundObject_b50;

struct base::snd::SoundSlot {
    UnkSoundObject_b50* object;
    s64 serial;
};

namespace {
alignas(8) char unk_statics_0[0x20];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 0x20 bytes of statics between the key list's guard and the list
void refl_UnkStaticsUse_7100fcd7f0(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}

struct UnkSoundHandleTable_lfcd7f0;

// An entry's place in a table.
struct UnkSoundHandleIter_lfcd7f0 {
    UnkSoundHandleTable_lfcd7f0* table;
    base::snd::SoundHandle* entry;

    base::snd::SoundHandle& operator*() const { return *entry; }
};

// Sound handles kept in one array and their keys in a parallel one.
struct UnkSoundHandleTable_lfcd7f0 {
    u8 pad_0x0[0x10];
    base::snd::SoundHandle* handles;  // 0x10
    u64* keys;                        // 0x18
    u32 count;                        // 0x20

    UnkSoundHandleIter_lfcd7f0 begin() { return {this, handles}; }
    UnkSoundHandleIter_lfcd7f0 end() { return {this, handles + count}; }
    base::snd::SoundHandle* End() { return handles + count; }

    // Removes entry `i` by moving the last one into its place.
    void EraseAt(u32 i) {
        base::snd::SoundHandle& handle = handles[i];
        if (i != count - 1) {
            handle = handles[count - 1];
            keys[i] = keys[count - 1];
        }
        count = count - 1;
    }

    // The entry stored under `key`, or the end.
    base::snd::SoundHandle* FindEntry(const u64& key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &handles[i];
        return End();
    }
};

// The keys gathered for removal, kept between calls so the array is reused.
struct UnkKeyList_2626 {
    base::global::CRntVector<u64> keys;

    UnkKeyList_2626() : keys(0xf) {}
    ~UnkKeyList_2626();  // fn_7100fca440
};

// The object an entry's handle names, if it is still the one the handle was made for.
static inline UnkSoundObject_b50* Get(const base::snd::SoundHandle* handle) {
    if (!handle->ref)
        return nullptr;
    const bool valid = (handle->serial != -1) & (handle->ref->serial == handle->serial);
    return valid ? handle->ref->object : nullptr;
}

// The object a handle names while it is still the one the handle was made for.
static inline UnkSoundObject_b50* Resolve(const base::snd::SoundHandle& handle) {
    if (handle.ref && handle.ref->serial == handle.serial && handle.serial != -1)
        return handle.ref->object;
    return nullptr;
}

// CLEANUP(steering): padding: the unit's unwritten 0x20 bytes of statics between the key list's guard and the list
void fn_7100fcd7f0(void* self) {
    UnkSoundHandleTable_lfcd7f0* table = static_cast<UnkSoundHandleTable_lfcd7f0*>(self);
    static UnkKeyList_2626 s_ended;
    base::global::CRntVector<u64>& ended = s_ended.keys;

    ended.count = 0;
    if (table->count == 0)
        return;
    UnkSoundHandleIter_lfcd7f0 it = table->begin(), end = table->end();
    for (; it.entry != end.entry; ++it.entry) {
        if (Get(&*it) == Resolve(g_unk_7108b6c460)) {
            u32 index = it.entry - table->handles;
            ended.PushBack(table->keys[index]);
        }
    }

    for (const u64& key : ended) {
        base::snd::SoundHandle* found = table->FindEntry(key);
        if (found != table->handles + table->count)
            table->EraseAt(found - table->handles);
    }
}
