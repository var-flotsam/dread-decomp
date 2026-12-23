// Unit 267 (render pass, no reliable name): sets the render target up for one draw (scale, offsets, blend
// flags and the two tint colours) and draws with a copy of the pass's viewport.
// Names and layouts are placeholders.
#include "base/math/CVector4D.h"
#include "base/math/Vector3.h"
#include "game/UnkRenderTargetA1.h"
#include "game/UnkTU259.h"
#include "types.h"

using base::math::CVector4D;
using base::math::UnkVector4D;
using base::math::Vector3;

// As the caller (UnkTU267_Draw_l1e8824.cpp) declares this function; cast to this file's view.
struct UnkPassOwner_l1e8824;
struct UnkRect_l1e8824;

void fn_71001d2ea4(UnkRenderTargetA1* target, u32 a, u32* b, CVector4D* color);
void fn_71001d09a8(UnkRenderTargetA1* target, const CVector4D& v);
void fn_71001d09b8(UnkRenderTargetA1* target, f32 a, f32 b);
void fn_71001d09d0(UnkRenderTargetA1* target, f32 a);
void fn_71001e8a20(UnkPassOwner_l1e8824* self, UnkRect_l1e8824* viewport);

struct UnkViewport_l1e8670 {
    u64 origin;  // 0x0
    u64 size;    // 0x8
    u32 minDepth;
    u32 maxDepth;
};

struct UnkPass_l1e8670 {
    u8 pad_0x0[0xa0];
    UnkRenderTargetA1* target;     // 0xa0
    void* object;                  // 0xa8
    UnkViewport_l1e8670 viewport;  // 0xb0
    UnkViewport_l1e8670 current;   // 0xc8
    u8 pad_0xe0[0x110 - 0xe0];
    CVector4D color;  // 0x110
    u8 pad_0x120[0x130 - 0x120];
    f32 field_0x130;
    f32 field_0x134;
    f32 field_0x138;
    u8 pad_0x13c[0x16c - 0x13c];
    bool tinted;  // 0x16c
};
static_assert(__builtin_offsetof(UnkPass_l1e8670, tinted) == 0x16c, "UnkPass_l1e8670 layout");

// The render target's flag this function reads.
struct UnkTargetFlag_l1e8670 {
    u8 pad_0x0[0x3183666];
    bool flag;  // 0x3183666
};

static inline bool Flag(const UnkRenderTargetA1* target) {
    return reinterpret_cast<const UnkTargetFlag_l1e8670*>(target)->flag;
}

static inline Vector3 Scaled(const Vector3& v, f32 s) {
    return Vector3(v.x * s, v.y * s, v.z * s);
}

void fn_71001e8670(UnkPassOwner_l1e8824* owner, UnkRect_l1e8824* rect, bool a, bool b, Vector3 tint, f32 f) {
    UnkPass_l1e8670* self = reinterpret_cast<UnkPass_l1e8670*>(owner);
    u32 out = 0;
    UnkVector4D current;
    fn_71001d2ea4(self->target, 0, &out, &current);

    f32 x;
    f32 y;
    f32 z;
    if (self->tinted) {
        Vector3 scaled = Scaled(Vector3(self->color.x, self->color.y, self->color.z), current.w);
        x = scaled.x;
        y = scaled.y;
        z = scaled.z;
    } else {
        x = tint.x;
        y = tint.y;
        z = tint.z;
    }

    fn_71001d09a8(self->target, fn_710007b5c0(&self->color, current.w));
    fn_71001d09b8(self->target, self->field_0x130, self->field_0x134);
    fn_71001ced08(self->target, self->tinted);
    fn_71001d09d0(self->target, self->field_0x138);
    fn_71001cc550(self->target, a, b, 0);
    fn_71001d1ec8(self->target, f);

    UnkRenderTargetA1* target = self->target;
    if (self->tinted) {
        fn_71001d1e78(target, 0.0f, 0.0f, Flag(target) ? 0.5f : 0.0f, 1.0f);
        fn_71001d1e78(self->target, x, y, z, 1.0f);
    } else if (Flag(target)) {
        fn_71001d1e78(target, 0.0f, 0.0f, 0.5f, 1.0f);
    } else {
        fn_71001d1e78(target, tint.x, tint.y, tint.z, 1.0f);
    }

    self->current.origin = self->viewport.origin;
    self->current.size = self->viewport.size;
    self->current.minDepth = self->viewport.minDepth;
    self->current.maxDepth = self->viewport.maxDepth;
    fn_71001e8a20(owner, reinterpret_cast<UnkRect_l1e8824*>(&self->current));
    fn_71001ced08(self->target, 0);
    self->object = nullptr;
}
