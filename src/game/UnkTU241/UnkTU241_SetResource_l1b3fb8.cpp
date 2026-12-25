// Unit 241: gives the animation player its resource. The entries of the old one are freed (each object leaves the
// scene registry), then every animation of the new one gets an entry: its object, its length over the player's rate
// and its name in lower case.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <string.h>

#include <new>

#include "../../game_aca57c/UnkBufferString.h"
#include "base/core/CAsset.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU204.h"
#include "game/UnkTU225.h"
#include "game/UnkTU226.h"
#include "types.h"

using base::global::CStrId;

using UnkString100_l1b3fb8 = UnkBufferString<0x100, g_inline_string_256_allocator_vtable>;

struct UnkAnimPlayer;
struct UnkAnimResource;
struct UnkNamedEntry_71001b47b4;
UnkNamedEntry_71001b47b4** fn_71001b459c(void* entries, u32 index);

struct UnkPool_l1b3fb8 {
    u64 field_0x0;
    base::global::CRntDictionary<u64, u64> objects;  // 0x8: each object its own value
};

struct UnkAnimInfo_l1b3fb8 {
    u8 pad_0x0[0xc];
    f32 length;  // 0xc
};

struct UnkAnimObject_l1b3fb8 {
    u8 pad_0x0[0x20];
    UnkAnimInfo_l1b3fb8* info;  // 0x20
    u8 pad_0x28[0xf8 - 0x28];
};
static_assert(sizeof(UnkAnimObject_l1b3fb8) == 0xf8, "layout");

struct UnkAnimData_l1b3fb8 {
    u32 field_0x0;
    u32 count;
};

struct UnkSelector168;
struct UnkObject168_b69a1;
struct UnkListOwner_b0151;
void fn_7100151684(UnkObject168_b69a1* self);
void fn_71001515ec(UnkSelector168* self, s32 index);
u64 fn_71001aaae0(UnkListOwner_b0151* self, u32 index);  // the name's address here

static inline const char* NameOf(UnkAnimData_l1b3fb8* data, u32 index) {
    return reinterpret_cast<const char*>(fn_71001aaae0(reinterpret_cast<UnkListOwner_b0151*>(data), index));
}

struct UnkAnimEntry_l1b3fb8 {
    f32 duration;
    CStrId name;                    // 0x8
    UnkAnimObject_l1b3fb8* object;  // 0x10
};
static_assert(sizeof(UnkAnimEntry_l1b3fb8) == 0x18, "layout");

struct UnkResource_l1b3fb8 : base::core::CAsset {
    u8 pad_0x58[0x70 - 0x58];
    UnkAnimData_l1b3fb8* data;  // 0x70
};
static_assert(__builtin_offsetof(UnkResource_l1b3fb8, data) == 0x70, "layout");

struct UnkPlayer_l1b3fb8 {
    u8 pad_0x0[0x78];
    UnkResource_l1b3fb8* resource;                             // 0x78
    base::global::CRntVector<UnkAnimEntry_l1b3fb8*> entries;  // 0x80
    u32 current;                                               // 0xa8
    u8 pad_0xac[0xb8 - 0xac];
    u32 count;  // 0xb8
    u8 pad_0xbc[0xc0 - 0xbc];
    f32 rate;      // 0xc0
    f32 duration;  // 0xc4
    s32 end_time;  // 0xc8

    UnkAnimEntry_l1b3fb8* Entry(u32 index) {
        return *reinterpret_cast<UnkAnimEntry_l1b3fb8**>(fn_71001b459c(&entries, index));
    }

    void SetResource(UnkResource_l1b3fb8* other) {
        if (resource != other) {
            if (other)
                ++other->ref_count;
            if (UnkResource_l1b3fb8* old = resource) {
                if (--old->ref_count == 0)
                    fn_710001737c(old);
            }
            resource = other;
        }
    }
};
static_assert(__builtin_offsetof(UnkPlayer_l1b3fb8, end_time) == 0xc8, "layout");

// `text` in lower case.
static inline UnkString100_l1b3fb8 LowerCase(const char* text) {
    char lower[0x100];
    lower[0] = 0;
    u32 len = strlen(text);
    if (len != 0) {
        u64 i = 0;
        do {
            char c = text[i];
            if (c >= 'A' && c <= 'Z')
                c += 0x20;
            lower[i] = c;
        } while (++i < len);
        lower[len] = 0;
    }
    return UnkString100_l1b3fb8(lower);
}

static inline const char* TextOf(const UnkString100_l1b3fb8& string) {
    const char* text = string.Str()->data;
    return text ? text : g_empty_text;
}

void fn_71001b3fb8(UnkAnimPlayer* player, UnkAnimResource* animations) {
    UnkPlayer_l1b3fb8* self = reinterpret_cast<UnkPlayer_l1b3fb8*>(player);
    UnkResource_l1b3fb8* resource = reinterpret_cast<UnkResource_l1b3fb8*>(animations);

    for (u32 i = 0; i < self->count; ++i) {
        if (UnkAnimObject_l1b3fb8* object = self->Entry(i)->object)
            fn_710019e100(static_cast<UnkKeyOwner*>(g_unk_716e34c2e0), reinterpret_cast<u64>(object));
        if (UnkAnimEntry_l1b3fb8* entry = self->Entry(i)) {
            entry->~UnkAnimEntry_l1b3fb8();
            __builtin_operator_delete(entry);
        }
    }
    self->entries.count = 0;
    self->count = 0;
    self->SetResource(resource);
    if (!resource)
        return;

    UnkAnimData_l1b3fb8* data = resource->data;
    const u32 count = data->count;
    auto* pool = static_cast<UnkPool_l1b3fb8*>(g_unk_716e34c2e0);
    for (u32 i = 0; i < count; ++i) {
        auto* entry = static_cast<UnkAnimEntry_l1b3fb8*>(AllocateObject(sizeof(UnkAnimEntry_l1b3fb8), 0x2b));
        new (&entry->name) CStrId();
        auto* object = static_cast<UnkAnimObject_l1b3fb8*>(AllocateObject(sizeof(UnkAnimObject_l1b3fb8), 0x2b));
        fn_7100151684(reinterpret_cast<UnkObject168_b69a1*>(object));
        if (object) {
            fn_710019e95c(object, resource);
            pool->objects.InsertChecked(reinterpret_cast<u64>(object), reinterpret_cast<u64>(object));
        }
        fn_71001515ec(reinterpret_cast<UnkSelector168*>(object), i);
        entry->duration = object->info->length / self->rate;
        entry->object = object;
        entry->name.ReleaseAndTake(CStrId(TextOf(LowerCase(NameOf(data, i))), true));
        self->entries.PushBack(entry);
    }
    self->count = self->entries.count;
    if (self->count != 0) {
        self->current = 0;
        self->duration = self->entries.data[0]->duration;
        self->end_time = static_cast<s32>(floorf(self->duration * self->rate * 100.0f) / 100.0f);
    }
}
