// Unit 281 ("base::reflection"): applies a request to the view of a rectangle owner: rescales the selected
// entry's target when the request's aspect has changed, then hands the view the entry's rectangle (or the
// owner's fallback) and the innermost parent. Names and layouts are placeholders.
#include "base/reflection/UnkRectEntries_ovb0061.h"
#include "types.h"

struct UnkSceneItem;
struct UnkSceneEntry;
struct UnkXformTarget;
struct UnkApplyRecord_ovb0108;
struct UnkApplyObject_ovb0108;
struct UnkApplyVec_ovb0108;

void fn_71001ba374(UnkXformTarget* target, f32 value);
char* fn_71001ee904(char* p0, char* p1);
void fn_71001ef898(UnkApplyRecord_ovb0108* self, UnkApplyObject_ovb0108* obj, void* a, void* b, bool c, bool d,
                   const UnkApplyVec_ovb0108* v, f32 t);
UnkRectEntry_ovb0061* fn_71002002c0(UnkRectEntries_ovb0061* self, u32 index);

// What an entry's owner scales.
struct UnkScaled_l20017c {
    u8 pad_0x0[0x94];
    f32 base_scale;  // 0x94
    f32 scale;       // 0x98
    u8 pad_0x9c[0x4];
    u32 width;   // 0xa0
    u32 height;  // 0xa4
};

struct UnkEntryOwner_l20017c {
    u8 pad_0x0[0x108];
    UnkScaled_l20017c* scaled;  // 0x108
};

struct UnkRequest_l20017c {
    u32 field_0x0;
    u32 index;  // 0x4
    u8 pad_0x8[0xc];
    u32 width;   // 0x14
    u32 height;  // 0x18
};

struct UnkRectOwner_l20017c {
    u8 pad_0x0[0x8];
    UnkRectEntries_ovb0061 entries;  // 0x8
    UnkRect_ovb0061 fallback;        // 0x30
    u8 pad_0x40[0x8];
    UnkApplyObject_ovb0108* parents[8];  // 0x48
    u32 parent_count;                    // 0x88
    u8 pad_0x8c[0x14];
    UnkApplyRecord_ovb0108* view;  // 0xa0
    u8 pad_0xa8[0x30];
    f32 offset[3];  // 0xd8
    f32 factor;     // 0xe4
    u8 pad_0xe8[0x59];
    bool active;  // 0x141
    u8 pad_0x142;
    bool flag_0x143;
    bool flag_0x144;

    UnkApplyObject_ovb0108* Top() const { return parent_count ? parents[parent_count - 1] : nullptr; }
};
static_assert(__builtin_offsetof(UnkRectOwner_l20017c, view) == 0xa0, "view");
static_assert(__builtin_offsetof(UnkRectOwner_l20017c, active) == 0x141, "active");

static inline bool HasZeroRect(const UnkRectEntry_ovb0061* e) {
    return e->value.rect.w == 0 && e->value.rect.h == 0 && e->value.rect.x == 0 && e->value.rect.y == 0;
}

// Whether b is within eps of a.
static inline bool Near(f32 a, f32 b, f32 eps) {
    return a - eps <= b && b <= a + eps;
}

void fn_710020017c(UnkSceneItem* item, const UnkSceneEntry* entry) {
    UnkRectOwner_l20017c* self = reinterpret_cast<UnkRectOwner_l20017c*>(item);
    const UnkRequest_l20017c* request = reinterpret_cast<const UnkRequest_l20017c*>(entry);
    if (!self->view || !self->active)
        return;
    if (!(request->index < self->entries.count))
        return;
    UnkRectEntry_ovb0061* rect_entry = fn_71002002c0(&self->entries, request->index);
    if (!rect_entry->selected)
        return;

    f32 aspect = (f32)request->width / (f32)request->height;
    UnkScaled_l20017c* scaled = static_cast<UnkEntryOwner_l20017c*>(rect_entry->owner)->scaled;
    f32 scale = scaled->base_scale / aspect;
    if (!Near(scaled->scale, scale, 0.1f)) {
        scaled->scale = scale;
        u32 width = request->width;
        u32 height = request->height;
        scaled->width = width;
        scaled->height = height;
        fn_71001ba374(reinterpret_cast<UnkXformTarget*>(scaled), 0.0f);
    }
    fn_71001ee904(reinterpret_cast<char*>(self->view), static_cast<char*>(rect_entry->owner));

    fn_71001ef898(self->view, self->Top(), const_cast<UnkRequest_l20017c*>(request),
                  (void*)(HasZeroRect(rect_entry) ? &self->fallback : &rect_entry->value.rect),
                  self->flag_0x143, self->flag_0x144, reinterpret_cast<const UnkApplyVec_ovb0108*>(self->offset),
                  self->factor);
}
