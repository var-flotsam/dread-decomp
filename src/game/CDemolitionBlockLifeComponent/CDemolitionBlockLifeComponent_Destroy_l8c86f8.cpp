// CDemolitionBlockLifeComponent unit: on a kind-1 event not sent by one class, shows the model's "_DEBRIS"
// parts and hides the others (but "Root"); with no debris shown and no object found, takes the entity out;
// then calls the component's vf_0x1f0 and starts three blends.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CCoreXAIComponent.h"
#include "game/CDropComponent.h"
#include "game/CInputComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU253.h"
#include "game/UnkTU341.h"
#include "game/UnkTU883.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkPowerBombPartList_ovb0127;
struct UnkPowerBombPart_ovb0127;
struct UnkHitInfo_A5_b63;
struct UnkActor;
struct UnkWeakTarget;
struct UnkFlagTarget;
struct UnkEntityState;
struct UnkStruct_7100233684;

struct UnkDemolitionPart_l8c86f8 {
    StringPoolEntry* name;
};

struct UnkDemolitionResource_l8c86f8;

static inline u32 PartCount(UnkDemolitionResource_l8c86f8* resource) {
    return fn_71001c1440(reinterpret_cast<UnkPowerBombPartList_ovb0127*>(resource));
}
static inline UnkDemolitionPart_l8c86f8* PartAt(UnkDemolitionResource_l8c86f8* resource, u32 index) {
    return reinterpret_cast<UnkDemolitionPart_l8c86f8*>(
        fn_71001c1450(reinterpret_cast<UnkPowerBombPartList_ovb0127*>(resource), index));
}

struct UnkDemolitionModelData_l8c86f8 {
    u8 pad_0x0[0x138];
    UnkDemolitionResource_l8c86f8* resource;  // 0x138
};

struct UnkDemolitionModel_l8c86f8 {
    u8 pad_0x0[0x50];
    UnkDemolitionModelData_l8c86f8* data;  // 0x50
};

struct UnkDemolitionOwner_l8c86f8;

static inline UnkDemolitionModel_l8c86f8* ModelOf(UnkDemolitionOwner_l8c86f8* owner) {
    return reinterpret_cast<UnkDemolitionModel_l8c86f8*>(
        fn_7100233684(reinterpret_cast<UnkStruct_7100233684*>(owner)));
}

// Whether the name contains `str` (an empty name doesn't); reading it counts a use of the string.
static inline bool NameHas(StringPoolEntry* const& name, const char* str) {
    ++name->reads;
    if (name == &g_string_pool->empty)
        return false;
    return CRntString_Contains(&name->String(), str);
}

struct UnkDemolitionClass_l8c86f8 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

struct UnkDemolitionSenderType_l8c86f8 {
    u8 pad_0x0[0x38];
    UnkDemolitionClass_l8c86f8* cls;  // 0x38
};

struct UnkDemolitionSender_l8c86f8 {
    u8 pad_0x0[0x10];
    UnkDemolitionSenderType_l8c86f8* type;  // 0x10
};

struct UnkDemolitionEvent_l8c86f8 {
    s32 kind;                             // 0x0
    UnkDemolitionSender_l8c86f8* sender;  // 0x8
};

struct UnkDemolitionBlockLife_l8c86f8 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkDemolitionOwner_l8c86f8* owner;  // 0x30
    u8 pad_0x38[0x298 - 0x38];
    u8 blend_a[0x18];  // 0x298
    u8 blend_b[0x18];  // 0x2b0
    u8 blend_c[0x18];  // 0x2c8
    u8 pad_0x2e0[0x350 - 0x2e0];
    UnkHitInfo_A5_b63* hit_info;  // 0x350
    u8 pad_0x358[0x3e8 - 0x358];
    u8 targets[0x8];  // 0x3e8

    void vf_0x1f0() { reinterpret_cast<void (*)(UnkDemolitionBlockLife_l8c86f8*)>(vtable[0x1f0 / 8])(this); }
};

static const u64 kIgnoredSenderClass = 0x2b5ea1fd8a588e4a;

void fn_71008c86f8(UnkDemolitionBlockLife_l8c86f8* self, UnkDemolitionEvent_l8c86f8* event) {
    if (event->sender->type->cls->id == kIgnoredSenderClass || event->kind != 1)
        return;

    bool debris_shown = false;
    if (UnkDemolitionModel_l8c86f8* model = ModelOf(self->owner)) {
        if (UnkDemolitionModelData_l8c86f8* data = model->data) {
            for (u32 i = 0; i < PartCount(data->resource); ++i) {
                UnkDemolitionPart_l8c86f8* part = PartAt(data->resource, i);
                if (NameHas(part->name, "_DEBRIS")) {
                    u64 key = part->name->Key();
                    fn_7101172764(reinterpret_cast<UnkFlagTarget*>(model), reinterpret_cast<const char*>(&key));
                    debris_shown = true;
                } else if (!NameHas(part->name, "Root")) {
                    u64 key = part->name->Key();
                    fn_7101172780(reinterpret_cast<UnkFlagTarget*>(model), reinterpret_cast<const char*>(&key));
                }
            }
        }
    }
    // The entity stays while its debris shows or its object is still found.
    bool keep = debris_shown;
    if (fn_71005c1008(reinterpret_cast<u64>(self->owner)))
        keep = true;
    if (!keep) {
        fn_7100232864(reinterpret_cast<UnkEntityState*>(self->owner), false);
        if (char* ai = fn_71004dad10(reinterpret_cast<UnkActor*>(self->owner))) {
            if (self->hit_info) {
                fn_71007c1ce0(ai, self->hit_info);
                self->hit_info = nullptr;
            }
        }
        fn_7100874460(self->targets, reinterpret_cast<UnkWeakTarget**>(&self->owner));
    }
    self->vf_0x1f0();
    fn_7100d7c548(reinterpret_cast<UnkActor*>(self->owner), reinterpret_cast<UnkStrIdPathPair*>(self->blend_a), 0.2f,
                  0.0f);
    fn_7100d7c548(reinterpret_cast<UnkActor*>(self->owner), reinterpret_cast<UnkStrIdPathPair*>(self->blend_b), 0.2f,
                  0.0f);
    fn_7100d7c548(reinterpret_cast<UnkActor*>(self->owner), reinterpret_cast<UnkStrIdPathPair*>(self->blend_c), 0.2f,
                  0.0f);
}
