// Refreshes the record from the manager: when the record names an entry (a u16 at +0x1ec and a u8 at
// +0x1ee), reports it through fn_71002b3aa0 and takes over the entry's list at +0x1f0 (registered
// through fn_71002b4538). Then looks every 24-byte entry at +0x128 up by its key, keeps a weak
// reference to what it finds in the entry, and sets one of the flags at +0x1e8..+0x1ea from the kind
// of the object's component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "game/CBTObserverComponent.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkEntryInfo.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU372.h"
#include "game_s2/WeakHandle.h"

struct UnkEntry_2b3828 {
    base::global::CStrId key;
    UnkWeakRef target;  // 0x8
    u32 value;          // 0x10
};

struct UnkLinkList;

struct UnkOwner_71002b3828 {
    u8 pad_0x0[0x124];
    base::UnkCountedArray<UnkEntry_2b3828, 8> entries;  // 0x124
    bool field_0x1e8;
    bool field_0x1e9;
    bool field_0x1ea;
    u8 pad_0x1eb[0x1];
    u16 field_0x1ec;
    u8 field_0x1ee;
    u8 pad_0x1ef[0x1];
    UnkLinkList* field_0x1f0;
};

extern char g_unk_71726a4bc0[] __attribute__((visibility("hidden")));

UnkLinkList* fn_7100ca7a64(void* manager, u32 id);
void fn_71009c1130(void* component, u32 value, UnkOwner_71002b3828* owner);
s32 fn_71009c0b8c(void* component);

// The object with this id, through fn_7100debbc8 (which takes the key and the flags by address).
static inline UnkWeakTarget* FindTarget(UnkGameManager* manager, const base::global::CStrId& id, u32 flags_value) {
    u64 key = id.data->Key();
    alignas(8) u32 flags = flags_value;
    return fn_7100debbc8(manager, &key, &flags);
}

// The object's weak handle, made when it has none yet.
static inline WeakHandle* HandleOf(UnkWeakTarget* target) {
    WeakHandle** slot = target->vf_0x28();
    if (!slot)
        return nullptr;
    WeakHandle* handle = *slot;
    if (!handle) {
        handle = static_cast<WeakHandle*>(AllocateObject(0x18, 0x3e));
        handle->ref_count = 0;
        *reinterpret_cast<void***>(handle) = &g_unk_7101a209e0[2];
        handle->target = target;
        AssignRef(slot, handle);
    }
    return handle;
}

void fn_71002b3828(UnkOwner_71002b3828* self) {
    if (self->field_0x1ec) {
        void* entries = g_unk_7101d47310->field_0x1af8;
        if (void* entry = fn_7100ca719c(entries, self->field_0x1ec)) {
            if (UnkEntryInfo* info = fn_7100ca1ea8(entry, self->field_0x1ee)) {
                fn_71002b3aa0(self, info->field_0x38 == 2, g_unk_71726a4bc0);
                UnkLinkList** slot = &self->field_0x1f0;
                UnkLinkList* list = fn_7100ca7a64(entries, self->field_0x1ec);
                if (*slot) {
                    fn_71002b46ec(*slot, slot);
                    *slot = nullptr;
                }
                *slot = list;
                fn_71002b4538(list, slot);
            }
        }
    }
    for (UnkEntry_2b3828& entry : self->entries) {
        UnkWeakTarget* object = FindTarget(g_unk_7101d47310, entry.key, g_unk_71727bebb8);
        if (!object)
            continue;
        WeakHandle* handle = HandleOf(object);
        AssignRef(&entry.target.handle, handle);
        void* component = fn_71002b3b84(object);
        if (!component)
            continue;
        fn_71009c1130(component, entry.value, self);
        if (fn_71009c0b8c(component) == 1)
            self->field_0x1e9 = true;
        else if (fn_71009c0b8c(component) == 2)
            self->field_0x1ea = true;
        else if (fn_71009c0b8c(component) == 0)
            self->field_0x1e8 = true;
    }
}
