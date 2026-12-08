// Unit 248 (tools/tu_map.py): drops the holder's pooled model, then, given an owner, creates a new one in the
// scene registry's pool, reads its flags and steps from the model's keys and fits the holder's sphere around
// the model's items. Names and layouts are placeholders.
#include <math.h>

#include <new>

#include "base/global/CRntDictionary.h"
#include "game/UnkSphere.h"
#include "game/UnkTU204.h"
#include "game/UnkTU218.h"
#include "game/UnkTU225.h"
#include "game/UnkTU226.h"
#include "types.h"

struct UnkRangeOwner;

// The definition of fn_710019190c is generated (src/lifted/); its declaration is copied from there.
u64 fn_710019190c(char* p0, char* p1);
void fn_7100192f6c(char* model, f32 step, bool flag);
void fn_7100192994(void* p);
void fn_7100216b00(UnkRangeOwner* self, const f32* p, f32 margin);

extern char g_unk_716e5547b8[] __attribute__((visibility("hidden")));
extern char g_unk_716e5547c0[] __attribute__((visibility("hidden")));
extern char g_unk_716e5547c8[] __attribute__((visibility("hidden")));
extern char g_unk_716e5547d0[] __attribute__((visibility("hidden")));

struct UnkPool_l1bc38c {
    u64 field_0x0;
    base::global::CRntDictionary<u64, u64> objects;  // 0x8: each object its own value
};

struct UnkModelItem_l1bc38c {
    u8 pad_0x0[0x28];
    f32 x;  // 0x28
    u8 pad_0x2c[0xc];
    f32 y;  // 0x38
    u8 pad_0x3c[0xc];
    f32 z;  // 0x48
    u8 pad_0x4c[0x1c];
    f32 extent[3];  // 0x68
};

struct UnkModel_l1bc38c {
    u8 pad_0x0[0x2c];
    u32 item_count;  // 0x2c
    u8 pad_0x30[0x48];
    UnkModelItem_l1bc38c** items;  // 0x78
    f32 step;  // 0x80
};

struct UnkRatio_l1bc38c {
    f32 num;
    f32 den;
};

struct UnkModelHolder_l1bc38c {
    u8 pad_0x0[0x20];
    UnkSphere sphere;  // 0x20
    u8 pad_0x70[0x8];
    UnkModel_l1bc38c* model;  // 0x78
    bool positive;  // 0x80
    bool non_positive;  // 0x81
};
static_assert(__builtin_offsetof(UnkModelHolder_l1bc38c, model) == 0x78, "layout");

void fn_71001bc38c(UnkModelHolder_l1bc38c* self, void* owner) {
    if (self->model) {
        fn_710019e100(static_cast<UnkKeyOwner*>(g_unk_716e34c2e0), reinterpret_cast<u64>(self->model));
        self->model = nullptr;
    }
    if (!owner)
        return;

    auto* pool = static_cast<UnkPool_l1bc38c*>(g_unk_716e34c2e0);
    void* obj = AllocateObject(0x260, 0x1a);
    fn_7100192994(obj);
    if (obj) {
        fn_710019e95c(obj, owner);
        pool->objects.InsertChecked(reinterpret_cast<u64>(obj), reinterpret_cast<u64>(obj));
    }
    self->model = static_cast<UnkModel_l1bc38c*>(obj);

    if (f32* value = reinterpret_cast<f32*>(fn_710019190c(static_cast<char*>(obj), g_unk_716e5547c8)))
        self->positive = *value > 0.0f;
    if (f32* value = reinterpret_cast<f32*>(fn_710019190c(reinterpret_cast<char*>(self->model), g_unk_716e5547d0)))
        self->non_positive = *value <= 0.0f;
    if (auto* ratio =
            reinterpret_cast<UnkRatio_l1bc38c*>(fn_710019190c(reinterpret_cast<char*>(self->model), g_unk_716e5547c0))) {
        for (u32 steps = (u32)(ratio->num / ratio->den); steps != 0; --steps)
            fn_7100192f6c(reinterpret_cast<char*>(self->model), self->model->step, true);
    }

    u32 count = self->model->item_count;
    for (u64 i = 0; i != count; ++i) {
        if (UnkModelItem_l1bc38c* item = self->model->items[i]) {
            base::math::Vector3 position(item->x, item->y, item->z);
            f32 radius = sqrtf(item->extent[0] * item->extent[0] + item->extent[1] * item->extent[1] +
                               item->extent[2] * item->extent[2]);
            if (i == 0) {
                fn_7100216978(&self->sphere, &position);
                fn_710021693c(&self->sphere, radius);
            } else {
                fn_7100216b00(reinterpret_cast<UnkRangeOwner*>(&self->sphere), &position.x, radius);
            }
        }
    }

    if (f32* radius = reinterpret_cast<f32*>(fn_710019190c(reinterpret_cast<char*>(self->model), g_unk_716e5547b8)))
        fn_710021693c(&self->sphere, *radius);
}
