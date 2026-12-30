// Unit 39 of tools/tu_map.py (no reliable name): the keyed list the GUI root keeps at +0xca8 (game/UnkGuiRoot.h's
// UnkGuiKeyList; nodes of {string id, float, next}). fn_710002fd10 adds a key, or sets the float of the node it
// has to -1.0f; fn_710002fe64 sets the float of a key's node (adding the node when it is missing). Both tell the
// callback set at +0x30 (with true) when the list was empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/NamedHolds.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU39.h"

using base::global::CStrId;

void fn_710002fd10(UnkGuiKeyList* list, CStrId* key) {
    base::NamedHolds* self = reinterpret_cast<base::NamedHolds*>(list);
    u32 old_count = self->count;
    base::NamedHolds::Hold* found = self->first;
    for (; found; found = found->next) {
        if (found->name.data == key->data)
            break;
    }
    if (found) {
        found->time = -1.0f;
    } else {
        CStrId tmp(*key);
        void* mem = self->allocator->Allocate(sizeof(base::NamedHolds::Hold), 8, self->flags);
        if (mem) {
            base::NamedHolds::Hold* node = static_cast<base::NamedHolds::Hold*>(mem);
            node->name.data = tmp.data;
            tmp.data = &g_string_pool->empty;
            node->time = -1.0f;
            node->next = nullptr;
            if (self->count == 0) {
                self->first = node;
                self->last = node;
                self->count = 1;
            } else {
                base::NamedHolds::Hold* last = self->last;
                last->next = node;
                node->next = nullptr;
                self->last = node;
                self->count = self->count + 1;
            }
        }
    }
    if (old_count == 0) {
        bool arg = true;
        fn_71000303c0(&self->callbacks, &arg);
    }
}

void fn_710002fe64(UnkGuiKeyList* list, CStrId* key, f32 value) {
    base::NamedHolds* self = reinterpret_cast<base::NamedHolds*>(list);
    u32 old_count = self->count;
    base::NamedHolds::Hold* found = self->first;
    for (; found; found = found->next) {
        if (found->name.data == key->data)
            break;
    }
    if (found) {
        found->time = value;
    } else {
        CStrId tmp(*key);
        void* mem = self->allocator->Allocate(sizeof(base::NamedHolds::Hold), 8, self->flags);
        if (mem) {
            base::NamedHolds::Hold* node = static_cast<base::NamedHolds::Hold*>(mem);
            node->name.data = tmp.data;
            tmp.data = &g_string_pool->empty;
            node->time = value;
            node->next = nullptr;
            if (self->count == 0) {
                self->first = node;
                self->last = node;
                self->count = 1;
            } else {
                base::NamedHolds::Hold* last = self->last;
                last->next = node;
                node->next = nullptr;
                self->last = node;
                self->count = self->count + 1;
            }
        }
    }
    if (old_count == 0) {
        bool arg = true;
        fn_71000303c0(&self->callbacks, &arg);
    }
}
