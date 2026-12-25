// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2548.h"
#include "game/UnkGrappleAnswer_b50.h"

struct UnkLightingComponent_8e8108;
struct UnkLightingComponent_ovb0061;
void fn_71008e8108(UnkLightingComponent_8e8108* self, const u64* id, f32 value);
void fn_71008e8188(UnkLightingComponent_ovb0061* self, const u64* id, void* a, void* b);
extern const u64 g_unk_7101aa9958 __attribute__((visibility("hidden")));
extern const u64 g_unk_7101aa9960 __attribute__((visibility("hidden")));
extern const u64 g_unk_7101aa9968 __attribute__((visibility("hidden")));
extern const u64 g_unk_7101aa9970 __attribute__((visibility("hidden")));
extern const u64 g_unk_7101aa9978 __attribute__((visibility("hidden")));
extern const u64 g_unk_7101aa9980 __attribute__((visibility("hidden")));

struct UnkTypeInfo_7100dddaa0 {
    u8 pad_0x0[0x30];
    u64 field_0x30;  // 0x30
};

struct UnkObject_7100dddaa0 {
    UnkTypeInfo_7100dddaa0* field_0x0;  // 0x0
};

struct UnkOwner_7100dddaa0 {
    u8 pad_0x0[0x228];
    void* field_0x228;  // 0x228
};

struct UnkHolder_7100dddaa0 {
    void* field_0x0;                  // 0x0
    u64 field_0x8;                    // 0x8
    UnkObject_7100dddaa0* field_0x10; // 0x10
    UnkOwner_7100dddaa0* field_0x18;  // 0x18
};

struct UnkVector_7100dddaa0 {
    void* field_0x0;  // 0x0
    u32 field_0x8;    // 0x8
};

struct Unk3_7100dddaa0 {
    u8 pad_0x0[0x150];
    UnkVector_7100dddaa0 field_0x150;  // 0x150
};

// The holder if its object is of the wanted type, else null.
static inline UnkHolder_7100dddaa0* HolderOfType(UnkHolder_7100dddaa0* h) {
    if (h->field_0x10->field_0x0->field_0x30 == 0x4235e4675ed2af18)
        return h;
    return nullptr;
}

// Finds the first holder of the wanted type; when its owner has a target, passes each of two pairs of
// values the target answers to the owner's component under that pair's id, with 1000.
void fn_7100dddaa0(Unk3_7100dddaa0* self) {
    UnkHolder_7100dddaa0* found = nullptr;
    for (u32 i = 0; i < self->field_0x150.field_0x8 && found == nullptr; ++i)
        found = HolderOfType(reinterpret_cast<UnkHolder_7100dddaa0*>(fn_7100dddc28(&self->field_0x150, i)));
    if (found == nullptr)
        return;
    UnkOwner_7100dddaa0* owner = found->field_0x18;
    void* target = owner->field_0x228;
    if (target == nullptr)
        return;
    {
        UnkGrappleAnswer_b50 a;
        UnkGrappleAnswer_b50 b;
        if (fn_710117364c(target, &g_unk_7101aa9958, &a) && fn_710117364c(target, &g_unk_7101aa9960, &b)) {
            UnkUnit2186Object* obj = fn_71008d5d2c(owner);
            if (obj) {
                fn_71008e8188(reinterpret_cast<UnkLightingComponent_ovb0061*>(obj), &g_unk_7101aa9968, &a, &b);
                fn_71008e8108(reinterpret_cast<UnkLightingComponent_8e8108*>(obj), &g_unk_7101aa9968, 1000.0f);
            }
        }
    }
    {
        UnkGrappleAnswer_b50 a;
        UnkGrappleAnswer_b50 b;
        if (fn_710117364c(target, &g_unk_7101aa9970, &a) && fn_710117364c(target, &g_unk_7101aa9978, &b)) {
            UnkUnit2186Object* obj = fn_71008d5d2c(owner);
            if (obj) {
                fn_71008e8188(reinterpret_cast<UnkLightingComponent_ovb0061*>(obj), &g_unk_7101aa9980, &a, &b);
                fn_71008e8108(reinterpret_cast<UnkLightingComponent_8e8108*>(obj), &g_unk_7101aa9980, 1000.0f);
            }
        }
    }
}
