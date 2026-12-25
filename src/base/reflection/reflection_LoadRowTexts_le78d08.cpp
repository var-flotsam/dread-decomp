// Unit 2565: loads the minimap grid's cell kinds from the run-length row texts the game blackboard holds
// under the grid's (remapped) id, marks every cell and recomputes the bounds of the solid cells.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "../../game_aca57c/UnkBufferString.h"
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2565.h"
#include "types.h"

using base::global::CStrId;
using UnkRowText_le78d08 = UnkBufferString<0x200, g_unk_7101a1a5a8>;

// The row texts by row: a text per row and the rows alongside.
struct UnkRowTexts_le78d08 {
    UnkRowText_le78d08* values = nullptr;
    u32* keys = nullptr;
    u32 count = 0;
    u32 capacity = 0;
    u32 step = 10;
    u32 flags = 0xe;
    base::IAllocator* allocator = GetDefaultAllocator();

    ~UnkRowTexts_le78d08() {
        if (values && count) {
            for (u32 i = 0; i < count; ++i)
                values[i].~UnkRowText_le78d08();
        }
        u32* k = keys;
        count = 0;
        if (k)
            allocator->Free(k);
        if (values)
            allocator->Free(values);
    }
};

// The texts' reflected type.
struct UnkRowTextsTag_le78d08;
template <>
struct base::reflection::UnkFieldTraits<UnkRowTextsTag_le78d08> {
    static const CType* type() { return reinterpret_cast<const CType*>(&g_unk_71727c9208); }
};

// The tile alphabet: a cell's kind is its char's index.
struct UnkCharList_le78d08 {
    const u8* chars;
    u32 count;

    s32 IndexOf(u8 c) const {
        for (u32 i = 0; i < count; ++i) {
            if (chars[i] == c)
                return i;
        }
        return -1;
    }
};

struct UnkGridCell_le78d08 {
    f32 x;
    f32 y;
    u8 kind;  // 0x8
    u8 pad_0x9[0x2f];
    bool field_0x38;
    u8 pad_0x39[0x9];
    bool field_0x42;
    u8 pad_0x43[0x5];
};
static_assert(sizeof(UnkGridCell_le78d08) == 0x48, "UnkGridCell_le78d08");

struct UnkGridBounds_le78d08 {
    f32 min_x;
    f32 min_y;
    f32 max_x;
    f32 max_y;
};

struct UnkMinimapGrid_le78d08 {
    UnkGridCell_le78d08 cells[300][650];
    u8 pad_0xd63bc0[0x8];
    CStrId id;  // 0xd63bc8
    u8 pad_0xd63bd0[0x10];
    UnkGridBounds_le78d08 bounds;  // 0xd63be0
};
static_assert(__builtin_offsetof(UnkMinimapGrid_le78d08, bounds) == 0xd63be0, "UnkMinimapGrid_le78d08");

// The property's qualified id, built on first use.
static inline const CGameBBPropID& Qid(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), g_empty_str_id);
    return qid;
}

static inline bool IsDigit(u8 c) {
    return static_cast<u32>(c - '0') < 10;
}

void fn_7100e78d08(UnkMinimapGrid_le78d08* self) {
    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId key = fn_7100dfbda4(manager, self->id);
    UnkRowTexts_le78d08 texts;
    {
        const CGameBBPropID& name = Qid(g_unk_71727c94c0);
        CBlackboard::CSection* section = fn_7101047270(blackboard, key);
        if (!section || !base::refl_GetKeyedValue<UnkRowTextsTag_le78d08>(
                            reinterpret_cast<char*>(section),
                            reinterpret_cast<const base::UnkStrIdMember*>(&name.id), &texts))
            return;
    }

    UnkGridBounds_le78d08* bounds = &self->bounds;
    UnkRowText_le78d08* value = texts.values;
    for (u32 *row = texts.keys, *end = texts.keys + texts.count; row != end; ++row, ++value) {
        const char* text = reinterpret_cast<const char*>(value->field_0x0[0]);
        const char* str = text ? text : g_empty_text;
        s32 base = *row * 650;
        s32 col = 0;
        s32 pos = 0;
        while (str[pos]) {
            s32 n = atoi(str + pos);
            // Past the count's digits to the run's char.
            u8 c;
            do {
                c = reinterpret_cast<const char*>(value->field_0x0[0])[++pos];
            } while (IsDigit(c));
            ++pos;
            s32 kind = reinterpret_cast<const UnkCharList_le78d08*>(&g_unk_71727c8f58)->IndexOf(c);
            if (n > 0 && static_cast<u32>(kind) < 7) {
                for (s32 i = 0; i < n; ++i)
                    self->cells[0][base + col++].kind = kind;
            }
        }
    }

    bounds->min_x = 3.4028235e38f;
    bounds->min_y = 3.4028235e38f;
    bounds->max_x = -3.4028235e38f;
    bounds->max_y = -3.4028235e38f;
    for (s32 r = 0; r < 300; ++r) {
        for (s32 c = 0; c < 650; ++c) {
            UnkGridCell_le78d08* cell = &self->cells[r][c];
            cell->field_0x42 = true;
            if (cell->field_0x38 && cell->kind >= 2) {
                const f32 x = cell->x;
                const f32 right = x + 100.0f;
                const f32 y = cell->y;
                const f32 top = y + 100.0f;
                bounds->min_x = bounds->min_x < x ? bounds->min_x : x;
                bounds->min_y = bounds->min_y < y ? bounds->min_y : y;
                bounds->max_x = bounds->max_x > right ? bounds->max_x : right;
                bounds->max_y = bounds->max_y > top ? bounds->max_y : top;
            }
        }
    }
}
