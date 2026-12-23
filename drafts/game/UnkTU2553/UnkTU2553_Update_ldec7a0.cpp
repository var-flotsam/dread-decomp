// CGameManager::CTunableGameManager's unit (tools/tu_map.py unit 2553): carries out the player change asked for
// (1: swap where the other actor fits, 2: put it back), unless the sub-area manager is loading, and gives the
// player in use. Names and layouts are placeholders.
//
// DRAFT: the text is right, but it needs fn_7100df3984 (not yet written) defined in this same file: the compiler
// then knows that the callee leaves the id alone and keeps it in a register. With a stand-in body for that callee
// it graded 0 differing instructions; with the callee only declared it does not match.
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::global::CStrId;

void fn_7100df3984(UnkGameManager* self, void* position, bool* on_ground, bool* snapped, bool raised, u32 kind, CStrId id);
void fn_7100df4610(UnkGameManager* manager);

struct UnkSubAreaState_ldec7a0 {
    u8 pad_0x0[0x110];
    s32 state;
};

struct UnkPosition_ldec7a0 {
    f32 x, y, z;
    UnkPosition_ldec7a0() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct UnkSwapMovement_ldec7a0 {
    u8 pad_0x0[0x3a8];
    bool on_ground;
};

struct UnkSwapListener_ldec7a0;
struct UnkSwapListenerVtbl_ldec7a0 {
    void* pad_0x0[0x36];
    void (*vf_0x1b0)(UnkSwapListener_ldec7a0* self, const void* arg);
};
struct UnkSwapListener_ldec7a0 {
    const UnkSwapListenerVtbl_ldec7a0* vtbl;

    void Notify(const void* arg) { vtbl->vf_0x1b0(this, arg); }
};

struct UnkSwapPlayer_ldec7a0 {
    u8 pad_0x0[0x1b8];
    UnkSwapListener_ldec7a0* listener;
    u8 pad_0x1c0[0x40];
    UnkSwapMovement_ldec7a0* movement;
};
static_assert(__builtin_offsetof(UnkSwapPlayer_ldec7a0, movement) == 0x200, "layout");

struct UnkSwapHandle_ldec7a0 {
    u8 pad_0x0[0x10];
    UnkSwapPlayer_ldec7a0* target;

    static UnkSwapPlayer_ldec7a0* Get(UnkSwapHandle_ldec7a0* handle) { return handle ? handle->target : nullptr; }
};

struct UnkSwapFlags_ldec7a0 {
    bool use_position;
    bool force;
    bool retry;
    bool notify;
};

struct UnkSwapManager_ldec7a0 {
    u8 pad_0x0[0x2328];
    s32 request;
    u32 kind;
    CStrId id;
    UnkSwapFlags_ldec7a0 flags;  // 0x2338
    u8 pad_0x233c[0x4];
    u8 field_0x2340[0x660];
    UnkSwapHandle_ldec7a0* field_0x29a0;
    u8 pad_0x29a8[0x10];
    UnkSwapHandle_ldec7a0* field_0x29b8;  // the one in use

    UnkSwapPlayer_ldec7a0* Player() { return UnkSwapHandle_ldec7a0::Get(field_0x29b8); }
};
static_assert(__builtin_offsetof(UnkSwapManager_ldec7a0, flags) == 0x2338, "layout");
static_assert(__builtin_offsetof(UnkSwapManager_ldec7a0, field_0x29a0) == 0x29a0, "layout");
static_assert(__builtin_offsetof(UnkSwapManager_ldec7a0, field_0x29b8) == 0x29b8, "layout");

static inline UnkSubAreaState_ldec7a0* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return reinterpret_cast<UnkSubAreaState_ldec7a0*>(manager);
}

void* fn_7100dec7a0(void* game_manager) {
    auto* manager = static_cast<UnkGameManager*>(game_manager);
    auto* self = static_cast<UnkSwapManager_ldec7a0*>(game_manager);
    if (SubAreaManager()->state == 2)
        return self->Player();

    switch (self->request) {
    case 1: {
        UnkPosition_ldec7a0 position;
        bool on_ground = false;
        bool snapped = false;
        bool raised = false;
        bool fits = fn_7100df34c8(manager, &position, &on_ground, &snapped, &raised, self->flags.retry, false);
        if (UnkSwapPlayer_ldec7a0* player = self->Player()) {
            UnkSwapMovement_ldec7a0* movement = player->movement;
            if (!(fits || movement == nullptr || movement->on_ground) && self->flags.use_position &&
                self->id.data == &g_string_pool->empty)
                fits = fn_7100df34c8(manager, &position, &on_ground, &snapped, &raised, self->flags.retry, true);
        }
        if (fits || self->flags.force) {
            if (self->flags.use_position)
                fn_7100df3984(manager, &position, &on_ground, &snapped, raised, self->kind, self->id);
            else
                fn_7100df3984(manager, nullptr, nullptr, nullptr, false, self->kind, self->id);
        }
        break;
    }
    case 2:
        if (self->Player() != UnkSwapHandle_ldec7a0::Get(self->field_0x29a0) || self->flags.force)
            fn_7100df4610(manager);
        break;
    }
    self->request = 0;

    if (self->flags.notify) {
        if (UnkSwapPlayer_ldec7a0* player = self->Player()) {
            if (UnkSwapListener_ldec7a0* listener = player->listener) {
                listener->Notify(self->field_0x2340);
                self->flags.notify = false;
            }
        }
    }
    return self->Player();
}
