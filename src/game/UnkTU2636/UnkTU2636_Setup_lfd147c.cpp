// Unit 2636 (music): sets up a music slot's two requests from the manager, names them from a table and
// sends them to the manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CBossAIComponent.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game/UnkTU2636.h"
#include "types.h"

using base::global::CStrId;

// A word taken by value; its copy constructor makes a caller pass a copy's address.
struct UnkMusicKind_l08cdc0 {
    u32 value;
    UnkMusicKind_l08cdc0(u32 v) : value(v) {}
    UnkMusicKind_l08cdc0(const UnkMusicKind_l08cdc0& other) : value(other.value) {}
};

__attribute__((visibility("hidden"))) extern const char* g_unk_7101cac1a0[8];
void fn_7100fdbd98(void* manager, s32 slot, s32 kind, void* a, void* b, void* c, void* d);

struct UnkMusicSlot_lfd147c {
    u8 pad_0x0[0x30];
    bool active;        // 0x30
    u8 pad_0x31[0x7];
    u8 field_0x38[0x28];
    u8 field_0x60[0x28];
    u8 field_0x88[0x30];
    u32 field_0xb8;
    u8 pad_0xbc[0x1c];
    void (*field_0xd8)();
    CStrId name_a;      // 0xe0
    u8 field_0xe8[0x30];
    u32 field_0x118;
    u8 pad_0x11c[0x1c];
    void (*field_0x138)();
    CStrId name_b;      // 0x140
    s32 slot;           // 0x148
};

static inline void* MusicManager_lfd147c() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return manager;
}

static inline const char* KindName(s32 kind) {
    return static_cast<u32>(kind) <= 7 ? g_unk_7101cac1a0[kind] : g_empty_text;
}

void fn_7100fd147c(UnkMusicRequest_b55* request, u32 slot, u32 kind, void (*owner)()) {
    UnkMusicSlot_lfd147c* self = reinterpret_cast<UnkMusicSlot_lfd147c*>(request);
    fn_7100fdbd98(MusicManager_lfd147c(), slot, kind, self->field_0x88, self->field_0xe8, self->field_0x38,
                  self->field_0x60);
    self->field_0xd8 = owner;
    self->field_0x138 = owner;
    self->name_a.ReleaseAndTake(CStrId(KindName(kind), true));
    self->name_b.ReleaseAndTake(CStrId(KindName(kind), true));
    self->slot = slot;
    if (self->field_0xb8) {
        self->active = true;
        fn_7100fd54c4(MusicManager_lfd147c(), 0,
                      reinterpret_cast<const UnkMusicRequest_l08cdc0*>(self->field_0x88), 0x20);
    } else {
        self->active = self->field_0x118 != 0;
    }
    if (self->field_0x118)
        fn_7100fd54c4(MusicManager_lfd147c(), 1, reinterpret_cast<const UnkMusicRequest_l08cdc0*>(self->field_0xe8),
                      0x20);
}
