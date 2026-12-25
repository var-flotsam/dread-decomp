// UnkTU2566 (the minimap's unit): fills an icon's draw record from the icon (breakable-tile icons are
// skipped): its entry, rectangle and colour, the rectangle scaled about its centre and, for icons that
// float, the record moved above the icon along the definition's direction.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "game/UnkMinimapIconKinds.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;


inline CVector2D operator+(const CVector2D& a, const CVector2D& b) { return {a.x + b.x, a.y + b.y}; }
inline CVector2D operator-(const CVector2D& a, const CVector2D& b) { return {a.x - b.x, a.y - b.y}; }
inline CVector2D operator*(const CVector2D& v, f32 factor) { return {v.x * factor, v.y * factor}; }

struct UnkIconRect_le9dc0c {
    CVector2D min;
    CVector2D max;

    UnkIconRect_le9dc0c& operator=(const UnkIconRect_le9dc0c& other) {
        min.x = other.min.x;
        min.y = other.min.y;
        max.x = other.max.x;
        max.y = other.max.y;
        return *this;
    }

    f32 Height() const { return max.y - min.y; }

    // Scales the rectangle about its centre.
    void Scale(f32 scale) {
        const CVector2D center = (min + max) * 0.5f;
        const CVector2D from = (min - center) * scale;
        const CVector2D to = (max - center) * scale;
        min.x = center.x + from.x;
        min.y = center.y + from.y;
        max.x = center.x + to.x;
        max.y = center.y + to.y;
    }
};

struct UnkIconColor_le9dc0c {
    f32 r, g, b;

    UnkIconColor_le9dc0c& operator=(const UnkIconColor_le9dc0c& other) {
        r = other.r;
        g = other.g;
        b = other.b;
        return *this;
    }
};

struct UnkMinimapTunable_le9dc0c : UnkTunable {
    u8 pad_0x8[0x88];
    UnkIconColor_le9dc0c color;              // 0x90
    UnkIconColor_le9dc0c highlighted_color;  // 0x9c
};
static_assert(__builtin_offsetof(UnkMinimapTunable_le9dc0c, highlighted_color) == 0x9c, "UnkMinimapTunable_le9dc0c layout");

struct UnkIconDef_le9dc0c {
    CStrId kind;  // 0x0
    u8 pad_0x8[0xa0];
    CVector2D direction;  // 0xa8
    bool scaled_by_layers;  // 0xb0
};
static_assert(__builtin_offsetof(UnkIconDef_le9dc0c, scaled_by_layers) == 0xb0, "UnkIconDef_le9dc0c layout");

struct UnkIconLayer_le9dc0c {
    u8 pad_0x0[0x50];
    f32 scale_a;  // 0x50
    f32 scale_b;  // 0x54
    u8 pad_0x58[0x80];
};
static_assert(sizeof(UnkIconLayer_le9dc0c) == 0xd8, "UnkIconLayer_le9dc0c layout");

// Up to three layers in raw storage, the count first (a fixed-capacity vector).
struct UnkIconLayers_le9dc0c {
    u32 count;
    alignas(4) u8 storage[3 * sizeof(UnkIconLayer_le9dc0c)];

    const UnkIconLayer_le9dc0c* begin() const { return reinterpret_cast<const UnkIconLayer_le9dc0c*>(storage); }
    const UnkIconLayer_le9dc0c* end() const { return begin() + count; }

    // `scale` times the larger scale of each layer.
    f32 Scaled(f32 scale) const {
        for (const UnkIconLayer_le9dc0c& layer : *this)
            scale *= layer.scale_a > layer.scale_b ? layer.scale_a : layer.scale_b;
        return scale;
    }
};

struct UnkIcon_le9dc0c {
    UnkIconDef_le9dc0c* def;  // 0x0
    CVector2D position;  // 0x8
    UnkIconRect_le9dc0c rect;  // 0x10
    u8 pad_0x20[0x10];
    f32 scale;  // 0x30
    u8 pad_0x34;
    bool flipped;  // 0x35
    u8 pad_0x36[0x2b6];
    UnkIconLayers_le9dc0c layers;  // 0x2ec
};
static_assert(__builtin_offsetof(UnkIcon_le9dc0c, layers) == 0x2ec, "UnkIcon_le9dc0c layout");

