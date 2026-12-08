// Unit 2566 (CMinimapManager::CTunableMinimapManager): reloads the owner's keyed record table (+0xd643f0)
// from the current scenario section of the blackboard, refreshing every record and the next free key.
// Names and layouts are placeholders.
#include "../../base/reflection/UnkTempIterValue_b44.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2566.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::global::CStrId;

struct UnkMinimapOwner;
struct UnkRecord118;

void fn_7100ea09a0(UnkMinimapOwner* self, void* record, u32 flag);
extern UnkPropertyEx<> g_unk_71727ca190;
extern base::reflection::CType g_unk_71727cb000;

struct UnkRecord118_le99a64 {
    u64 words[0x118 / 8];

    ~UnkRecord118_le99a64() { fn_7100ea7034(reinterpret_cast<UnkRecord118*>(this)); }
};

struct UnkRecordTable_le99a64 {
    UnkRecord118_le99a64* values;
    u32* keys;
    u32 count;
    u8 pad_0x14[0x14];
    s32 next_key;

    void Clear() {
        if (values)
            for (u32 i = 0; i < count; ++i)
                values[i].~UnkRecord118_le99a64();
        count = 0;
    }
};
static_assert(__builtin_offsetof(UnkRecordTable_le99a64, next_key) == 0x28, "layout");

struct UnkMinimapOwner_le99a64 {
    u8 pad_0x0[0x110];
    CStrId field_0x110;
    u8 pad_0x118[0xd643f0 - 0x118];
    UnkRecordTable_le99a64 table;
};
static_assert(__builtin_offsetof(UnkMinimapOwner_le99a64, table) == 0xd643f0, "layout");

// The table's reflected type.
struct UnkRecordTableTag_le99a64;
template <>
struct base::reflection::UnkFieldTraits<UnkRecordTableTag_le99a64> {
    static const CType* type() { return &g_unk_71727cb000; }
};

using UnkRecordIter_le99a64 = UnkTempIterValue<UnkRecord118_le99a64, u32>;

static inline UnkRecord118_le99a64* Element(UnkRecordIter_le99a64& it) {
    return it.state == 2 ? it.ref.element : &it.value.element;
}

static inline const u32* Key(UnkRecordIter_le99a64& it) {
    return it.state == 2 ? it.ref.index : &it.value.index;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100e99a64(UnkMinimapOwner_le99a64* self) {
    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId section_id = fn_7100dfbda4(manager, self->field_0x110);
    UnkRecordTable_le99a64* table = &self->table;
    table->Clear();
    table->next_key = 1;
    CGameBBPropID* qualified = reinterpret_cast<CGameBBPropID*>(g_unk_71727ca190.field_0x10);
    if (qualified->id.data == &g_string_pool->empty)
        fn_7100ae9a10(qualified, reinterpret_cast<GameBBPropDef*>(&g_unk_71727ca190), base::global::CStrId::Empty());
    if (CBlackboard::CSection* section = fn_7101047270(blackboard, section_id)) {
        if (base::refl_GetKeyedValue<UnkRecordTableTag_le99a64>(
                reinterpret_cast<char*>(section), reinterpret_cast<const base::UnkStrIdMember*>(&qualified->id),
                table)) {
            for (UnkRecordIter_le99a64 it(table->keys, table->values); it.ref.index != table->keys + table->count;
                 ++it.ref.index, ++it.ref.element) {
                fn_7100ea09a0(reinterpret_cast<UnkMinimapOwner*>(self), Element(it), 1);
                s32 next = *Key(it) + 1;
                table->next_key = table->next_key > next ? table->next_key : next;
            }
        }
    }
}
