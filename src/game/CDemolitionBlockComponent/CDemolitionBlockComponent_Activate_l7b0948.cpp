// CDemolitionBlockComponent's unit (tools/tu_map.py 1211): switching the block on. The owner's object is told an
// id, the linked objects of the two lists are told an id and enabled or disabled, a shaking-jump event is sent and
// the "used" property is stored in the scenario's blackboard section. Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/UnkStrIdTable.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU341.h"
#include "game/UnkTU372.h"
#include "game/UnkTU437.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "game/UnkVec.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

ReflectedObject* fn_71009c0e24(void* owner, u64 id);
extern UnkProperty g_unk_717271a040;

struct UnkDemolitionLinkRef_l7b0948 : base::RefCounted {
    void* object;  // 0x10
};

// A linked object: its handle is fetched on first use.
struct UnkDemolitionLink_l7b0948 {
    u8 pad_0x0[0x8];
    u8 source[0x28];  // 0x8
    s32 state;        // 0x30
    u8 pad_0x34[0x4];
    base::CountedRef ref;  // 0x38
};

struct UnkDemolitionLinkList_l7b0948 {
    u8 pad_0x0[0x8];
    u32 count;  // 0x8
};
UnkDemolitionLink_l7b0948* fn_71007b0e04(UnkDemolitionLinkList_l7b0948* list, u32 index);

struct UnkDemolitionBlock_l7b0948 {
    u8 pad_0x0[0x30];
    UnkWeakTarget* owner;  // 0x30
    u8 pad_0x38[0x90 - 0x38];
    UnkStrIdTable properties;  // 0x90
    u8 pad_0xb8[0x1];
    bool shaking;  // 0xb9
    u8 pad_0xba[0xe0 - 0xba];
    UnkDemolitionLinkList_l7b0948 enabled_list;  // 0xe0
    u8 pad_0xec[0x108 - 0xec];
    UnkDemolitionLinkList_l7b0948 disabled_list;  // 0x108
};
static_assert(__builtin_offsetof(UnkDemolitionBlock_l7b0948, properties) == 0x90, "layout");
static_assert(__builtin_offsetof(UnkDemolitionBlock_l7b0948, enabled_list) == 0xe0, "layout");
static_assert(__builtin_offsetof(UnkDemolitionBlock_l7b0948, disabled_list) == 0x108, "layout");

// The object of the list's entry, its handle fetched on first use.
static inline void* LinkObject(UnkDemolitionLinkList_l7b0948* list, u32 index) {
    UnkDemolitionLink_l7b0948* link = fn_71007b0e04(list, index);
    if (link->state == 1) {
        {
            base::UnkRefPtrMember fetched = fn_7100353be8(link->source);
            fn_710031d208(&link->ref, reinterpret_cast<const base::CountedRef*>(&fetched));
        }
        link->state = 2;
    }
    if (base::RefCounted* ref = link->ref.ptr)
        return static_cast<UnkDemolitionLinkRef_l7b0948*>(ref)->object;
    return nullptr;
}

static inline void TellObject(void* object, u64 id) {
    if (void* target = fn_71002b3b84(static_cast<UnkWeakTarget*>(object))) {
        if (fn_71009c0e24(target, id))
            fn_71009c0f1c(target, id);
    }
}

// Stores the bool at `value` under `name` in the blackboard section `section` names (unless the
// blackboard is locked).
static inline void SetSectionBool(CBlackboard* blackboard, const CStrId& section, UnkPropertyName* name, bool* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = value;
            fn_7100332c80(s, name, &v);
        }
    }
}

bool fn_71007b0948(UnkDemolitionBlock_l7b0948* self) {
    const u64 enable_id = 0x13ae275a1bcd6558ull;
    const u64 owner_id = 0xb15b31b835c17820ull;
    if (void* target = fn_71002b3b84(self->owner))
        fn_71009c0f1c(target, owner_id);

    for (u32 i = 0; i < self->enabled_list.count; ++i) {
        if (!LinkObject(&self->enabled_list, i))
            continue;
        TellObject(LinkObject(&self->enabled_list, i), enable_id);
        fn_7100232864(static_cast<UnkEntityState*>(LinkObject(&self->enabled_list, i)), true);
    }
    for (u32 i = 0; i < self->disabled_list.count; ++i) {
        TellObject(LinkObject(&self->disabled_list, i), owner_id);
        fn_7100232864(static_cast<UnkEntityState*>(LinkObject(&self->disabled_list, i)), false);
    }

    if (self->shaking) {
        UnkGameManager* dispatcher = g_unk_7101d47310;
        CStrId event("QUEEN_SHAKING_JUMP", true);
        UnkVec params;
        params.field_0x0 = 0;
        params.field_0x4 = 0;
        params.field_0x8 = 0;
        fn_7100e038b0(dispatcher, &event, &params, 0);
    }

    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId section_id = fn_71011a2fbc(manager->field_0x608);
    u64 index = 0;
    u32 count = self->properties.count;
    if (count) {
        CStrId* keys = self->properties.keys;
        for (; index != count; ++index) {
            if (keys[index].data == g_unk_717271a040.name.data)
                break;
        }
    }
    UnkStrIdTableValue* values = self->properties.values;
    bool used = true;
    SetSectionBool(blackboard, section_id, reinterpret_cast<UnkPropertyName*>(&values[index].id), &used);
    return true;
}
