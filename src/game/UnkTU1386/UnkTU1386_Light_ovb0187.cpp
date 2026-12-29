// Unit 1386 (tools/tu_map.py, no name hint): like fn_71008e8df4 (src/game/UnkUnit1385/UnkUnit1385_b43.cpp) it
// pushes the object's values at +0xac, +0xb0 to its owner (+0x120): the first, at least zero, into the light
// reached through the owner's +0x138 and +0x78 (+0x7c); the second, at least 5, through fn_710020c9ac on the
// owner's member at +0x20. Then it points the light's vector at +0x30 along its own direction, the length
// being the third value (+0xb4), marks it dirty (+0x1b8) and updates the +0x138 object (fn_71001bdc3c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/UnkSceneLight_0x140.h"
#include "game/UnkTU251.h"
#include "game/UnkTU290.h"
#include "types.h"

typedef f32 UnkAliasF32_b0187i;

struct UnkLightSelf_b0187i {
    u8 pad_0x0[0xac];
    f32 a;  // 0xac
    f32 b;  // 0xb0
    f32 c;  // 0xb4
    u8 pad_0xb8[0x68];
    UnkSceneLight_0x140* owner;  // 0x120
};
static_assert(__builtin_offsetof(UnkLightSelf_b0187i, owner) == 0x120, "UnkLightSelf_b0187i layout");

static inline f32 Max_b0187i(f32 x, f32 y) { return x < y ? y : x; }

void fn_71008e966c(UnkLightSelf_b0187i* self) {
    f32 a = self->a;
    f32 b = self->b;
    f32 length = self->c;
    *reinterpret_cast<UnkAliasF32_b0187i*>(&self->owner->field_0x138->field_0x78->field_0x7c) = Max_b0187i(a, 0.0f);
    fn_710020c9ac(&self->owner->field_0x20, Max_b0187i(b, 5.0f));
    UnkSceneLight_0x140* owner = self->owner;
    UnkSceneLightSource* light = owner->field_0x138->field_0x78;
    f32 inv = 1.0f / (sqrtf(light->field_0x30.x * light->field_0x30.x + light->field_0x30.y * light->field_0x30.y +
                            light->field_0x30.z * light->field_0x30.z) + 0.0001f);
    f32 x = light->field_0x30.x * inv;
    f32 y = light->field_0x30.y * inv;
    f32 z = light->field_0x30.z * inv;
    UnkSceneLightHolder* holder = owner->field_0x138;
    light = holder->field_0x78;
    light->field_0x30.x = length * x;
    light->field_0x30.y = length * y;
    light->field_0x30.z = length * z;
    light->field_0x1b8 = true;
    fn_71001bdc3c(holder);
}
