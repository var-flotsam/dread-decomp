// Engine unit 258 (graphics draw-pass handlers): draws one text object. Binds its state, draws its
// shadow (one copy to the lower right) or its outline (ten copies around it), then the text, then its
// glow (ten blended copies around it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkGfx258_b0247.h"
#include "game/UnkTU174.h"
#include "game/UnkTU177.h"
#include "game/UnkTU180.h"
#include "game/UnkTU181.h"
#include "game/UnkTU182.h"
#include "game/UnkTU230.h"
#include "game/UnkTU258.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkTextDraw_l1c54d4 {
    u8 pad_0x0[0x118];
    void* buffers[2];  // 0x118: indexed by bufferIndex
    u32 bufferIndex;  // 0x128
    u8 pad_0x12c[4];
    void* field_0x130;
    void* texture;  // 0x138
    u32 blendEnabled;  // 0x140
    u32 blendSource;  // 0x144
    u32 blendTarget;  // 0x148
    u32 border;  // 0x14c: 0 none, 1 or 2 a shadow, 3 or 4 an outline
    base::math::CVector4D color;  // 0x150
    u8 pad_0x160[0x44];
    u32 stateId;  // 0x1a4
    u8 pad_0x1a8[7];
    u8 smooth;  // 0x1af
    u8 pad_0x1b0[4];
    u8 hasGlow;  // 0x1b4
    u8 pad_0x1b5[3];
    f32 glowAlpha;  // 0x1b8
    f32 glowSize;  // 0x1bc
};
static_assert(__builtin_offsetof(UnkTextDraw_l1c54d4, glowSize) == 0x1bc, "layout");

struct UnkView_ovb0245;  // The text as unit 224 lays it out.
struct UnkSize_ovb0245;
base::math::Matrix44 fn_710019da10(UnkView_ovb0245* self, UnkSize_ovb0245* size, f32 x, f32 y);
base::math::Matrix44* fn_710019d920(UnkView_ovb0245* self, UnkSize_ovb0245* size);
u32 fn_710019daf0(UnkTextDraw_l1c54d4* self);

static inline UnkView_ovb0245* AsView_l1c54d4(UnkTextDraw_l1c54d4* text) {
    return reinterpret_cast<UnkView_ovb0245*>(text);
}

static inline UnkSize_ovb0245* SizeOf_l1c54d4(UnkGfx258_b0247* self) {
    return reinterpret_cast<UnkSize_ovb0245*>(self->field_0x317aa08);
}

static inline f32 ClampUnit_l1c54d4(f32 v) {
    return !(v <= 0.0f) ? (!(v >= 1.0f) ? v : 1.0f) : 0.0f;
}

static inline void DrawText_l1c54d4(UnkGfx258_b0247* self, UnkTextDraw_l1c54d4* text) {
    u32 count = fn_710019daf0(text);
    if (fn_7100159c80()) {
        self->field_0x317add0++;
        DrawIndexedFromCurrentState(0, count);
    }
}

