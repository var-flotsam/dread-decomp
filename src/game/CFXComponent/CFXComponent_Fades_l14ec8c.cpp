// CFXComponent's unit (tools/tu_map.py): counts down the queued fades on the list at +0x180 and, for each
// one that ran out or whose effect is gone, drops the effect (fn_7101153c6c) and frees the node.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CFXComponent.h"
#include "types.h"

using base::global::CStrId;

struct UnkFadeEntry_l14ec8c {
    void* effect;
    u8 pad_0x8[0x18];
};

struct UnkFadeNode_l14ec8c {
    CStrId id;
    f32 value;  // 0x8
    UnkFadeNode_l14ec8c* next;  // 0x10
};

struct UnkFadeComponent_l14ec8c {
    u8 pad_0x0[0x50];
    UnkFadeEntry_l14ec8c* values;  // 0x50
    CStrId* names;  // 0x58
    u32 count;  // 0x60
    u8 pad_0x64[0x11c];
    base::UnkLinkedList<UnkFadeNode_l14ec8c> fades;  // 0x180

    UnkFadeEntry_l14ec8c* End() { return &values[count]; }
    // The entry under `key`, or End(); `size` gets the number of entries.
    UnkFadeEntry_l14ec8c* Find(u64 key, u64& size) {
        for (u64 i = 0; i < count; ++i)
            if (names[i].data->Key() == key) {
                size = count;
                return &values[i];
            }
        size = count;
        return End();
    }
    UnkFadeEntry_l14ec8c* Get(u64 key) {
        u64 size;
        UnkFadeEntry_l14ec8c* p = Find(key, size);
        return p == &values[size] ? nullptr : p;
    }
    void* EffectNamed(u64 key) {
        UnkFadeEntry_l14ec8c* p = Get(key);
        return p ? p->effect : nullptr;
    }
};
static_assert(__builtin_offsetof(UnkFadeComponent_l14ec8c, fades) == 0x180, "UnkFadeComponent_l14ec8c layout");

void fn_710114ec8c(UnkFXComponent_b0052* component, f32 dt) {
    UnkFadeComponent_l14ec8c* self = reinterpret_cast<UnkFadeComponent_l14ec8c*>(component);
    base::UnkLinkedList<UnkFadeNode_l14ec8c>& list = self->fades;
    UnkFadeNode_l14ec8c* node = list.head;
    while (node) {
        node->value -= dt;
        u64 key = node->id.data->Key();
        u64 size;
        UnkFadeEntry_l14ec8c* entry = self->Find(key, size);
        const bool expired = node->value <= 0.0f;
        const UnkFadeEntry_l14ec8c* end = &self->values[size];
        const bool has = entry != end && entry;
        if (!expired && has) {
            node = node->next;
            continue;
        }
        if (has)
            fn_7101153c6c(self, self->EffectNamed(key));

        UnkFadeNode_l14ec8c* prev = nullptr;
        UnkFadeNode_l14ec8c* cur = list.head;
        UnkFadeNode_l14ec8c* next;
        UnkFadeNode_l14ec8c* last = nullptr;
        for (;;) {
            if (!cur)
                return;
            prev = last;
            next = cur->next;
            if (cur == node)
                break;
            last = cur;
            cur = next;
        }
        if (prev) {
            prev->next = next;
            if (list.tail == node)
                list.tail = prev;
        } else {
            list.head = next;
        }
        if (--list.count == 0) {
            list.head = nullptr;
            list.tail = nullptr;
        }
        node->id.~CStrId();
        list.allocator->Free(node);
        node = next;
    }
}
