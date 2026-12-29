// CCharClassSteamJetComponent's unit (tools/tu_map.py): the destructor (constructor fn_7100898fbc): the
// string-id list, the two listeners, the two callback lists and the four arrays, last first, then the
// base destructor (fn_7100877990).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkDestructors.h"
#include "base/UnkStrIdTable.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CCharClassSteamJetComponent.h"
#include "game/UnkBlackboardIdList.h"
#include "game/UnkTU341.h"
#include "game/UnkTimelineListener.h"
#include "game/UnkWeakListener.h"
#include "types.h"

void fn_7100877990(char*);

struct UnkSteamJetCallbacks_l899154;
template <>
struct base::UnkCallbackTraits<UnkSteamJetCallbacks_l899154> {
    static char* vtable() { return reinterpret_cast<char*>(g_unk_7101a33fa0); }
    static char* base_vtable() { return reinterpret_cast<char*>(g_unk_7101a20998); }
};
using UnkSteamJetCallbackList_l899154 = base::UnkCallbackListShort<UnkSteamJetCallbacks_l899154>;

// An element of the arrays at +0x40 and +0x68.
struct UnkSteamJetEntry_l899154 {
    virtual ~UnkSteamJetEntry_l899154();
    u8 pad_0x8[0x38];
};

struct UnkSteamJetComponentD_l899154 {
    void** vtable;
    u8 pad_0x8[0x38];
    base::global::CRntVector<UnkSteamJetEntry_l899154> entries_a;  // 0x40
    base::global::CRntVector<UnkSteamJetEntry_l899154> entries_b;  // 0x68
    base::global::CRntVector<void*> list_a;                        // 0x90
    base::global::CRntVector<void*> list_b;                        // 0xb8
    u8 pad_0xe0[0x18];
    UnkSteamJetCallbackList_l899154 callbacks_a;  // 0xf8
    UnkSteamJetCallbackList_l899154 callbacks_b;  // 0x138
    UnkWeakListener listener_a;                   // 0x178
    UnkTimelineListener listener_b;               // 0x198
    UnkBlackboardIdList ids;                      // 0x1b8 (fn_7100893a1c builds it)
};
static_assert(__builtin_offsetof(UnkSteamJetComponentD_l899154, callbacks_a) == 0xf8, "layout");
static_assert(__builtin_offsetof(UnkSteamJetComponentD_l899154, ids) == 0x1b8, "layout");

void fn_7100899154(UnkSteamJetComponentD_l899154* self) {
    self->vtable = g_unk_7101a7cad8 + 2;
    self->ids.~UnkBlackboardIdList();
    self->listener_b.~UnkTimelineListener();
    self->listener_a.~UnkWeakListener();
    self->callbacks_b.~UnkSteamJetCallbackList_l899154();
    self->callbacks_a.~UnkSteamJetCallbackList_l899154();
    self->list_b.Free();
    self->list_a.Free();
    self->entries_b.Free();
    self->entries_a.Free();
    fn_7100877990(reinterpret_cast<char*>(self));
}
