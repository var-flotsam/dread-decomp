// CTunableAIManager unit: switches the autofocus aim mode on or off while the owner is alive: the player's
// input flags, and the camera kept by weak handle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAutofocusAimCameraCtrl.h"
#include "game/CCameraComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkFlagListS7.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using unk_flag_list::UnkFlagList;
using unk_flag_list::UnkFlagListKey;

struct UnkAutofocusCtrl_b54;
void fn_7100723408(UnkAutofocusCtrl_b54* self);
char* fn_7100723464(char* p0);

extern UnkFlagListKey g_unk_71727bc7d0 __attribute__((visibility("hidden")));

struct UnkAimPlayer_ldae000 {
    u8 pad_0x0[0x1d8];
    void* input;  // 0x1d8
};

struct UnkAimMode_ldae000 {
    u8 pad_0x0[0x47];
    bool enabled;       // 0x47
    WeakHandle* owner;  // 0x48
    u8 pad_0x50[0x8];
    WeakHandle* camera;  // 0x58
};

static inline bool SameId(const base::global::CStrId& a, const base::global::CStrId& b) { return a.data == b.data; }

static inline UnkCameraCtrl* TargetOf(WeakHandle* handle) {
    return handle ? reinterpret_cast<UnkCameraCtrl*>(handle->target) : nullptr;
}

static inline UnkCameraCtrl* CurrentCamera(CCameraComponent* holder) {
    return holder ? fn_71010e2080(holder) : nullptr;
}

static inline bool IsAutofocus(UnkCameraCtrl* ctrl) {
    if (!ctrl)
        return false;
    const base::reflection::CClass* cls = ctrl->vf_0x0();
    return fn_710009d50c(cls, fn_7100720464());
}

static inline UnkCameraCtrl* AsAutofocus(UnkCameraCtrl* ctrl) {
    if (!ctrl)
        return nullptr;
    const base::reflection::CClass* cls = ctrl->vf_0x0();
    return fn_710009d50c(cls, fn_7100720464()) ? ctrl : nullptr;
}

// The caller (fn_7100dad7d4) knows the object by its own partial layout.
struct UnkAimFocus_ldad7d4;

void fn_7100dae000(UnkAimFocus_ldad7d4* focus, bool enable) {
    UnkAimMode_ldae000* self = reinterpret_cast<UnkAimMode_ldae000*>(focus);
    if (!self->owner || !self->owner->target)
        return;
    if (enable == self->enabled)
        return;
    self->enabled = enable;
    UnkAimPlayer_ldae000* player = reinterpret_cast<UnkAimPlayer_ldae000*>(fn_7100dec788(g_unk_7101d47310));
    void* input = player ? player->input : nullptr;
    CCameraComponent* holder = fn_7100defcec(g_unk_7101d47310);
    if (self->enabled) {
        if (input) {
            UnkFlagList flags;
            flags.PushBack(0x100);
            flags.PushBack(0x8000);
            flags.PushBack(0x20);
            flags.PushBack(0x80);
            flags.PushBack(0x100000);
            flags.PushBack(0x800);
            flags.PushBack(0x40000);
            flags.PushBack(0x80000);
            fn_71008724f8(input, &g_unk_71727bc7d0, &flags, false, false, false, true);
        }
        UnkCameraCtrl* ctrl = fn_71010e2080(holder);
        WeakHandle* handle = GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(ctrl));
        AssignRef(&self->camera, handle);
        if (SameId(TargetOf(handle)->field_0x20, GameManagerIdTable().field_0x868))
            fn_7100723408(reinterpret_cast<UnkAutofocusCtrl_b54*>(AsAutofocus(fn_71010e2080(holder))));
        else
            fn_71010e4168(holder, &GameManagerIdTable().field_0x868, false);
    } else {
        if (holder) {
            if (IsAutofocus(CurrentCamera(holder)))
                fn_7100723464(reinterpret_cast<char*>(AsAutofocus(CurrentCamera(holder))));
            else
                fn_7100723120(holder);
        } else {
            fn_7100723120(nullptr);
        }
        if (input)
            fn_7100872858(input, &g_unk_71727bc7d0);
    }
}
