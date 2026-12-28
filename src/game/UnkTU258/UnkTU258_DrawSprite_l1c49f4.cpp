// Engine unit 258 (graphics draw-pass handlers): draws one 2D sprite. Switches to its overlay program,
// binds its state, texture and buffers, draws its shadow (one copy to the lower right) or its outline
// (ten copies around it), then the sprite.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkParallelFind.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "engine/UnkGfxPairEntry.h"
#include "engine/UnkGfxResolutionScale.h"
#include "game/UnkGfx258_b0247.h"
#include "game/UnkTU0.h"
#include "game/UnkTU174.h"
#include "game/UnkTU177.h"
#include "game/UnkTU178.h"
#include "game/UnkTU180.h"
#include "game/UnkTU181.h"
#include "game/UnkTU182.h"
#include "game/UnkTU230.h"
#include "game/UnkTU258.h"
#include "game/UnkTU259.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkSpriteDraw_l1c49f4 {
    u8 pad_0x0[0x20];
    base::math::Matrix44 matrix;  // 0x20
    void* texture;  // 0x60
    void* buffers[2];  // 0x68: indexed by bufferIndex
    u32 bufferIndex;  // 0x78
    u8 pad_0x7c[4];
    void* field_0x80;
    u8 pad_0x88[0x60];
    u32 blendEnabled;  // 0xe8
    u32 blendSource;  // 0xec
    u32 blendTarget;  // 0xf0
    u32 border;  // 0xf4: 0 none, 1 or 2 a shadow, 3 or 4 an outline
    base::math::CVector4D color;  // 0xf8
    u8 pad_0x108[0x40];
    u32 stateId;  // 0x148
    u8 pad_0x14c[4];
    base::global::CStrId textureName;  // 0x150: when set, names the texture in place of `texture`
    s32 programKey;  // 0x158
    base::math::CVector4D field_0x15c;
    base::math::CVector4D field_0x16c;
    u8 pad_0x17c[4];
    u8 hidden;  // 0x180
    u8 smooth;  // 0x181
    u8 pad_0x182;
    u8 ready;  // 0x183
    u8 clamped;  // 0x184
};
static_assert(__builtin_offsetof(UnkSpriteDraw_l1c49f4, clamped) == 0x184, "layout");

struct UnkFrameTime_l1c49f4 {
    u8 pad_0x0[0x2c];
    f32 time;  // 0x2c
};

struct UnkCachedMatrix_b0231;  // The sprite as unit 223 lays it out.
struct UnkSize_b0231;
base::math::Matrix44* fn_710019c3c8(UnkCachedMatrix_b0231* self, const UnkSize_b0231* size);
extern const base::math::CVector4D g_unk_7101647c0c __attribute__((visibility("hidden")));
struct UnkVec4_b0154r;  // Four floats.
extern UnkVec4_b0154r g_unk_7101647c2c __attribute__((visibility("hidden")));

static inline void* FindTexture_l1c49f4(UnkTextureMap_b0247* map, const base::global::CStrId& name) {
    UnkGfxPairEntry* entry = UnkParallelFindSlot(map, name);
    return entry != &map->values[map->count] ? entry->second : nullptr;
}

static inline void DrawIndexed_l1c49f4(UnkGfx258_b0247* self) {
    if (fn_7100159c80()) {
        self->field_0x317add0++;
        DrawIndexedFromCurrentState(0, -1);
    }
}

static inline void Translate_l1c49f4(base::math::Matrix44* m, f32 x, f32 y, f32 z) {
    m->m[3] = x + m->m[3];
    m->m[7] = y + m->m[7];
    m->m[11] = z + m->m[11];
}

