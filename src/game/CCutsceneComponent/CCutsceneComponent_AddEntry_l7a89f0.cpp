// CCutsceneComponent's unit: appends a new, empty entry to the list at 0xd0 and returns it. When the
// component has a source (0x200), the entry takes it and gets that many zeroed bytes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/CCutsceneComponent.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::global::CRntVector;

struct UnkCutsceneEntryRef_ovb0077;
using Entry = UnkCutsceneEntryRef_ovb0077;
void fn_71007acd14(base::global::CRntVector<Entry>* self, const Entry* value);

extern char g_unk_7101a700a0[];

struct UnkCutsceneSource_l7a89f0 {
    u8 pad_0x0[0x130];
    u32 size;  // 0x130
};

struct UnkCutsceneCallbacksBase_l7a89f0 {
    void** vtable = g_unk_7101a20998 + 2;
    CRntVector<void*> list{15};  // 0x8
    u32 state = 0;               // 0x30
};

struct UnkCutsceneCallbacks_l7a89f0 : UnkCutsceneCallbacksBase_l7a89f0 {
    void* owner;  // 0x38

    UnkCutsceneCallbacks_l7a89f0() {
        vtable = g_unk_7101a20950 + 2;
        owner = nullptr;
    }
};

// A byte array sized in one step, its new bytes zeroed.
struct UnkCutsceneBytes_l7a89f0 : CRntVector<u8> {
    UnkCutsceneBytes_l7a89f0() : CRntVector<u8>(15) {}

    void ResizeZeroed(u32 n) {
        if (count < n) {
            Reserve(n);
            __builtin_memset(data + count, 0, n - count);
            count = n;
        } else if (count > n) {
            count = n;
        }
    }
};

struct UnkCutsceneEntry_l7a89f0 {
    char* vtable = g_unk_7101a700a0 + 0x10;
    UnkCutsceneBytes_l7a89f0 bytes;               // 0x8
    UnkEmptyStrId name;                           // 0x30
    UnkCutsceneCallbacks_l7a89f0 callbacks;       // 0x38
    UnkCutsceneSource_l7a89f0* source = nullptr;  // 0x78
    bool field_0x80 = false;
    bool field_0x81 = true;
    bool field_0x82 = true;

    ~UnkCutsceneEntry_l7a89f0() { fn_71007a8eec(this); }
};
static_assert(sizeof(UnkCutsceneEntry_l7a89f0) == 0x88, "layout");

static inline void Append(CRntVector<UnkCutsceneEntry_l7a89f0>& v, const UnkCutsceneEntry_l7a89f0& entry) {
    fn_71007acd14(reinterpret_cast<CRntVector<Entry>*>(&v),
                  reinterpret_cast<const Entry*>(&entry));
}

// The entries, the last one within reach.
struct UnkCutsceneEntries_l7a89f0 : CRntVector<UnkCutsceneEntry_l7a89f0> {
    bool IsEmpty() const { return count == 0; }
    // The last entry (the end when there is none).
    UnkCutsceneEntry_l7a89f0& Last() {
        if (IsEmpty())
            return *end();
        return *(end() - 1);
    }
};

struct UnkCutsceneComponent_l7a89f0 {
    u8 pad_0x0[0xd0];
    UnkCutsceneEntries_l7a89f0 entries;  // 0xd0
    u8 pad_0xf8[0x108];
    UnkCutsceneSource_l7a89f0* source;  // 0x200
};
static_assert(__builtin_offsetof(UnkCutsceneComponent_l7a89f0, source) == 0x200, "layout");

UnkCutsceneEntry_l7a89f0* fn_71007a89f0(UnkCutsceneComponent_l7a89f0* self) {
    Append(self->entries, UnkCutsceneEntry_l7a89f0());
    if (self->source) {
        self->entries.Last().source = self->source;
        u32 size = self->source->size;
        self->entries.Last().bytes.ResizeZeroed(size);
        UnkCutsceneEntry_l7a89f0* entry = &self->entries.Last();
        for (u32 i = 0; i < size; ++i)
            entry->bytes.GrowAt(i) = 0;
    }
    return &self->entries.Last();
}
