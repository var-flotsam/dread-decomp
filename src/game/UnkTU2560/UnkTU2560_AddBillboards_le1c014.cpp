// Unit 2560 (the billboard manager): makes a set of billboards that share one picture: a node in the map of sets with
// its elements and what they draw, the render item from a pool or loaded from `path`, and each element's colour, varied
// at random. Returns the set's id, -1 when nothing was made.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkResKey.h"
#include "base/color/CColor4F.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkBBElement_b218.h"
#include "game/UnkBillboardItem_l72fe60.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU243.h"
#include "game/UnkTU272.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;

extern "C" int rand();

struct UnkDropTarget_ovb0208;
struct UnkDropRequest2_ovb0208;
struct UnkUnit2560_b65a6;
struct UnkBillboardFlags;
struct UnkBillboardObject_ovb0113;
struct UnkWidgetArg;
using UnkBillboardSet_ovb0113 = base::global::CRntDictionary<u64, u64>;

UnkBillboardObject_ovb0113* fn_7100729eac(UnkBillboardSet_ovb0113* set, const UnkResKey* key,
                                          UnkBillboardObject_ovb0113** out, UnkWidgetArg* arg);
bool fn_7100e1d234(UnkUnit2560_b65a6* self, void* a, void* b);
bool fn_7100e1d24c(UnkUnit2560_b65a6* self, void* a, void* b);

extern u8 g_unk_7101aa9cc0 __attribute__((visibility("hidden")));  // The last set's draw order, 1 to 127.

// The render data of a set (its settings are at +0x128 of the render item).
struct UnkSettings_le1c014 {
    u8 pad_0x0[0x1c8];
    u32 draw_order;  // 0x1c8
    u8 pad_0x1cc[0x1dc - 0x1cc];
    u32 capacity;  // 0x1dc
    u8 pad_0x1e0[0x284 - 0x1e0];
    f32 cell_width;   // 0x284
    f32 cell_height;  // 0x288
    u8 pad_0x28c[0x2f4 - 0x28c];
    u32 field_0x2f4;
    u8 pad_0x2f8[0x372 - 0x2f8];
    bool field_0x372;
};

static inline UnkSettings_le1c014* Settings(UnkBillboardItem_l72fe60* item) {
    return reinterpret_cast<UnkSettings_le1c014*>(item->settings);
}
// The toggle's last flag (+0x113) tells that the settings changed.
static inline void MarkDirty(UnkBillboardItem_l72fe60* item) { item->toggle[0xfb] = true; }
// The picture's grid of cells.
static inline void SetGrid(UnkBillboardItem_l72fe60* item, u32 columns, u32 rows) {
    UnkSettings_le1c014* s = Settings(item);
    s->cell_width = 1.0f / (f32)columns;
    s->cell_height = 1.0f / (f32)rows;
    MarkDirty(item);
}
static inline void SetCapacity(UnkBillboardItem_l72fe60* item, u32 a, u32 capacity) {
    Settings(item)->field_0x2f4 = a;
    char* raw = reinterpret_cast<char*>(Settings(item));
    MarkDirty(item);
    fn_71001b7550(raw, capacity);
}
static inline void SetMode(UnkBillboardItem_l72fe60* item, u32 mode) {
    fn_71001b7584(reinterpret_cast<char*>(Settings(item)), mode);
}
static inline void SetVisible(UnkBillboardItem_l72fe60* item, bool visible) {
    fn_71001b7100(reinterpret_cast<UnkBillboardFlags*>(Settings(item)), visible);
}
static inline void SetDrawOrder(UnkBillboardItem_l72fe60* item, u8 order) { Settings(item)->draw_order = order; }
static inline void SetField372(UnkBillboardItem_l72fe60* item, bool value) {
    Settings(item)->field_0x372 = value;
    MarkDirty(item);
}

struct UnkFadeElement_l744c80;
void fn_7100744c80(UnkFadeElement_l744c80* self);  // builds a set's element

// What one billboard draws.
struct UnkRender_le1c014 {
    f32 pos[3];
    CColor4F color;  // 0xc
    u8 pad_0x1c[4];
    u32 cell;  // 0x20
    u8 layer;  // 0x24

    UnkRender_le1c014() : pos{0.0f, 0.0f, 0.0f}, color(1.0f, 1.0f, 1.0f, 1.0f), cell(0), layer(0) {}

    void Reset(const CColor4F& c) {
        pos[0] = 0.0f;
        pos[1] = 0.0f;
        pos[2] = 0.0f;
        cell = 0;
        color = c;
    }
};
static_assert(sizeof(UnkRender_le1c014) == 0x28, "layout");

