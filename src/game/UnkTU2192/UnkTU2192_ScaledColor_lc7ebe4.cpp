// Unit 2192: sampler handler that sends a scaled, clamped color to a particle target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CFXComponent.h"
#include "game/UnkTU2185.h"
#include "types.h"

[[noreturn]] void fn_7100c7ed50();

struct UnkColorTarget_be4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void SetColor(u32 slot, f32* color, u32 kind);                   // 0xe0
    virtual void SetColorIndexed(u64 index, u32 slot, f32* color, u32 kind);  // 0xe8
};

struct UnkColorKey_be4 {
    u64 index;
    u64 index2;
    u64 slot_hash;
    u64 kind_hash;
};
struct UnkColorOwner_be4 {
    u8 unk_0x0[0x280];
    void* world;
};

struct UnkColorValue_be4 {
    f32 color[4];
    f32 scale;
};

struct UnkColorParams_be4 {
    UnkColorValue_be4* value;  // 0x0
    u8 unk_0x8[8];
    UnkColorKey_be4* key;  // 0x10
    u8 unk_0x18[0x18];
    UnkColorOwner_be4* owner;  // 0x30
    u32 failed;                // 0x38
};

// The sampled parameter block (src/game_aca57c/fn_7100c79a80.cpp's UnkSampleParams), seen through this
// handler's view.
struct UnkSampleParams;

void fn_7100c7ebe4(UnkSampleParams* p_) {
    UnkColorParams_be4* params = reinterpret_cast<UnkColorParams_be4*>(p_);
    if (params->failed)
        fn_7100c7ed50();
    void* world = params->owner->world;
    if (!world || params->key->index == (u64)-1)
        return;
    UnkColorTarget_be4* target =
        reinterpret_cast<UnkColorTarget_be4*>(fn_7101152b90(static_cast<UnkWorld*>(world), params->key->index));
    if (!target)
        return;
    f32 red = params->value->color[0];
    f32 s = params->value->scale;
    f32 blue = params->value->color[2];
    f32 green = params->value->color[1];
    f32 r = s * red, g = green * s, b = s * blue,
        a = params->value->color[3];
    f32 c[4];
    c[0] = r <= 0.0f ? 0.0f : r;
    c[1] = g <= 0.0f ? 0.0f : g;
    c[2] = b <= 0.0f ? 0.0f : b;
    c[3] = a <= 0.0f ? 0.0f : a;
    u64 h = params->key->kind_hash;
    u32 kind;
    if (h == 0xbd2673e0bce97b56ull)
        kind = 1;
    else if (h == 0x61839512038ac025ull)
        kind = 0;
    else
        kind = StringCrc64("E_GEOMETRY", 10) == h ? 2 : 0x7fffffff;
    u32 slot = fn_7100c7b648(params->key->slot_hash);
    if (params->key->index2 != (u64)-1)
        target->SetColorIndexed(params->key->index2, slot, c, kind);
    else
        target->SetColor(slot, c, kind);
}
