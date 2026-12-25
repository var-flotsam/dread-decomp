// Unit 2626: with `all`, stops every live sound of a keyed sound-handle table and empties it;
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
struct UnkSoundView_2626 {
    u8 pad_0x0[0x119];
    bool finished;  // 0x119
};

struct UnkSoundRef_2626 {
    UnkSoundView_2626* object;
    s64 serial;
};

struct UnkSoundHandle_2626 {
    UnkSoundRef_2626* ref;
    s64 serial;

    // The sound while it is still the one the handle was made for.
    UnkSoundView_2626* Get() const {
        if (ref && serial != -1 && ref->serial == serial)
            return ref->object;
        return nullptr;
    }
};

// Walks the handles whose sound is still alive.
struct UnkLiveSounds_2626 {
    UnkSoundHandle_2626* current;
    UnkSoundHandle_2626* end;

    // Moves on to the next live handle, the current one included; false when there is none.
    bool FindLive() {
        for (; current != end; ++current) {
            if (current->Get())
                return true;
        }
        return false;
    }
    UnkSoundView_2626* operator*() const { return current->Get(); }
    void operator++() { ++current; }
};

// Sound handles kept in one array and their keys in a parallel one.
struct UnkSoundHandleTable_2626b {
    u8 pad_0x0[0x10];
    UnkSoundHandle_2626* handles;  // 0x10
    u64* keys;                     // 0x18
    u32 count;                     // 0x20

    // An entry: the table it is in and its handle there.
    struct Iterator {
        UnkSoundHandleTable_2626b* table;
        UnkSoundHandle_2626* handle;

        bool operator!=(const Iterator& other) const { return table != other.table || handle != other.handle; }
        void operator++() { ++handle; }
        UnkSoundHandle_2626& operator*() const { return *handle; }
        u32 Index() const { return handle - table->handles; }
        const u64& Key() const { return table->keys[Index()]; }
    };

    Iterator begin() { return {this, handles}; }
    Iterator end() { return {this, handles + count}; }
    UnkLiveSounds_2626 Live() { return {handles, handles + count}; }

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
        UnkSoundHandle_2626& handle = handles[i];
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
struct UnkFinishedStatic_lfcdbb8 {
    u64 guard;
    u8 pad_0x8[0x40];
    base::global::CRntVector<u64> finished;  // 0x48
};
extern UnkFinishedStatic_lfcdbb8 g_unk_71729f0558 __attribute__((visibility("hidden")));

void fn_7100fcdbb8(void* self, bool all) {
    UnkSoundHandleTable_2626b* table = static_cast<UnkSoundHandleTable_2626b*>(self);
    if (all) {
        for (UnkLiveSounds_2626 it = table->Live(); it.FindLive(); ++it)
            fn_7100105034(*it);
        table->count = 0;
        return;
    }

    UnkFinishedStatic_lfcdbb8* state = &g_unk_71729f0558;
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
        UnkSoundView_2626* sound = (*it).Get();
        if (!sound || sound->finished)
            finished.PushBack(it.Key());
    }

    for (u32 i = 0; i < finished.count; ++i) {
        auto found = table->Find(*fn_71000d3b38(&finished, i));
        if (found != table->end())
            table->Erase(found);
    }
}