struct UnkElementCallback_le1c014 {
    UnkUnit2560_b65a6* context;
    bool (*function)(UnkUnit2560_b65a6* context, void* a, void* b);
};

// One billboard of a set.
struct UnkElement_le1c014 {
    u8 pad_0x0[0x18];
    UnkRender_le1c014* render;  // 0x18
    u32 index;                  // 0x20
    u8 pad_0x24[0xdc - 0x24];
    u32 columns;  // 0xdc
    u32 rows;     // 0xe0
    u8 pad_0xe4[4];
    UnkElementCallback_le1c014 first;   // 0xe8
    UnkElementCallback_le1c014 second;  // 0xf8
    CColor4F base_color;                // 0x108
    CColor4F color;                     // 0x118
    u8 pad_0x128[4];
    f32 blend_remaining;  // 0x12c
    u8 pad_0x130[0x60];

    UnkElement_le1c014() { fn_7100744c80(reinterpret_cast<UnkFadeElement_l744c80*>(this)); }
    ~UnkElement_le1c014() { reinterpret_cast<UnkBBElement_b218*>(this)->~UnkBBElement_b218(); }

    void SetGrid(u32 c, u32 r) {
        columns = c;
        rows = r;
    }
    void SetColor(const CColor4F& c) {
        base_color = c;
        color = c;
        blend_remaining = 0.0f;
    }
};
static_assert(__builtin_offsetof(UnkElement_le1c014, blend_remaining) == 0x12c, "layout");
static_assert(sizeof(UnkElement_le1c014) == 0x190, "layout");

struct UnkSet_le1c014 {
    s32 id;
    u32 count;
    UnkElement_le1c014* elements;
    UnkBillboardItem_l72fe60* item;
    UnkRender_le1c014* renders;
    bool enabled;
    UnkBillboardComponent_l72fe60* pool;  // where the item goes back to
    void* first_context;  // the callbacks its elements' own ones pass on to
    void* first_function;
    void* second_context;
    void* second_function;
};
static_assert(sizeof(UnkSet_le1c014) == 0x50, "layout");

struct UnkManager_le1c014 {
    using Map = base::global::CRntDictionary<u32, UnkSet_le1c014>;

    Map sets;     // 0x0
    u32 next_id;  // 0x48

    Map::TNode* FindSet(const u32& id) {
        if (sets.buckets.count == 0)
            return nullptr;
        u32 index = id % sets.buckets.capacity;
        Map::TNode** bucket = sets.buckets.data + index;
        if (!bucket)
            return nullptr;
        for (Map::TNode* node = *bucket; node; node = node->bucket_next)
            if (node->key == id)
                return node;
        return nullptr;
    }
};
static_assert(__builtin_offsetof(UnkManager_le1c014, next_id) == 0x48, "layout");

struct UnkRequest_le1c014 {
    u32 count;
    u32 columns;
    u32 rows;
    CColor4F color;          // 0xc
    f32 variation;           // 0x1c: of the colour's brightness
    f32 color_variation[4];  // 0x20: of each component
    u32 mode;                // 0x30
    u32 field_0x34;
    CFilePathStrId path;  // 0x38
    bool field_0x40;
    bool field_0x41;
    bool enabled;       // 0x42
    bool set_mode;      // 0x43
    bool set_visible;   // 0x44
    UnkBillboardComponent_l72fe60* pool;  // 0x48
};
static_assert(sizeof(UnkRequest_le1c014) == 0x50, "layout");

static inline f32 RandUnit() {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
}

static inline f32 RandRange(f32 lo, f32 hi) {
    f32 r = RandUnit();
    return lo + (hi - lo) * r;
}

static inline f32 Clamp01(f32 v) {
    return v <= 0.0f ? 0.0f : v >= 1.0f ? 1.0f : v;
}

// Whether a path's text contains `text`, counting the read; never for the empty path.
static inline bool Contains(const CFilePathStrId& path, const char* text) {
    ++path.data->reads;
    if (path.data == &g_file_path_pool->empty) {
        // Keeps the empty path's case a branch of its own.
        asm volatile("" : : : "memory");
        return false;
    }
    return CRntString_Contains(&path.data->String(), text);
}

static inline u8 NextDrawOrder() {
    if (g_unk_7101aa9cc0 == 0x7f)
        g_unk_7101aa9cc0 = 0;
    return ++g_unk_7101aa9cc0;
}

