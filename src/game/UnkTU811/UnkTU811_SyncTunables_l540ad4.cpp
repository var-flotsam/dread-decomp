// Unit 811 (CEmmyAIComponent hint): copies each tunable whose value differs from the cached copy into
// the cache (and back into the tunables), then refreshes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "game/UnkTU811.h"

struct UnkTunables_l540ad4 {
    u8 pad_0x0[0x8];
    bool field_0x8;
    u8 pad_0x9[0x38 - 0x9];
    bool field_0x38;
    u8 pad_0x39[0x3];
    f32 field_0x3c;
    u8 pad_0x40[0xac - 0x40];
    f32 field_0xac;
    u8 pad_0xb0[0x124 - 0xb0];
    f32 field_0x124;
    bool field_0x128;
    u8 pad_0x129[0x144 - 0x129];
    f32 field_0x144;
    f32 field_0x148;
};

struct UnkContext_l540ad4 {
    void** vtable;
    UnkTunables_l540ad4* Tunables() {
        return reinterpret_cast<UnkTunables_l540ad4* (*)(UnkContext_l540ad4*)>(vtable[0xd8 / 8])(this);
    }
};

struct UnkTunableCache_l540ad4 {
    bool field_0x0;  // 0x0
    bool field_0x1;  // 0x1
    u8 pad_0x2[0x490 - 0x2];
    f32 field_0x490;  // 0x490
    u8 pad_0x494[0x4];
    f32 field_0x498;  // 0x498
    u8 pad_0x49c[0x4a4 - 0x49c];
    f32 field_0x4a4;  // 0x4a4
    bool field_0x4a8;  // 0x4a8
    u8 pad_0x4a9[0x4b4 - 0x4a9];
    f32 field_0x4b4;  // 0x4b4
    f32 field_0x4b8;  // 0x4b8
};

struct UnkEmmyAI_l540ad4 {
    void** vtable;
    u8 pad_0x8[0x14778 - 0x8];
    UnkTunableCache_l540ad4 cache;  // 0x14778
    u8 pad_0x14c34[0x29ee0 - 0x14c34];
    UnkContext_l540ad4* context;  // 0x29ee0

    void vf_0x828() { reinterpret_cast<void (*)(UnkEmmyAI_l540ad4*)>(vtable[0x828 / 8])(this); }
    UnkTunables_l540ad4* Tunables() { return context->Tunables(); }
};
static_assert(__builtin_offsetof(UnkEmmyAI_l540ad4, cache) == 0x14778, "UnkEmmyAI_l540ad4 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l540ad4, context) == 0x29ee0, "UnkEmmyAI_l540ad4 layout");

void fn_7100540ad4(UnkEmmyAI_l540ad4* self) {
    UnkTunableCache_l540ad4& cache = self->cache;

    if (self->Tunables()->field_0x8 != cache.field_0x1) {
        bool value = self->Tunables()->field_0x8;
        self->Tunables()->field_0x8 = value;
        cache.field_0x1 = value;
    }
    if (self->Tunables()->field_0xac != cache.field_0x498) {
        f32 value = self->Tunables()->field_0xac;
        self->Tunables()->field_0xac = value;
        cache.field_0x498 = value;
    }
    if (self->Tunables()->field_0x38 != cache.field_0x0) {
        bool value = self->Tunables()->field_0x38;
        self->Tunables()->field_0x38 = value;
        if (value != cache.field_0x0) {
            cache.field_0x0 = value;
            self->vf_0x828();
        }
    }
    if (self->Tunables()->field_0x3c != cache.field_0x490) {
        f32 value = self->Tunables()->field_0x3c;
        self->Tunables()->field_0x3c = value;
        cache.field_0x490 = value;
    }
    if (self->Tunables()->field_0x124 != cache.field_0x4a4) {
        f32 value = self->Tunables()->field_0x124;
        value = !(value < 0.0f) ? value : 0.0f;
        self->Tunables()->field_0x124 = value;
        cache.field_0x4a4 = self->Tunables()->field_0x124;
    }
    if (self->Tunables()->field_0x128 != cache.field_0x4a8) {
        bool value = self->Tunables()->field_0x128;
        self->Tunables()->field_0x128 = value;
        cache.field_0x4a8 = self->Tunables()->field_0x128;
    }
    if (self->Tunables()->field_0x144 != cache.field_0x4b4) {
        f32 value = self->Tunables()->field_0x144;
        self->Tunables()->field_0x144 = value;
        cache.field_0x4b4 = value;
    }
    if (self->Tunables()->field_0x148 != cache.field_0x4b8) {
        f32 value = self->Tunables()->field_0x148;
        self->Tunables()->field_0x148 = value;
        cache.field_0x4b8 = value;
    }
    fn_7100540dd0(reinterpret_cast<char*>(self));
}
