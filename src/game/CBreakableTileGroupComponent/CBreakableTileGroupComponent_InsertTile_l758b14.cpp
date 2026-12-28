// CBreakableTileGroupComponent's unit: puts a new tile record in at an index and returns it. The position
// (-1, -1) stands for the place below the last record, and an empty name for one made from the group's id and
// the index.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "game/CBreakableTileGroupComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU57.h"
#include "game/UnkTileEntry_bt.h"
#include "game/UnkTileRecordElem_b43a2.h"
#include "../../game_aca57c/UnkBufferString.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;

struct UnkIntPair_l75d5cc;
struct UnkTileRecordPush_l7615e8;
struct UnkBreakableTileGroupComponent_l7588dc;

void fn_71007588dc(UnkBreakableTileGroupComponent_l7588dc* self);
void fn_71007610d4(CRntVector<UnkTileRecordElem_b43a2>* array, UnkTileRecordPush_l7615e8* value, u32 index);

// A tile record as this function fills it.
struct UnkTileRecord_l758b14 {
    u32 kind;
    CVector2D position;                   // 0x4
    CStrId name;                          // 0x10
    CRntVector<UnkTileEntry_bt> entries;  // 0x18
    bool field_0x40;

    UnkTileRecord_l758b14();  // fn_71007582a4
    ~UnkTileRecord_l758b14() { entries.Free(); }
};
static_assert(sizeof(UnkTileRecord_l758b14) == sizeof(UnkTileRecordElem_b43a2), "record layout");

struct UnkTileGroupComponent_l758b14 {
    u8 pad_0x0[0x48];
    u32 group_id;  // 0x48
    u8 pad_0x4c[0x4];
    CRntVector<UnkTileRecordElem_b43a2> records;  // 0x50
};
static_assert(__builtin_offsetof(UnkTileGroupComponent_l758b14, records) == 0x50, "layout");

// Turns the position (-1, -1) into the place below the last record, the origin when there is none.
static inline void Resolve(const UnkTileGroupComponent_l758b14* self, CVector2D* position) {
    if (position->x - g_unk_7101647774 <= -1.0f && position->x + g_unk_7101647774 >= -1.0f &&
        position->y - g_unk_7101647774 <= -1.0f && position->y + g_unk_7101647774 >= -1.0f) {
        const u32 count = self->records.count;
        const auto* end = reinterpret_cast<const UnkTileRecord_l758b14*>(self->records.data) + count;
        position->x = count != 0 ? end[-1].position.x : 0.0f;
        position->y = count != 0 ? end[-1].position.y + 1.0f : 0.0f;
    }
}

// The record at `index`; a growable array first grows to hold it.
static inline UnkTileRecordElem_b43a2* GrowAt(CRntVector<UnkTileRecordElem_b43a2>* self, u32 index) {
    if (self->grow_on_access && self->count <= index) {
        u32 capacity = self->capacity;
        if (capacity <= index && self->step != 0)
            capacity = self->GrownCapacity(index);
        fn_71007613d8(self, capacity);
        u32 n = index + 1;
        fn_71007613d8(self, n);
        for (u32 i = self->count; i < n; ++i)
            fn_71007582a4(&self->data[i]);
        self->count = n;
    }
    return &self->data[index];
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void* fn_7100758b14(void* self, u32 a, u32 b, const UnkIntPair_l75d5cc* __attribute__((noescape)) pair, const CStrId* __attribute__((noescape)) name) {
    auto* component = static_cast<UnkTileGroupComponent_l758b14*>(self);
    const u32 index = a;
    if (component->group_id == 0)
        fn_71007588dc(reinterpret_cast<UnkBreakableTileGroupComponent_l7588dc*>(self));

    UnkTileRecord_l758b14 record;
    const CVector2D* position = reinterpret_cast<const CVector2D*>(pair);
    record.kind = b;
    record.position.x = position->x;
    record.position.y = position->y;
    Resolve(component, &record.position);
    if (name->data != &g_string_pool->empty) {
        record.name = *name;
    } else {
        UnkBufferString<0x80, g_unk_7101a1b750> text("sg_casca");
        fn_710007f688(reinterpret_cast<UnkMissionLogName_ovb0079*>(text.Str()), component->group_id * 1000 + index);
        record.name.ReleaseAndTake(CStrId(*text.Str(), true));
    }
    fn_71007610d4(&component->records, reinterpret_cast<UnkTileRecordPush_l7615e8*>(&record), index);
    return GrowAt(&component->records, index);
}
