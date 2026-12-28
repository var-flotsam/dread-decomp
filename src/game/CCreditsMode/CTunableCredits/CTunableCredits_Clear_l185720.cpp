// CCreditsMode::CTunableCredits unit (tools/tu_map.py): clears the credits screen. Drops every entry of
// the list at +0x98 (its GUI object and its text), removes the four GUI objects at +0x60 and hides and
// releases the two counted holders at +0xa70 and +0xa78.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/global/CRntVector.h"
#include "base/global/timeline/CEvent.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU315.h"
#include "types.h"

struct UnkCreditsEntry_l185720 {
    void* object;
    u8 pad_0x8[0x20];
    u8 text[0x20];  // 0x28

    ~UnkCreditsEntry_l185720() {
        if (object) {
            fn_71011b57c4(g_unk_717271e8f8, object);
            object = nullptr;
        }
        fn_7100066e44(text);
    }
};

struct UnkCreditsNode_l185720 {
    UnkCreditsEntry_l185720* data;
    UnkCreditsNode_l185720* next;
};

// A counted holder of a display object.
struct UnkCreditsHolder_l185720 : base::RefCounted {
    UnkGuiDisplayObject* display;  // 0x10
};

// A counted list of owned entries in nodes from an allocator.
struct UnkCreditsList_l185720 {
    u32 count;
    UnkCreditsNode_l185720* head;
    UnkCreditsNode_l185720* tail;
    base::IAllocator* allocator;

    void Clear() {
        if (UnkCreditsNode_l185720* n = head) {
            do {
                if (UnkCreditsEntry_l185720* entry = n->data) {
                    entry->~UnkCreditsEntry_l185720();
                    fn_7100083c00(entry);
                    n->data = nullptr;
                }
                n = n->next;
            } while (n);
            for (n = head; n;) {
                UnkCreditsNode_l185720* next = n->next;
                allocator->Free(n);
                n = next;
            }
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

struct UnkCredits_l185720 {
    u8 pad_0x0[0x60];
    void* objects[4];  // 0x60
    u8 pad_0x80[0x18];
    UnkCreditsList_l185720 entries;  // 0x98
    u8 pad_0xb8[0xa70 - 0xb8];
    UnkCreditsHolder_l185720* holders[2];  // 0xa70
};
static_assert(__builtin_offsetof(UnkCredits_l185720, holders) == 0xa70, "placeholder layout");

static inline void RemoveObject(void*& object) {
    fn_71011b57c4(g_unk_717271e8f8, object);
    object = nullptr;
}

static inline void HideAndRelease(UnkCreditsHolder_l185720*& holder) {
    if (holder && holder->display) {
        fn_71011cdce8(holder->display, false);
        if (UnkCreditsHolder_l185720* old = holder) {
            if (--old->ref_count == 0)
                old->Delete();
            holder = nullptr;
        }
    }
}

void fn_7101185720(UnkCredits_l185720* self) {
    fn_7100219da4(g_unk_7101d47300, false, true, 2);
    self->entries.Clear();
    RemoveObject(self->objects[0]);
    RemoveObject(self->objects[1]);
    RemoveObject(self->objects[2]);
    RemoveObject(self->objects[3]);
    HideAndRelease(self->holders[0]);
    HideAndRelease(self->holders[1]);
}