void fn_71001c54d4(UnkGfx258_b0247* self, UnkRenderEntry_b0247* entry) {
    if (!self->field_0x3183667)
        return;
    if (!self->field_0x317ae18)
        return;
    UnkTextDraw_l1c54d4* text = reinterpret_cast<UnkTextDraw_l1c54d4*>(entry->cmd);
    if (self->field_0x3183650 != (s32)text->stateId) {
        u32 enabled = text->blendEnabled;
        u32 source = text->blendSource;
        u32 target = text->blendTarget;
        fn_710015a680(enabled);
        fn_710015a500(source, target);
        s32 mode = text->smooth ? 2 : 1;
        fn_7100160ab0(0, mode, 1);
        fn_7100160990(0, mode, 1);
        self->field_0x3183650 = text->stateId;
    }
    SetGraphicsSlotPointer(0, text->texture, true);
    fn_7100161800(text->buffers[text->bufferIndex]);
    fn_7100154420(text->field_0x130);

    u32 border = text->border;
    if (border != 0) {
        if (border == 3 || border == 4) {
            base::math::Vector3 offset(0.0f, border == 3 ? 4.0f : 7.0f, 0.0f);
            u64 location;
            if (fn_71001aa0b4(self->field_0x317af70, 1, 0x59, &location)) {
                f32 alpha = text->color.w;
                alpha *= alpha * alpha;
                base::math::CVector4D color = {0.0f, 0.0f, 0.0f, ClampUnit_l1c54d4(alpha)};
                fn_710015e1f0(self->field_0x317af68, 1, location, 4, &color.x);
            }
            f32 angle = 0.0f;
            for (u32 i = 0; i < 10; i++) {
                base::math::Matrix44 rotation = MakeRotationMatrixZ(angle);
                base::math::Vector3 moved = TransformPointByMatrixWithPerspectiveDivide(
                    reinterpret_cast<const UnkMat4f*>(&rotation), &offset);
                angle += 0.62831855f;
                base::math::Matrix44 matrix = fn_710019da10(AsView_l1c54d4(text), SizeOf_l1c54d4(self), moved.x, moved.y);
                fn_710015e4b0(self->field_0x317af68, 0, self->field_0x317ae18, 4, 1, &matrix, 1);
                DrawText_l1c54d4(self, text);
            }
        } else {
            f32 offset = border == 1 ? 4.0f : 7.0f;
            u64 location;
            if (fn_71001aa0b4(self->field_0x317af70, 1, 0x59, &location)) {
                base::math::CVector4D color;
                color.x = 0.0f;
                color.y = 0.0f;
                color.z = 0.0f;
                color.w = text->color.w;
                fn_710015e1f0(self->field_0x317af68, 1, location, 4, &color.x);
            }
            base::math::Matrix44 matrix = fn_710019da10(AsView_l1c54d4(text), SizeOf_l1c54d4(self), offset, offset);
            fn_710015e4b0(self->field_0x317af68, 0, self->field_0x317ae18, 4, 1, &matrix, 1);
            DrawText_l1c54d4(self, text);
        }
    }

    if (self->field_0x317ae18) {
        const base::math::Matrix44* matrix = fn_710019d920(AsView_l1c54d4(text), SizeOf_l1c54d4(self));
        fn_710015e4b0(self->field_0x317af68, 0, self->field_0x317ae18, 4, 1, matrix, 1);
    }
    u64 location;
    if (fn_71001aa0b4(self->field_0x317af70, 1, 0x59, &location)) {
        base::math::CVector4D color;
        color.x = text->color.x;
        color.y = text->color.y;
        color.z = text->color.z;
        color.w = text->color.w;
        fn_710015e1f0(self->field_0x317af68, 1, location, 4, &color.x);
    }
    if (fn_71001aa0b4(self->field_0x317af70, 1, 0x5a, &location)) {
        base::math::CVector4D color = {};
        fn_710015e1f0(self->field_0x317af68, 1, location, 4, &color.x);
    }
    fn_7100160ab0(0, 2, 1);
    fn_7100160990(0, 2, 1);
    fn_7100160d50(0, 2, 1);
    DrawText_l1c54d4(self, text);

    if (text->hasGlow) {
        base::math::Vector3 offset(0.0f, ClampUnit_l1c54d4(text->glowSize) * 5.0f, 0.0f);
        if (fn_71001aa0b4(self->field_0x317af70, 1, 0x59, &location)) {
            f32 glowAlpha = text->glowAlpha;
            base::math::CVector4D color;
            color.x = text->color.x;
            color.y = text->color.y;
            color.z = text->color.z;
            color.w = glowAlpha * text->color.w;
            fn_710015e1f0(self->field_0x317af68, 1, location, 4, &color.x);
        }
        u32 enabled = text->blendEnabled;
        u32 source = text->blendSource;
        u32 target = text->blendTarget;
        fn_710015a680(0);
        fn_710015a500(6, 1);
        f32 angle = 0.0f;
        for (u32 i = 0; i < 10; i++) {
            base::math::Matrix44 rotation = MakeRotationMatrixZ(angle);
            base::math::Vector3 moved = TransformPointByMatrixWithPerspectiveDivide(
                reinterpret_cast<const UnkMat4f*>(&rotation), &offset);
            angle += 0.62831855f;
            base::math::Matrix44 matrix = fn_710019da10(AsView_l1c54d4(text), SizeOf_l1c54d4(self), moved.x, moved.y);
            fn_710015e4b0(self->field_0x317af68, 0, self->field_0x317ae18, 4, 1, &matrix, 1);
            DrawText_l1c54d4(self, text);
        }
        fn_710015a680(enabled);
        fn_710015a500(source, target);
    }
}
