// CCutsceneComponent's unit: enables the sub-areas the cutscene names (+0x80) in the sub-area manager, then
// collects the manager's entries with those names into the active list (+0xa8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/StrIdInline.h"
#include "game/UnkMask.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::global::CStrId;

struct UnkManager;

void fn_7100eed7b0(void* manager, const base::UnkStrIdMember* name, UnkMask mask, bool enable, bool a,
                   bool b);

// A sub-area as the sub-area manager lists them (0x188 bytes, its name first).
struct UnkSubareaEntry_l7a6e18 {
    CStrId name;
    u8 pad_0x8[0x180];
};
static_assert(sizeof(UnkSubareaEntry_l7a6e18) == 0x188, "layout");

struct UnkSubareaManager_l7a6e18 {
    u8 pad_0x0[0x860];
    base::global::CRntVector<UnkSubareaEntry_l7a6e18> entries;  // 0x860
};

static inline void* SubareaManager() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return manager;
}

struct UnkCutsceneComponent_l7a6e18 {
    u8 pad_0x0[0x80];
    base::global::CRntVector<base::UnkStrIdMember> subareas;                 // 0x80
    base::global::CRntVector<UnkSubareaEntry_l7a6e18*> active_subareas;      // 0xa8
};
static_assert(__builtin_offsetof(UnkCutsceneComponent_l7a6e18, active_subareas) == 0xa8, "layout");

void fn_71007a6e18(UnkCutsceneComponent_l7a6e18* self) {
    void* manager = SubareaManager();
    for (u32 i = 0; i < self->subareas.count; ++i)
        fn_7100eed7b0(manager, fn_71000ce740(&self->subareas, i), UnkMask(0x1fd), true, true, true);
    if (self->subareas.count && !self->active_subareas.count) {
        UnkSubareaManager_l7a6e18* sub = static_cast<UnkSubareaManager_l7a6e18*>(SubareaManager());
        // An empty id the original builds and drops around the search without reading it.
        CStrId none(base::global::StrIdInline(), nullptr, false);
        for (UnkSubareaEntry_l7a6e18& entry : sub->entries) {
            for (base::UnkStrIdMember* name = self->subareas.begin(); name != self->subareas.end(); ++name) {
                if (entry.name.data == name->data) {
                    self->active_subareas.PushBack(&entry);
                    break;
                }
            }
        }
    }
}
