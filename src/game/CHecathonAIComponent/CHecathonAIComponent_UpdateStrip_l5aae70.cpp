// CHecathonAIComponent's unit: keeps the plankton strip under the actor up to date: builds the arc it covers,
// then shows it with the strength it has, fading in while the actor prepares to eat, or at full strength, when
// the arc also touches the player.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCharClassHecathonAIComponent.h"
#include "game/CHecathonAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkHecathonAI_b60.h"
#include "game/UnkPlanktonFX_l808234.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

using base::math::Vector3;

struct UnkRefl_fn_71005aad7c;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_71005aad7c>(void*);

// The outlines of an arc, as a collision shape.
struct UnkArcShape_l5aae70 {
    u8 data[0x120];

    UnkArcShape_l5aae70() { fn_7100d62b04(reinterpret_cast<UnkPolygonCollectionShape_b42a3*>(this)); }
    ~UnkArcShape_l5aae70() { fn_7100d62bd8(this); }

    UnkTileOutlines* Outlines() { return reinterpret_cast<UnkTileOutlines*>(this); }
};

struct UnkHecathonStripTunable_l5aae70 {
    u8 pad_0x0[0x28];
    f32 prepare_time;  // 0x28
};

struct UnkHecathonAI_l5ab53c;
struct UnkLavaDropsShape_A2_b71;
void fn_71005ab53c(UnkHecathonAI_l5ab53c* self, UnkLavaDropsShape_A2_b71* shape);
// Adds the outlines of an arc around `center` to `out`.
void fn_7100c66c60(const Vector3* center, const Vector3* axisA, const Vector3* axisB, u32 flags,
                   f32 startAngle, f32 step, f32 radius, f32 offset, UnkTileOutlines* out,
                   u32 count);
// Shows the strip along the outlines.
struct UnkHecathonFX_l5aa4b4;
struct UnkHecathonOutlines_l5aa4b4;
void fn_7100808598(UnkHecathonFX_l5aa4b4* fx, const UnkHecathonOutlines_l5aa4b4* shape, const Vector3* from, bool flag,
                   f32 value);
void fn_710080b460(UnkPlanktonFX_l808234* self, f32 size);

static inline Vector3 operator-(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}

static inline Vector3 PositionOf(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

static inline void Show(UnkPlanktonFX_l808234* plankton, f32 strength, UnkTileOutlines* outlines,
                        Vector3 position, bool fading) {
    fn_7100808598(reinterpret_cast<UnkHecathonFX_l5aa4b4*>(plankton),
                  reinterpret_cast<const UnkHecathonOutlines_l5aa4b4*>(outlines), &position, fading, strength);
}

// Where the strip hangs: 200 above the actor.
static inline Vector3 StripPosition(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54 + 200.0f, 0.0f);
}

void fn_71005aae70(UnkHecathonAI_b60* self, f32 dt, bool keep) {
    UnkPlanktonFX_l808234* plankton = reinterpret_cast<UnkPlanktonFX_l808234*>(
        base::reflection::refl_FindTyped<UnkRefl_fn_71005aad7c>(self->field_0x18));
    plankton->field_0x128a = true;

    UnkArcShape_l5aae70 arc;
    const Vector3 center = PositionOf(self->owner);
    const Vector3 right(1.0f, 0.0f, 0.0f);
    const Vector3 down = -Vector3(0.0f, 1.0f, 0.0f);
    fn_7100c66c60(&center, &right, &down, 0x8040b, -2.7f, 0.04363323f, 1600.0f, 200.0f,
                  arc.Outlines(), 20);

    if (keep) {
        const Vector3 position = StripPosition(self->owner);
        Show(plankton, plankton->stripAlpha, arc.Outlines(), position, true);
        return;
    }
    if (!self->field_0x147c8 && self->field_0x147ce) {
        self->field_0x147ce = false;
        self->field_0x14768 = 0.0f;
    }
    if (self->field_0x14768 > 0.0f) {
        self->field_0x14768 -= dt;
        if (plankton) {
            const auto& tunable =
                reinterpret_cast<const UnkHecathonStripTunable_l5aae70&>(g_tunable_char_class_hecatho_ai_component);
            const f32 strength = 1.0f - self->field_0x14768 / tunable.prepare_time;
            Show(plankton, strength, arc.Outlines(), StripPosition(self->owner), false);
        }
    } else {
        fn_71005ab53c(reinterpret_cast<UnkHecathonAI_l5ab53c*>(self), reinterpret_cast<UnkLavaDropsShape_A2_b71*>(&arc));
        Show(plankton, 1.0f, arc.Outlines(), StripPosition(self->owner), false);
        fn_710080b460(plankton, 1.0f);
    }
}