void fn_71001c49f4(UnkGfx258_b0247* self, UnkRenderEntry_b0247* entry) {
    if (!self->field_0x3183667)
        return;
    UnkSpriteDraw_l1c49f4* sprite = reinterpret_cast<UnkSpriteDraw_l1c49f4*>(entry->cmd);
    if (sprite->hidden)
        return;
    if (!sprite->ready)
        return;
    if (sprite->programKey != self->field_0x317af78)
        fn_71001cafa0(reinterpret_cast<UnkGraphicsSystem*>(self), true, true, sprite->programKey);
    if (self->field_0x3183650 != (s32)sprite->stateId) {
        u32 enabled = sprite->blendEnabled;
        u32 source = sprite->blendSource;
        u32 target = sprite->blendTarget;
        fn_710015a680(enabled);
        fn_710015a500(source, target);
        s32 mode = sprite->smooth ? 2 : 1;
        fn_7100160ab0(0, mode, 1);
        fn_7100160990(0, mode, 1);
        self->field_0x3183650 = sprite->stateId;
    }
    void* texture;
    if (sprite->textureName.data == &g_string_pool->empty)
        texture = sprite->texture;
    else
        texture = FindTexture_l1c49f4(&self->field_0x3183628, sprite->textureName);
    SetGraphicsSlotPointer(0, texture, 1);

    u64 location;
    if (fn_71001aa0b4(self->field_0x317af70, 1, 0x74, &location)) {
        f32 time = reinterpret_cast<UnkFrameTime_l1c49f4*>(g_unk_7101d47328)->time;
        fn_710015e1f0(self->field_0x317af68, 1, location, 1, &time);
    }
    fn_7100161800(sprite->buffers[sprite->bufferIndex]);
    fn_7100154420(sprite->field_0x80);
    if (sprite->clamped) {
        fn_7100160810(0, 2, 1);
        fn_7100160890(0, 2, 1);
    }

    u32 border = sprite->border;
    if (border != 0) {
        if (border == 3 || border == 4) {
            base::math::Vector3 offset(0.0f, border == 3 ? 4.0f : 7.0f, 0.0f);
            f32 scale = g_unk_7101a1e75c.x;
            offset.x *= scale;
            offset.y *= scale;
            if (fn_71001aa0b4(self->field_0x317af70, 1, 0x59, &location)) {
                base::math::CVector4D color = *reinterpret_cast<const base::math::CVector4D*>(&g_unk_7101647c2c);
                fn_710015e1f0(self->field_0x317af68, 1, location, 4, &color.x);
            }
            f32 angle = 0.0f;
            for (u32 i = 0; i < 10; i++) {
                base::math::Matrix44 rotation = MakeRotationMatrixZ(angle);
                base::math::Vector3 moved = TransformPointByMatrixWithPerspectiveDivide(
                    reinterpret_cast<const UnkMat4f*>(&rotation), &offset);
                angle += 0.62831855f;
                base::math::Matrix44 matrix;
                base::math::CopyMatrix(&matrix, sprite->matrix);
                f32 width = (u32)self->field_0x317aa08[2];
                f32 height = (u32)self->field_0x317aa08[3];
                f32 aspect = width / height;
                moved.y /= aspect;
                Translate_l1c49f4(&matrix, moved.x / width, moved.y / height, 0.0f);
                fn_710015bf40(&matrix, aspect);
                fn_710015e4b0(self->field_0x317af68, 0, self->field_0x317ae18, 4, 1, &matrix, 1);
                DrawIndexed_l1c49f4(self);
            }
        } else {
            f32 offset = (border == 1 ? 4.0f : 7.0f) * g_unk_7101a1e75c.x;
            if (fn_71001aa0b4(self->field_0x317af70, 1, 0x59, &location)) {
                base::math::CVector4D color = *reinterpret_cast<const base::math::CVector4D*>(&g_unk_7101647c2c);
                fn_710015e1f0(self->field_0x317af68, 1, location, 4, &color.x);
            }
            base::math::Matrix44 matrix;
            base::math::CopyMatrix(&matrix, sprite->matrix);
            f32 width = (u32)self->field_0x317aa08[2];
            f32 height = (u32)self->field_0x317aa08[3];
            f32 aspect = width / height;
            Translate_l1c49f4(&matrix, offset / width, offset / aspect / height, 0.0f);
            fn_710015bf40(&matrix, aspect);
            fn_710015e4b0(self->field_0x317af68, 0, self->field_0x317ae18, 4, 1, &matrix, 1);
            DrawIndexed_l1c49f4(self);
        }
    }

    if (self->field_0x317ae18) {
        const base::math::Matrix44* matrix = fn_710019c3c8(reinterpret_cast<UnkCachedMatrix_b0231*>(sprite),
                                                           reinterpret_cast<const UnkSize_b0231*>(self->field_0x317aa08));
        fn_710015e4b0(self->field_0x317af68, 0, self->field_0x317ae18, 4, 1, matrix, 1);
    }
    if (fn_71001aa0b4(self->field_0x317af70, 1, 0x59, &location)) {
        base::math::CVector4D color;
        color.x = sprite->color.x;
        color.y = sprite->color.y;
        color.z = sprite->color.z;
        color.w = sprite->color.w;
        fn_710015e1f0(self->field_0x317af68, 1, location, 4, &color.x);
    }
    if (fn_71001aa0b4(self->field_0x317af70, 1, 0x115, &location))
        fn_710015e1f0(self->field_0x317af68, 1, location, 4, &sprite->field_0x15c.x);
    if (fn_71001aa0b4(self->field_0x317af70, 1, 0x116, &location))
        fn_710015e1f0(self->field_0x317af68, 1, location, 4, &sprite->field_0x16c.x);
    fn_7100160ab0(0, 2, 1);
    fn_7100160990(0, 2, 1);
    fn_7100160d50(0, 2, 1);
    DrawIndexed_l1c49f4(self);
    if (sprite->clamped) {
        fn_7100160810(0, 0, 1);
        fn_7100160890(0, 0, 1);
    }
    if (self->field_0x317af78) {
        fn_71001cafa0(reinterpret_cast<UnkGraphicsSystem*>(self), true, true, 0);
    } else if (fn_71001aa0b4(self->field_0x317af70, 1, 0x5a, &location)) {
        base::math::CVector4D color = g_unk_7101647c0c;
        fn_710015e1f0(self->field_0x317af68, 1, location, 4, &color.x);
    }
}
