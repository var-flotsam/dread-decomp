// CCentralUnitAIComponent's unit: resolves the handle at +0x14788 on first use; when its object has the component
// fn_71004067a4 looks for, offers an id to the component's entries and hooks fn_710040782c up.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/global/CStrId.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkCallback_kr.h"
#include "game/UnkCountedA5_b76.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU437.h"
#include "base/UnkDestructors.h"
#include "types.h"

using base::global::CStrId;

char* fn_71007aa7c4(char* p0);
char* fn_710040782c(char* p0, char* p1, char* p2);
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726c40f0;

struct UnkEntry_l4065f4 {
    u8 pad_0x0[0x30];
};

struct UnkNamedHolder_l0662f0;
struct UnkNameSource_l0662f0;
bool fn_71010662f0(UnkNamedHolder_l0662f0*, UnkNameSource_l0662f0*, const CStrId&);

// Takes the id by value: each offer gets its own copy.
static inline bool Offer(UnkEntry_l4065f4* entry, void* owner, CStrId id) {
    return fn_71010662f0(reinterpret_cast<UnkNamedHolder_l0662f0*>(entry), static_cast<UnkNameSource_l0662f0*>(owner), id);
}

struct UnkEntryList_l4065f4 {
    u8 pad_0x0[0x150];
    UnkEntry_l4065f4* entries;  // 0x150
    u32 count;                  // 0x158
};

struct UnkComponent_l4065f4 {
    u8 pad_0x0[0x200];
    UnkEntryList_l4065f4* list;  // 0x200
};

struct UnkCentralUnit_l4065f4 {
    u8 pad_0x0[0x30];
    void* field_0x30;
    u8 pad_0x38[0x14720];
    u8 items[0x28];  // 0x14758
    u32 state;       // 0x14780
    u32 pad_0x14784;
    base::CountedRef handle;  // 0x14788
};
static_assert(__builtin_offsetof(UnkCentralUnit_l4065f4, handle) == 0x14788, "layout");

// The handle, resolved on first use (state 1 becomes 2).
static inline UnkCountedA5_b76* ResolvedHandle(UnkCentralUnit_l4065f4* self) {
    if (self->state == 1) {
        {
            base::UnkRefPtrMember fresh = fn_7100353be8(self->items);
            fn_710031d208(&self->handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        self->state = 2;
    }
    return static_cast<UnkCountedA5_b76*>(self->handle.ptr);
}

void fn_71004065f4(UnkCentralUnit_l4065f4* self) {
    UnkCountedA5_b76* c = ResolvedHandle(self);
    if (c && c->raw_0x10) {
        if (auto* component = static_cast<UnkComponent_l4065f4*>(fn_71004067a4(ResolvedHandle(self)->field_0x10))) {
            UnkEntryList_l4065f4* list = component->list;
            for (UnkEntry_l4065f4 *it = list->entries, *end = it + list->count; it != end; ++it) {
                if (Offer(it, self->field_0x30, g_unk_71726c40f0))
                    break;
            }
            if (reinterpret_cast<u64>(fn_71007aa7c4(reinterpret_cast<char*>(component))) & 1) {
                fn_71011995c0(g_unk_7101d47330,
                              UnkCallback_kr{self, reinterpret_cast<void (*)()>(fn_710040782c)});
            }
        }
    }
}
