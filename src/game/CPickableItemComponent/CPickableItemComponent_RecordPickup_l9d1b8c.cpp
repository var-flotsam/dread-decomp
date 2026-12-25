// Unit 1493 (CPickableItemComponent): records that the item was picked up: stores the flag in the current
// scenario's section, counts the pickup per scenario and in total, and when the scenario's tanks are all
// found and its archive is locked, flags the new-item pop-up and adds the scenario to the profile's list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../game_5821e4/UnkStaticInit.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/CPickableItemComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkStrIdHandle.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2569.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

extern CStrId g_unk_717273ffd8 __attribute__((visibility("hidden")));

struct UnkNameEntry_l9d1b8c {
    u8 pad_0x0[0x10];
};

struct UnkPickableItem_l9d1b8c {
    u8 pad_0x0[0x178];
    UnkNameEntry_l9d1b8c* entries;  // 0x178
    base::global::StringPoolEntry** keys;  // 0x180
    u32 key_count;  // 0x188
    u8 pad_0x18c[0x1a0 - 0x18c];
    UnkStrIdHandle field_0x1a0;  // the key of the picked-up count
};

struct UnkScenarioListTag_l9d1b8c;
template <>
struct base::reflection::UnkFieldTraits<UnkScenarioListTag_l9d1b8c> {
    static const CType* type() { return &g_type_CRntVector_CStrId; }
};

// A list of scenario ids; freed on destruction.
struct UnkScenarioList_l9d1b8c : CRntVector<CStrId> {
    UnkScenarioList_l9d1b8c() : CRntVector<CStrId>(0xf) {}
    ~UnkScenarioList_l9d1b8c() { Free(); }
};

// Appends an id to the list; growing moves the ids over.
static void Append(UnkScenarioList_l9d1b8c* list, const CStrId& id) {
    u32 n = list->count;
    u32 old_capacity = list->capacity;
    u32 new_capacity = old_capacity;
    if (old_capacity <= n && list->step != 0)
        new_capacity = (n / list->step + 1) * list->step;
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    if (old_capacity < new_capacity) {
        CStrId* p = static_cast<CStrId*>(list->allocator->Allocate((u64)new_capacity * sizeof(CStrId), 8, list->flags));
        if (list->data) {
            CStrId* src = list->data;
            CStrId* dst = p;
            for (u32 i = 0; i < list->count; ++i, ++src, ++dst) {
                CStrId::MoveConstruct(dst, *src);
                src->~CStrId();
            }
            list->allocator->Free(list->data);
        }
        list->data = p;
        list->capacity = new_capacity;
    }
    new (&list->data[list->count]) CStrId(id);
    ++list->count;
}

// The property's qualified id, built on first use.
static inline const CGameBBPropID& Qid(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), g_empty_str_id);
    return qid;
}

static inline bool SameId(const CStrId& a, const CStrId& b) {
    return a.data == b.data;
}

static inline const CStrId& ArchivesSectionId() {
    return GameManagerIdTable().field_0x1be8;
}

static inline UnkPropertyName* PropertyName(const void* name) {
    return reinterpret_cast<UnkPropertyName*>(const_cast<void*>(name));
}

// Stores `value` of type `type` under `name` in the section `section` names (unless the blackboard is locked).
static inline void SetValue(CBlackboard* blackboard, const CStrId& section, const void* name,
                            const base::reflection::CType* type, void* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = type;
            v.value = value;
            fn_7100332c80(s, PropertyName(name), &v);
        }
    }
}

// Stores the plain value `*value` under `name` in the section `section` names (unless the blackboard is locked).
template <class T>
static inline void SetPlain(CBlackboard* blackboard, const CStrId& section, const void* name, T* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<T>();
            v.value = value;
            fn_7100332c80(s, PropertyName(name), &v);
        }
    }
}

// The report board (0x30 bytes): the records and a flag.
struct UnkReportBoard_l9d1b8c {
    CRntVector<CStrId> records{0xf};
    bool flag_0x28 = true;
};

static inline UnkSettings_b0158* Board() {
    UnkSettings_b0158* board = g_unk_71726bc568;
    if (!board) {
        board = reinterpret_cast<UnkSettings_b0158*>(new (AllocateObject(0x30, 0x3f)) UnkReportBoard_l9d1b8c());
        g_unk_71726bc568 = board;
    }
    return board;
}

void fn_71009d1b8c(UnkPickableItem_l9d1b8c* self, CBlackboard* board, bool found) {
    UnkGameManager* manager = g_unk_7101d47310;
    {
        CStrId section_id = fn_71011a2fbc(manager->field_0x608);
        u64 index = 0;
        if (self->key_count != 0) {
            u32 n = self->key_count;
            for (index = 0; index != n; ++index) {
                if (self->keys[index] == g_unk_717273fe30.name.data)
                    break;
            }
        }
        UnkNameEntry_l9d1b8c* entries = self->entries;
        SetPlain(board, section_id, &entries[index], &found);
    }

    if (!SameId(self->field_0x1a0.id, Qid(g_unk_71727590f8).id))
        return;

    manager = g_unk_7101d47310;
    s32 picked = 0;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId scenario = fn_7100dfbda4(manager, *fn_7100de9bf8(manager));
    if (CBlackboard::CSection* section = fn_7101047270(blackboard, scenario))
        fn_7100395a30(section, &self->field_0x1a0, &picked);
    ++picked;
    SetPlain(blackboard, scenario, &self->field_0x1a0, &picked);

    s32 total = 0;
    if (CBlackboard::CSection* section = fn_7101047270(blackboard, GameManagerIdTable().field_0x1148))
        fn_7100395a30(section, &self->field_0x1a0, &total);
    ++total;
    SetPlain(blackboard, GameManagerIdTable().field_0x1148, &self->field_0x1a0, &total);

    s32 max = -1;
    {
        const CGameBBPropID& name = Qid(g_unk_7172759138);
        if (CBlackboard::CSection* section = fn_7101047270(blackboard, scenario))
            fn_7100395a30(section, &name, &max);
    }
    if (max > 0 && picked == max && fn_71009d2dc0(scenario)) {
        CBlackboard* profile = &g_unk_7101d47310->field_0x820;
        {
            const CStrId& section_id = ArchivesSectionId();
            const CGameBBPropID& name = Qid(g_unk_717275ad68);
            bool flag = true;
            SetPlain(profile, section_id, &name, &flag);
        }
        UnkScenarioList_l9d1b8c scenarios;
        {
            const CStrId& section_id = ArchivesSectionId();
            const CGameBBPropID& name = Qid(g_unk_717275adb0);
            if (CBlackboard::CSection* section = fn_7101047270(profile, section_id))
                base::refl_GetKeyedValue<UnkScenarioListTag_l9d1b8c>(
                    reinterpret_cast<char*>(section), reinterpret_cast<const base::UnkStrIdMember*>(&name.id),
                    &scenarios);
        }
        Append(&scenarios, scenario);
        SetValue(profile, ArchivesSectionId(), &Qid(g_unk_717275adb0), &g_type_CRntVector_CStrId, &scenarios);
        if (total == 0x7b)
            fn_7100ec4454(reinterpret_cast<UnkReporter_lec4454*>(Board()), 4, g_unk_717273ffd8, g_unk_717273ffd8,
                          nullptr);
    }
}
