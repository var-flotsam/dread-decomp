// CFXComponent's unit (tools/tu_map.py): sets a named effect's fade. A value of (about) zero drops the
// effect at once (fn_7101153c6c); any other value queues the name and the value on the list at +0x180.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CFXComponent.h"
#include "types.h"

using base::global::CStrId;

struct UnkFXComponent_ovb51;

struct UnkFadeEntry_l15399c {
    void* effect;
    u8 pad_0x8[0x18];
};

struct UnkFadeNode_l15399c {
    CStrId id;
    f32 value;  // 0x8
    UnkFadeNode_l15399c* next;  // 0x10
};

struct UnkFadeComponent_l15399c {
    u8 pad_0x0[0x50];
    UnkFadeEntry_l15399c* values;  // 0x50
    CStrId* names;  // 0x58
    u32 count;  // 0x60
    u8 pad_0x64[0x11c];
    base::UnkLinkedList<UnkFadeNode_l15399c> fades;  // 0x180

    UnkFadeEntry_l15399c* End() { return &values[count]; }
    UnkFadeEntry_l15399c* Find(u64 key) {
        for (u64 i = 0; i < count; ++i)
            if (names[i].data->Key() == key)
                return &values[i];
        return End();
    }
    UnkFadeEntry_l15399c* Get(u64 key) {
        UnkFadeEntry_l15399c* p = Find(key);
        return p == End() ? nullptr : p;
    }
};
static_assert(__builtin_offsetof(UnkFadeComponent_l15399c, fades) == 0x180, "UnkFadeComponent_l15399c layout");

inline void AddFade(base::UnkLinkedList<UnkFadeNode_l15399c>& list, CStrId id, f32 value) {
    CStrId tmp(id);
    void* mem = list.allocator->Allocate(sizeof(UnkFadeNode_l15399c), 8, list.flags);
    if (mem) {
        UnkFadeNode_l15399c* node = static_cast<UnkFadeNode_l15399c*>(mem);
        node->id.data = tmp.data;
        tmp.data = &g_string_pool->empty;
        node->value = value;
        node->next = nullptr;
        list.PushBack(node);
    }
}

void fn_710115399c(UnkFXComponent_ovb51* component, void* item, f32 value) {
    UnkFadeComponent_l15399c* self = reinterpret_cast<UnkFadeComponent_l15399c*>(component);
    CStrId& name = *static_cast<CStrId*>(item);
    UnkFadeEntry_l15399c* entry = self->Get(name.data->Key());
    if (!entry || !entry->effect)
        return;
    if (value + 0.001f >= 0.0f && value - 0.001f <= 0.0f) {
        fn_7101153c6c(self, entry->effect);
        return;
    }
    AddFade(self->fades, name, value);
}