struct UnkIconEntry_le9dc0c {
    u8 pad_0x0[0xc8];
};

struct UnkIconEntryMap_le9dc0c {
    u8 pad_0x0[0xa8];
    UnkIconEntry_le9dc0c* values;  // 0xa8
    CStrId* keys;  // 0xb0
    u32 count;  // 0xb8

    // The value under `key`, or &values[count].
    UnkIconEntry_le9dc0c* Find(const CStrId& key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i].data == key.data)
                return &values[i];
        return &values[count];
    }
};

struct UnkMinimapOwner_le9dc0c {
    u8 pad_0x0[0x60];
    UnkIconEntryMap_le9dc0c* entries;  // 0x60
};

// Whether `at` and `to` differ by more than the tolerance.
inline bool Differs_le9dc0c(f32 at, f32 to) {
    const f32 tolerance = g_unk_7101647774;
    return at - tolerance > to || at + tolerance < to;
}

struct UnkIconDraw_le9dc0c {
    UnkIconEntry_le9dc0c* entry;  // 0x0
    CVector2D position;  // 0x8
    UnkIconRect_le9dc0c rect;  // 0x10
    UnkIconColor_le9dc0c color;  // 0x20
    u8 pad_0x2c[0xc];
    UnkIconDef_le9dc0c* def;  // 0x38

    // Moves the record to `to`, rectangle and all, unless it is already there.
    void MoveTo(const CVector2D& to) {
        if (Differs_le9dc0c(position.x, to.x) || Differs_le9dc0c(position.y, to.y)) {
            const CVector2D by = to - position;
            rect.min.x = by.x + rect.min.x;
            rect.min.y = by.y + rect.min.y;
            rect.max.x = by.x + rect.max.x;
            rect.max.y = by.y + rect.max.y;
            position = to;
        }
    }
};

inline bool IsTileKind_le9dc0c(const CStrId& kind) {
    return kind.data == g_unk_71727c80b0.data || kind.data == g_unk_71727c80b8.data ||
           kind.data == g_unk_71727c80c0.data || kind.data == g_unk_71727c80d0.data ||
           kind.data == g_unk_71727c80d8.data || kind.data == g_unk_71727c80e0.data ||
           kind.data == g_unk_71727c80e8.data;
}

void fn_7100e9dc0c(UnkMinimapOwner_le9dc0c* self, UnkIconDraw_le9dc0c* draw, UnkIcon_le9dc0c* icon,
                   bool highlighted) {
    if (IsTileKind_le9dc0c(icon->def->kind))
        return;

    UnkIconEntryMap_le9dc0c* map = self->entries;
    UnkIconEntry_le9dc0c* entry = map->Find(g_unk_71727c80a0);
    draw->entry = entry == &map->values[map->count] ? nullptr : entry;
    draw->def = icon->def;
    draw->rect = icon->rect;
    const UnkMinimapTunable_le9dc0c& tunable = static_cast<const UnkMinimapTunable_le9dc0c&>(g_tunable_minimap_manager);
    draw->color = highlighted ? tunable.highlighted_color : tunable.color;

    if (!icon->def->scaled_by_layers) {
        if (icon->scale > 1.0f)
            draw->rect.Scale(icon->scale);
        // Floating icons sit above (or, flipped, below) the icon, along the definition's direction.
        const CVector2D raise = {0.0f, (icon->flipped ? -250.0f : 250.0f) - draw->rect.Height() * 0.5f};
        CVector2D direction = icon->def->direction;
        if (icon->flipped)
            direction.y = -direction.y;
        const CVector2D offset = direction * 250.0f + raise;
        draw->MoveTo(offset + icon->position);
    } else {
        const f32 scale = icon->layers.Scaled(icon->scale);
        if (scale > 1.0f) {
            draw->rect.Scale(scale);
            // Grown icons are raised by half the height they gained.
            const f32 height = icon->rect.Height();
            const f32 lift = (scale - 1.0f) * (height * 0.5f);
            CVector2D to = draw->position;
            to.y -= lift;
            draw->MoveTo(to);
        }
    }
}
