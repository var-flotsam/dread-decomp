// CAccessPointComponent unit: refreshes the access point after a load. Reads the unlocked flag and the current id
// from the scenario's blackboard section, falls back to the default entry when the id is not in the component's
// table, then tells each usable door whether it is controlled. Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/global/CStrId.h"
#include "game/CAccessPointComponent.h"
#include "game/CBlackboard.h"
#include "game/CScenario.h"
#include "game/CUsableComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU367.h"
#include "game/UnkTU437.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::global::CStrId;

extern UnkPropertyEx<> g_unk_71727592f8;
extern UnkProperty g_unk_717274ec10;

struct UnkNamedIds;
struct UnkDoorLife_b48;

// What a link's handle refers to.
struct UnkAccessHandle_la6e354 {
    u8 pad_0x0[0x10];
    UnkWeakTarget* object;  // 0x10
};

struct UnkAccessLink_la6e354 {
    u8 pad_0x0[8];
    u8 source[0x28];          // 0x8
    s32 state;                // 0x30
    base::CountedRef handle;  // 0x38

    // The handle the link refers to; the source is resolved on first use.
    UnkAccessHandle_la6e354* Handle() {
        if (state == 1) {
            {
                base::UnkRefPtrMember ref = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&ref));
            }
            state = 2;
        }
        return reinterpret_cast<UnkAccessHandle_la6e354*>(handle.ptr);
    }
};

UnkAccessLink_la6e354* fn_71007b0e04(void* array, u32 index);
bool fn_71008d1e10(UnkDoorLock* door);
void CDoorLifeComponent_SetControlledByUsable(UnkDoorLife_b48* self, bool controlled);

struct UnkAccessValue_la6e354 {
    CStrId id;
    u64 field_0x8;
};

// A table of values keyed by property name.
struct UnkAccessTable_la6e354 {
    UnkAccessValue_la6e354* values;
    u64* keys;
    u32 count;

    // The value stored under `property`'s name (one past the end when there is none).
    UnkAccessValue_la6e354* Find(const UnkProperty& property) {
        u64 index = 0;
        u32 n = count;
        if (n) {
            u64* k = keys;
            u64 key = (u64)property.name.data;
            for (; index != n; ++index) {
                if (k[index] == key)
                    break;
            }
        }
        return &values[index];
    }
};

struct UnkAccessNode_la6e354 {
    CStrId key;
    u8 pad_0x8[0x38];
    UnkAccessNode_la6e354* next;  // 0x40
};

struct UnkDefaultNode_la6e354 {
    CStrId key;
    u8 payload[0x28];
};

// An iterator on a default entry whose current element is kept in a two-state variant.
struct UnkDefaultIter_la6e354 {
    UnkDefaultNode_la6e354* node;
    union {
        char object[0x30];
        struct {
            void* first;
            void* second;
        } pair;
    };
    s32 state;

    explicit UnkDefaultIter_la6e354(UnkDefaultNode_la6e354* n) {
        void* payload = n->payload;
        node = n;
        state = 2;
        pair.first = n;
        pair.second = payload;
    }
    ~UnkDefaultIter_la6e354() {
        switch (state) {
        case 1:
            fn_7100a72af4(reinterpret_cast<UnkNamedIds*>(object));
            state = 0;
            break;
        case 2:
            state = 0;
            break;
        }
    }
    const CStrId& operator*() const { return node->key; }
};

struct UnkAccessPoint_la6e354 {
    u8 pad_0x0[0x4d0];
    UnkAccessTable_la6e354 used;  // 0x4d0
    u8 pad_0x4e8[0x590 - 0x4e8];
    bool unlocked;  // 0x590
    u8 pad_0x591[7];
    CStrId id;  // 0x598
    u8 pad_0x5a0[0x10];
    UnkAccessNode_la6e354** buckets;  // 0x5b0
    u32 table_count;                  // 0x5b8
    u32 bucket_count;                 // 0x5bc
    u8 pad_0x5c0[0x20];
    UnkDefaultNode_la6e354* fallback;  // 0x5e0
    u8 pad_0x5e8[0x898 - 0x5e8];
    u8 links[8];     // 0x898
    u32 link_count;  // 0x8a0
    u8 pad_0x8a4[0x938 - 0x8a4];
    UnkAccessTable_la6e354 opened;  // 0x938

    bool Contains(const CStrId& key) const {
        if (key.data != &g_string_pool->empty && table_count) {
            u32 index = key.data->Hash() % bucket_count;
            UnkAccessNode_la6e354** bucket = &buckets[index];
            if (bucket) {
                for (UnkAccessNode_la6e354* n = *bucket; n; n = n->next) {
                    if (n->key.data == key.data)
                        return true;
                }
            }
        }
        return false;
    }
};
static_assert(__builtin_offsetof(UnkAccessPoint_la6e354, opened) == 0x938, "layout");

// Reads the flag stored under `property` in the current scenario's section; false without a scenario.
static inline bool ReadSectionFlag(CBlackboard* blackboard, UnkGameManagerSub_0x608* sub, UnkAccessTable_la6e354& table,
                                   const UnkProperty& property, bool* out) {
    if (!sub)
        return false;
    CStrId section_id = fn_71011a2fbc(sub);
    UnkAccessValue_la6e354* value = table.Find(property);
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section_id))
        fn_710006d11c(s, &value->id, out);
    return true;
}

// CLEANUP(steering): barrier: keeps the scenario test inside the loop instead of unswitching the loop on it
void fn_7100a6e354(UnkAccessPoint_la6e354* self) {
    fn_7100a9f300(reinterpret_cast<UnkTeleporterSelf_b0233*>(self));
    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    auto* sub = manager->field_0x608;
    if (sub) {
        {
            CStrId section_id = fn_71011a2fbc(sub);
            UnkAccessValue_la6e354* value = self->used.Find(*reinterpret_cast<UnkProperty*>(g_unk_7172753148));
            if (CBlackboard::CSection* s = fn_7101047270(blackboard, section_id))
                fn_710006d11c(s, &value->id, &self->unlocked);
        }
        const CStrId& section = GameManagerIdTable().field_0x1150;
        CGameBBPropID& qid = ItemQualifiedId(g_unk_71727592f8);
        if (qid.id.data == &g_string_pool->empty)
            fn_7100ae9a10(&qid, ItemSource(g_unk_71727592f8), CStrId::Empty());
        if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
            fn_710051d464(s, &qid, &self->id);
    }

    if (!self->Contains(self->id) && self->fallback) {
        UnkDefaultIter_la6e354 it(self->fallback);
        self->id = *it;
    }

    for (u32 i = 0; i < self->link_count; ++i) {
        UnkAccessLink_la6e354* link = fn_71007b0e04(self->links, i);
        UnkAccessHandle_la6e354* handle = link->Handle();
        UnkDoorLock* door = fn_71002af860(handle ? handle->object : nullptr);
        if (!door || !fn_71008d1e10(door))
            continue;
        bool opened = false;
        // Barrier: the scenario is tested on every pass, not once outside the loop.
        asm("" : "+r"(sub));
        if (!ReadSectionFlag(blackboard, sub, self->opened, g_unk_717274ec10, &opened))
            continue;
        CDoorLifeComponent_SetControlledByUsable(reinterpret_cast<UnkDoorLife_b48*>(door), !opened);
    }
}
