// Unit 2626: drops every entry of a keyed sound-handle table whose sound is gone, gathering the
// keys first in a static list. Names and layouts are placeholders.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/UnkTU101.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

inline UnkSound* base::snd::SoundHandle::Get() const {
    if (ref && ref->serial == serial && serial != -1)
        return ref->object;
    return nullptr;
}

// Sound handles kept in one array and their keys in a parallel one.
struct UnkSoundHandleTable_2626 {
    u8 pad_0x0[0x10];
    base::snd::SoundHandle* handles;  // 0x10
    u64* keys;                        // 0x18
    u32 count;                        // 0x20

    // An entry: the table it is in and its handle there.
    struct Iterator {
        UnkSoundHandleTable_2626* table;
        base::snd::SoundHandle* handle;

        bool operator!=(const Iterator& other) const { return table != other.table || handle != other.handle; }
        void operator++() { ++handle; }
        u32 Index() const { return handle - table->handles; }
        const u64& Key() const { return table->keys[Index()]; }
        // The sound the entry's handle names, if it is still the one the handle was made for.
        UnkSound* Sound() const {
            if (!handle->ref)
                return nullptr;
            // Both tests are evaluated.
            const bool valid = (handle->serial != -1) & (handle->ref->serial == handle->serial);
            return valid ? handle->ref->object : nullptr;
        }
    };

    Iterator begin() { return {this, handles}; }
    Iterator end() { return {this, handles + count}; }

    // The entry stored under `key`, or end() on a miss.
    Iterator Find(const u64& key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return {this, &handles[i]};
        return end();
    }

    // Removes an entry by moving the last entry into its place.
    void Erase(base::snd::SoundHandle* it) {
        u32 i = it - handles;
        base::snd::SoundHandle& handle = handles[i];
        if (i != count - 1) {
            handle = handles[count - 1];
            u32 last = count - 1;
            keys[i] = keys[last];
        }
        count = count - 1;
    }
};

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

// The function-local static (the keys to remove, kept between calls) and its guard.
struct UnkEndedStatic_lfcd7f0 {
    u64 guard;
    u8 pad_0x8[0x20];
    base::global::CRntVector<u64> ended;  // 0x28
};
extern UnkEndedStatic_lfcd7f0 g_unk_71729f0550 __attribute__((visibility("hidden")));

void fn_7100fcd7f0(void* self) {
    UnkSoundHandleTable_2626* table = static_cast<UnkSoundHandleTable_2626*>(self);
    UnkEndedStatic_lfcd7f0* state = &g_unk_71729f0550;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&state->guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&state->guard)) {
            new (&state->ended) base::global::CRntVector<u64>(0xf);
            fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_7100fca440), &state->ended, g_unk_7101a19000);
            __cxa_guard_release(&state->guard);
        }
    }
    base::global::CRntVector<u64>& ended = state->ended;

    ended.count = 0;
    for (auto it = table->begin(), end = table->end(); it != end; ++it) {
        if (it.Sound() == g_unk_7108b6c460.Get())
            ended.PushBack(it.Key());
    }

    for (const u64& key : ended) {
        auto found = table->Find(key);
        if (found.handle != &table->handles[table->count])
            table->Erase(found.handle);
    }
}
