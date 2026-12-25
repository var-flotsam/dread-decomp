// Unit 1645 (tools/tu_map.py, no reliable name): adds a property named `name`, whose value has the reflected
// type `value_type`, to a registry's map of owned properties by name, unless the name is taken (then it
// returns null). The new property is linked into the global list and registered.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CEmmyProtoAIComponent.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using namespace base::global;

// As src/game/UnkTU1645/UnkTU1645_Reserve_ovb0261.cpp defines them (the map's Reserve takes them).
struct UnkReleasedId_b0261 {
    StringPoolEntry* data;

    UnkReleasedId_b0261(UnkReleasedId_b0261&& other) {
        StringPoolEntry* d = other.data;
        data = d;
        other.data = &g_string_pool->empty;
    }
    ~UnkReleasedId_b0261() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

struct UnkOwnedObj_b0261 {
    virtual void vf_0x0();
    virtual void vf_0x8();
};

// CLEANUP(steering): union: the map's value slot has no default construction; only the move and release run
struct UnkOwnedSlot_b0261 {
    union {
        UnkOwnedObj_b0261* ptr;
    };
    UnkOwnedSlot_b0261(UnkOwnedSlot_b0261&& other) {
        UnkOwnedObj_b0261* p = other.ptr;
        other.ptr = nullptr;
        ptr = p;
    }
    ~UnkOwnedSlot_b0261() {
        UnkOwnedObj_b0261* old = ptr;
        ptr = nullptr;
        if (old)
            old->vf_0x8();
    }
};

using UnkOwnedMap_b0261 = base::global::CRntSmallDictionary<UnkReleasedId_b0261, UnkOwnedSlot_b0261>;

void fn_7100ae3834(UnkOwnedMap_b0261* self, u32 capacity);

extern void* g_unk_7101a97840[];  // the property's vtable
void fn_7100ae3300(UnkPropertyEx<>* property);

struct UnkPropertyOwner_lae11b4 {
    u8 pad_0x0[0x38];
    UnkOwnedMap_b0261 properties;  // owned properties by name
};

struct UnkVersionEntry;
struct UnkBBProperty_l074560;

// CLEANUP(steering): union: the owned slot of UnkOwnedSlot_b0261, moved into the map without a default value
UnkBBProperty_l074560* fn_7100ae11b4(void* registry, CStrId name, UnkVersionEntry* value_type) {
    UnkOwnedMap_b0261& map = static_cast<UnkPropertyOwner_lae11b4*>(registry)->properties;
    if (map.FindIf([&](const UnkReleasedId_b0261& id) { return reinterpret_cast<const CStrId&>(id) == name; }) != map.End())
        return nullptr;

    const char* text = name.Text();
    auto* property = static_cast<UnkPropertyEx<>*>(fn_7100083b60(sizeof(UnkPropertyEx<>)));
    property->next = g_unk_71726db788;
    property->vtable = &g_unk_7101a45fe8[2];
    g_unk_71726db788 = property;
    fn_71002ef5bc(property->field_0x10);
    property->vtable = &g_unk_7101a97840[2];
    new (&property->name) StrIdBase(text, true);
    property->type = reinterpret_cast<const base::reflection::CType*>(value_type);
    property->field_0x38 = 0;
    if (property->vf_0x10() && !property->vf_0x18())
        fn_7100ae3300(property);

    if (map.count == map.capacity)
        fn_7100ae3834(&map, map.count + map.step);
    new (&map.keys[map.count]) CStrId(name);
    map.values[map.count].ptr = reinterpret_cast<UnkOwnedObj_b0261*>(property);
    map.count++;
    UnkOwnedSlot_b0261* last = &map.values[map.count] - 1;
    return reinterpret_cast<UnkBBProperty_l074560*>((map.count ? last : map.values)->ptr);
}