// CLEANUP(steering): barrier: keeps the empty path's case, which picks the texture type, a branch of its own
int fn_7100e1c014(void* manager, UnkDropTarget_ovb0208* target, UnkDropRequest2_ovb0208* drop_request) {
    auto* self = static_cast<UnkManager_le1c014*>(manager);
    const CFilePathStrId& path = *reinterpret_cast<const CFilePathStrId*>(target);
    const UnkRequest_le1c014* request = reinterpret_cast<const UnkRequest_le1c014*>(drop_request);
    if (request->count == 0 || path.data == &g_file_path_pool->empty || request->columns == 0 || request->rows == 0)
        return -1;

    {
        UnkSet_le1c014 empty;
        empty.id = -1;
        empty.count = 0;
        empty.elements = nullptr;
        empty.item = nullptr;
        empty.renders = nullptr;
        empty.enabled = true;
        empty.pool = nullptr;
        empty.first_context = nullptr;
        empty.first_function = nullptr;
        empty.second_context = nullptr;
        empty.second_function = nullptr;
        self->sets.Insert(self->next_id, empty);
    }
    UnkSet_le1c014& set = self->FindSet(self->next_id)->value;
    set.id = self->next_id++;
    set.count = request->count;
    set.enabled = request->enabled;

    u32 count = request->count;
    u64* block = static_cast<u64*>(AllocateArray((u64)count * sizeof(UnkElement_le1c014) + 8, 5));
    *block = count;
    set.elements = new (block + 1) UnkElement_le1c014[count];
    count = request->count;
    set.renders = new (AllocateArray((u64)count * sizeof(UnkRender_le1c014), 5)) UnkRender_le1c014[count];

    if (request->pool) {
        set.item = fn_710072fe60(request->pool, request->count, &path);
        if (set.item)
            set.pool = request->pool;
    }
    if (!set.item) {
        // Loads the picture into a new render item on layer 0.
        UnkBillboardObject_ovb0113* object;
        // A ".bsmat" path names a material, any other a texture.
        UnkResKey key((Contains(path, ".bsmat") ? g_unk_716e453f78 : g_unk_716e4540f8).name, path);
        UnkResKey found = fn_71000ea448(g_unk_7101d472f8, &key, nullptr);
        if (found.type.data == &g_string_pool->empty || found.path.data == &g_file_path_pool->empty)
            return -1;
        UnkRenderManager* renderer = g_unk_7101d47300;
        object = nullptr;
        fn_7100729eac(reinterpret_cast<UnkBillboardSet_ovb0113*>(renderer->field_0x218), &found, &object,
                      reinterpret_cast<UnkWidgetArg*>(&g_empty_str_id));
        fn_7100219ae0(renderer, reinterpret_cast<UnkSceneNode*>(object), 0);
        set.item = reinterpret_cast<UnkBillboardItem_l72fe60*>(object);
    }

    if (Settings(set.item)->capacity == 0) {
        SetGrid(set.item, request->columns, request->rows);
        SetCapacity(set.item, request->field_0x34, request->count);
    }
    if (request->set_mode)
        SetMode(set.item, request->mode);
    if (request->set_visible)
        SetVisible(set.item, request->field_0x40);
    SetField372(set.item, request->field_0x41);
    fn_71001f3224(set.item->toggle, false);
    u8 order = NextDrawOrder();
    SetDrawOrder(set.item, order);

    CColor4F color(1.0f, 1.0f, 1.0f, 1.0f);
    for (u64 i = 0; i < request->count; ++i) {
        UnkElement_le1c014& element = set.elements[i];
        element.index = i;
        element.SetGrid(request->columns, request->rows);
        fn_7100030938(&color, 0, request->color.r, request->color.g, request->color.b, request->color.a);
        f32 variation = request->variation;
        if (variation > 0.0f) {
            f32 change = RandRange(-variation, variation);
            color.r += change;
            color.g += change;
            color.b += change;
        }
        variation = request->color_variation[0];
        if (variation > 0.0f)
            color.r += RandRange(-variation, variation);
        variation = request->color_variation[1];
        if (variation > 0.0f)
            color.g += RandRange(-variation, variation);
        variation = request->color_variation[2];
        if (variation > 0.0f)
            color.b += RandRange(-variation, variation);
        variation = request->color_variation[3];
        if (variation > 0.0f)
            color.a += RandRange(-variation, variation);
        color.r = Clamp01(color.r);
        color.g = Clamp01(color.g);
        color.b = Clamp01(color.b);
        color.a = Clamp01(color.a);
        element.SetColor(color);

        UnkRender_le1c014* render = &set.renders[i];
        render->Reset(request->color);
        set.elements[i].render = render;
    }

    UnkUnit2560_b65a6* context = reinterpret_cast<UnkUnit2560_b65a6*>(&set);
    for (u64 i = 0; i < set.count; ++i) {
        set.elements[i].first = {context, fn_7100e1d234};
        set.elements[i].second = {context, fn_7100e1d24c};
    }
    return set.id;
}
