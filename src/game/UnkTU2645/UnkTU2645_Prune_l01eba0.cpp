// Unit 2645: with `all`, stops every live sound of a keyed sound-handle table and empties it;
// otherwise drops the entries whose sound is gone or finished.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU101.h"
#include "game/UnkTU83.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

// The sound a handle names, as far as this unit reads it.
struct UnkSoundView_2645 {
    u8 pad_0x0[0x119];
    bool finished;  // 0x119
};

struct UnkSoundRef_2645 {
    UnkSoundView_2645* object;
    s64 serial;
};

struct UnkSoundHandle_2645 {
    UnkSoundRef_2645* ref;
    s64 serial;

    // The sound while it is still the one the handle was made for.
    UnkSoundView_2645* Get() const {
        if (ref && serial != -1 && ref->serial == serial)
            return ref->object;
        return nullptr;
    }
};

// A walk over the handles that refer to anything, skipping the empty ones.
struct UnkUsedHandles_2645 {
    UnkSoundHandle_2645* it;
    UnkSoundHandle_2645* end;

    bool FindUsed() {
        while (it != end) {
            if (it->ref)
                return true;
            ++it;
        }
        return false;
    }
};

// Sound handles kept in one array and their keys in a parallel one.
struct UnkSoundHandleTable_2645b {
    u8 pad_0x0[0x10];
    UnkSoundHandle_2645* handles;  // 0x10
    u64* keys;                     // 0x18
    u32 count;                     // 0x20

    // An entry: the table it is in and its handle there.
    struct Iterator {
        UnkSoundHandleTable_2645b* table;
        UnkSoundHandle_2645* handle;

        bool operator!=(const Iterator& other) const { return table != other.table || handle != other.handle; }
        void operator++() { ++handle; }
        UnkSoundHandle_2645& operator*() const { return *handle; }
        u32 Index() const { return handle - table->handles; }
        const u64& Key() const { return table->keys[Index()]; }
    };

    Iterator begin() { return {this, handles}; }
    Iterator end() { return {this, handles + count}; }
    UnkUsedHandles_2645 Used() { return {handles, handles + count}; }

    // The entry stored under `key`, or end() on a miss.
    Iterator Find(const u64& key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return {this, &handles[i]};
        return end();
    }

    // Removes an entry by moving the last entry into its place.
    void Erase(const Iterator& it) {
        u32 i = it.Index();
        UnkSoundHandle_2645& handle = handles[i];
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
struct UnkFinishedStatic_l01eba0 {
    u64 guard;
    u8 pad_0x8[0x48];
    base::global::CRntVector<u64> finished;  // 0x50
};
extern UnkFinishedStatic_l01eba0 g_unk_71729f8418 __attribute__((visibility("hidden")));

void fn_710101eba0(void* self, bool all) {
    UnkSoundHandleTable_2645b* table = static_cast<UnkSoundHandleTable_2645b*>(self);
    if (all) {
        for (UnkUsedHandles_2645 used = table->Used(); used.FindUsed(); ++used.it) {
            if (UnkSoundView_2645* sound = used.it->Get())
                fn_7100105034(sound);
        }
        table->count = 0;
        return;
    }

    UnkFinishedStatic_l01eba0* state = &g_unk_71729f8418;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&state->guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&state->guard)) {
            new (&state->finished) base::global::CRntVector<u64>(0xf);
            fn_7100000250(reinterpret_cast<void (*)(void*)>(fn_7100fca440), &state->finished, g_unk_7101a19000);
            __cxa_guard_release(&state->guard);
        }
    }
    base::global::CRntVector<u64>& finished = state->finished;

    finished.count = 0;
    for (auto it = table->begin(), end = table->end(); it != end; ++it) {
        UnkSoundView_2645* sound = (*it).Get();
        if (!sound || sound->finished)
            finished.PushBack(it.Key());
    }

    for (u32 i = 0; i < finished.count; ++i) {
        auto found = table->Find(*fn_71000d3b38(&finished, i));
        if (found != table->end())
            table->Erase(found);
    }
}
