// Unit 39 of tools/tu_map.py (no reliable name): a keyed list of (string id, float, float) nodes (vtable, count,
// head, tail, allocator and tag, then a deferred callback set at +0x30 told when the list's value changes: the
// value of the last node, 0 when empty). fn_7100030ce0 clears it; fn_7100030fc0 and fn_7100031140 set the
// values of a key's node (adding it with -1.0f as the second float when it is not there); fn_71000312c4 removes
// a key's node.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/NamedValues.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU39.h"

using base::global::CStrId;

void fn_7100030ce0(void* list) {
    base::NamedValues* self = static_cast<base::NamedValues*>(list);
    f32 old = self->count ? self->last->value : 0.0f;
    base::NamedValues::Entry* node = self->first;
    if (node) {
        base::NamedValues::Entry* next = node->next;
        for (;;) {
            node->name.Reset();
            self->allocator->Free(node);
            if (!next)
                break;
            node = next;
            next = next->next;
        }
    }
    self->count = 0;
    self->first = nullptr;
    self->last = nullptr;
    f32 zero = 0.0f;
    if (old != 0.0f)
        fn_710003152c(&self->callbacks, &zero);
}

void fn_7100030fc0(void* list, const void* key_ptr, f32 value) {
    base::NamedValues* self = static_cast<base::NamedValues*>(list);
    const CStrId* key = static_cast<const CStrId*>(key_ptr);
    f32 old = self->count ? self->last->value : 0.0f;
    base::NamedValues::Entry* found = self->first;
    for (; found; found = found->next) {
        if (found->name.data == key->data)
            break;
    }
    if (found) {
        found->value = value;
        found->time = -1.0f;
    } else {
        CStrId tmp(*key);
        void* mem = self->allocator->Allocate(sizeof(base::NamedValues::Entry), 8, self->flags);
        if (mem) {
            base::NamedValues::Entry* node = static_cast<base::NamedValues::Entry*>(mem);
            node->name.data = tmp.data;
            tmp.data = &g_string_pool->empty;
            node->value = value;
            node->time = -1.0f;
            node->next = nullptr;
            if (self->count == 0) {
                self->first = node;
                self->last = node;
                self->count = 1;
            } else {
                base::NamedValues::Entry* last = self->last;
                last->next = node;
                node->next = nullptr;
                self->last = node;
                self->count = self->count + 1;
            }
        }
    }
    if (old != value)
        fn_710003152c(&self->callbacks, &value);
}

void fn_7100031140(void* list, const void* key_ptr, f32 value2, f32 value) {
    base::NamedValues* self = static_cast<base::NamedValues*>(list);
    const CStrId* key = static_cast<const CStrId*>(key_ptr);
    f32 old = self->count ? self->last->value : 0.0f;
    base::NamedValues::Entry* found = self->first;
    for (; found; found = found->next) {
        if (found->name.data == key->data)
            break;
    }
    if (found) {
        found->value = value;
        found->time = value2;
    } else {
        CStrId tmp(*key);
        void* mem = self->allocator->Allocate(sizeof(base::NamedValues::Entry), 8, self->flags);
        if (mem) {
            base::NamedValues::Entry* node = static_cast<base::NamedValues::Entry*>(mem);
            node->name.data = tmp.data;
            tmp.data = &g_string_pool->empty;
            node->value = value;
            node->time = value2;
            node->next = nullptr;
            if (self->count == 0) {
                self->first = node;
                self->last = node;
                self->count = 1;
            } else {
                base::NamedValues::Entry* last = self->last;
                last->next = node;
                node->next = nullptr;
                self->last = node;
                self->count = self->count + 1;
            }
        }
    }
    if (old != value)
        fn_710003152c(&self->callbacks, &value);
}

void fn_71000312c4(void* list, const void* key_ptr) {
    base::NamedValues* self = static_cast<base::NamedValues*>(list);
    const CStrId* key = static_cast<const CStrId*>(key_ptr);
    f32 old = self->count ? self->last->value : 0.0f;
    base::NamedValues::Entry** head_slot = &self->first;
    base::NamedValues::Entry* first = *head_slot;
    base::NamedValues::Entry* node = first;
    for (; node; node = node->next) {
        if (node->name.data == key->data)
            break;
    }
    if (node) {
        base::NamedValues::Entry* prev = nullptr;
        base::NamedValues::Entry* last = nullptr;
        base::NamedValues::Entry* walk = first;
        bool removed = false;
        while (walk) {
            prev = last;
            last = walk;
            // Keeps the visited node in its own register, apart from the walking pointer.
            asm("" : "+r"(last));
            walk = walk->next;
            if (last == node) {
                removed = true;
                break;
            }
        }
        if (removed) {
            if (prev) {
                prev->next = walk;
                if (self->last == node)
                    self->last = prev;
            } else {
                *head_slot = walk;
            }
            if (--self->count == 0) {
                head_slot[0] = nullptr;
                head_slot[1] = nullptr;
            }
            node->name.Reset();
            self->allocator->Free(node);
        }
    }
    f32 now = self->count ? self->last->value : 0.0f;
    if (old != now)
        fn_710003152c(&self->callbacks, &now);
}
