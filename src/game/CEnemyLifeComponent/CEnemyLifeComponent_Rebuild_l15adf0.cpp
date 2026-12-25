// CEnemyLifeComponent's unit: rebuilds the enemy's life bar, a scene object with a black backing quad and
// a fill quad whose width and colour follow the life left.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/UnkActor.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU140.h"
#include "game/UnkTU252.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::UnkVector4D;

// Restarts a scene object with a mode, a count and three lists.

// Up to four points with their count.
struct UnkQuad_l15adf0 {
    u32 count;
    base::math::Vector3 points[4];

    UnkQuad_l15adf0() : count(0) {}
    void Add(const base::math::Vector3& p) {
        points[count] = p;
        ++count;
    }
    // The same from its three coordinates.
    void Add(f32 x, f32 y, f32 z) {
        base::math::Vector3& p = points[count];
        p.x = x;
        p.y = y;
        p.z = z;
        ++count;
    }
    UnkSceneSpan Span() { return UnkSceneSpan{points, count}; }
};

struct UnkLifeBarSettings_l15adf0 {
    u8 pad_0x0[0x139];
    bool show_bar;               // 0x139
    u8 pad_0x13a[0x2];
    base::math::Vector3 offset;  // 0x13c
};

struct UnkEnemyLife_l15adf0 {
    u8 pad_0x0[0x30];
    UnkActor* actor;    // 0x30
    u8 pad_0x38[0x18];
    f32 max_life;       // 0x50
    f32 life;           // 0x54
    u8 pad_0x58[0x208];
    UnkLifeBarSettings_l15adf0* settings;  // 0x260
    u8 pad_0x268[0x8];
    UnkSceneObject* bar;  // 0x270

    f32 LifeFraction() const { return max_life > 1.1920929e-07f ? life / max_life : 0.0f; }
    // The right edge of the fill quad.
    f32 FillRight() const {
        if (max_life > 1.1920929e-07f)
            return life / max_life * 97.0f + -48.5f;
        return -48.5f;
    }
};
static_assert(__builtin_offsetof(UnkEnemyLife_l15adf0, bar) == 0x270, "UnkEnemyLife_l15adf0 layout");

typedef bool (*UnkAIQuery_l15adf0)(void*);

static inline void PlaceBar_l15adf0(UnkSceneObject* bar, const base::math::Vector3& position) {
    fn_7100149460(bar, &position);
}

void fn_710115adf0(UnkEnemyLife_l15adf0* self) {
    if (self->bar) {
        fn_71002199d8(g_unk_7101d47300, reinterpret_cast<UnkItemBase_71011a91c4*>(&self->bar->field_0x8), 0);
        self->bar = nullptr;
    }
    if (!self->settings->show_bar)
        return;
    void* ai = self->actor->field_0x240;
    if (ai && !reinterpret_cast<UnkAIQuery_l15adf0>((*reinterpret_cast<void***>(ai))[0x5c8 / 8])(ai))
        return;

    {
        UnkRenderManager* manager = g_unk_7101d47300;
        UnkSceneObject* bar = nullptr;
        fn_7100149930(manager->field_0x218, nullptr, &bar, &g_empty_str_id);
        fn_7100219ae0(manager, bar ? &bar->field_0x8 : nullptr, 0);
        self->bar = bar;
    }

    UnkVector4D black(0.0f, 0.0f, 0.0f, 1.0f);
    UnkQuad_l15adf0 back;
    back.Add(base::math::Vector3(-50.0f, 6.0f, 0.0f));
    back.Add(base::math::Vector3(50.0f, 6.0f, 0.0f));
    back.Add(base::math::Vector3(-50.0f, -6.0f, 0.0f));
    back.Add(base::math::Vector3(50.0f, -6.0f, 0.0f));
    fn_7100148128(self->bar, 6, 2, back.Span(), UnkSceneSpan{&black, 1}, UnkSceneSpan{nullptr, 0});

    UnkVector4D color(0.0f, 1.0f, 0.0f, 1.0f);
    f32 fraction = self->LifeFraction();
    if (fraction <= 0.33f) {
        UnkVector4D red(1.0f, 0.0f, 0.0f, 1.0f);
        fn_710007b518(&color, &red);
    } else if (fraction <= 0.66f) {
        UnkVector4D orange(1.0f, 0.5f, 0.0f, 1.0f);
        fn_710007b518(&color, &orange);
    }

    UnkQuad_l15adf0 fill;
    fill.Add(base::math::Vector3(-48.5f, 4.5f, 0.0f));
    fill.Add(self->FillRight(), 4.5f, 0.0f);
    fill.Add(base::math::Vector3(-48.5f, -4.5f, 0.0f));
    fill.Add(self->FillRight(), -4.5f, 0.0f);
    fn_7100148128(self->bar, 6, 2, fill.Span(), UnkSceneSpan{&color, 1}, UnkSceneSpan{nullptr, 0});

    PlaceBar_l15adf0(self->bar, base::math::Vector3(self->actor->field_0x44, self->actor->field_0x54,
                                                    self->actor->field_0x64) + self->settings->offset);
    fn_71001beee4(self->bar->field_0x130, true);
    fn_71001494e4(self->bar, false);
}
