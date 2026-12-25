// Unit 2566 (CMinimapManager::CTunableMinimapManager): adds a marker record to the owner's keyed table under the
// next free key, fills it from a position (its bounds are a box around it) and refreshes. Returns the key.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CStrId;

struct UnkRecordArray_leae988;
struct UnkRecord118_leae988;
struct UnkNumberedIds;

UnkRecord118_leae988* fn_7100eae988(UnkRecordArray_leae988* self, const u32* key, UnkRecord118_leae988* record);
void fn_7100ea56f0(UnkNumberedIds* self, u32 number);

struct UnkTempRecord_lea5584;
void fn_7100e8ba88(UnkTempRecord_lea5584* self);

// A default record on the stack, moved into the table.
struct UnkTempRecord_lea5584 {
    u64 words[0x118 / 8];

    UnkTempRecord_lea5584() { fn_7100e8ba88(this); }
    ~UnkTempRecord_lea5584() { fn_7100ea7034(reinterpret_cast<UnkRecord118*>(this)); }
    UnkRecord118_leae988* Record() { return reinterpret_cast<UnkRecord118_leae988*>(this); }
};

struct UnkPoint_lea5584 {
    UnkPoint_lea5584(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint_lea5584& operator=(const UnkPoint_lea5584& other) {
        x = other.x;
        y = other.y;
        return *this;
    }

    f32 x;
    f32 y;
};

struct UnkBounds_lea5584 {
    UnkPoint_lea5584 min;
    UnkPoint_lea5584 max;
};

struct UnkMarker_lea5584 {
    u32 kind;
    u8 pad_0x4[0x14];
    CStrId id;  // 0x18
    u32 field_0x20;
    UnkPoint_lea5584 position;    // 0x24
    UnkBounds_lea5584 bounds;     // 0x2c
};

struct UnkOwner_lea5584 {
    u8 pad_0x0[0xd643f0];
    u8 markers[0x28];  // 0xd643f0
    u32 next_key;      // 0xd64418
};
static_assert(__builtin_offsetof(UnkOwner_lea5584, next_key) == 0xd64418, "UnkOwner_lea5584 layout");

u32 fn_7100ea5584(UnkOwner_lea5584* self, u32 kind, const UnkPoint_lea5584* position, const CStrId* id,
                  u32 field_0x20) {
    u32 key = self->next_key++;
    UnkMarker_lea5584* marker = reinterpret_cast<UnkMarker_lea5584*>(fn_7100eae988(
        reinterpret_cast<UnkRecordArray_leae988*>(self->markers), &key, UnkTempRecord_lea5584().Record()));
    marker->kind = kind;
    marker->id = *id;
    marker->field_0x20 = field_0x20;
    fn_7100ea56f0(reinterpret_cast<UnkNumberedIds*>(marker), key);
    marker->position = *position;
    marker->bounds = UnkBounds_lea5584{UnkPoint_lea5584(position->x - 100.0f, position->y),
                                       UnkPoint_lea5584(position->x + 100.0f, position->y + 200.0f)};
    fn_7100ea09a0(reinterpret_cast<UnkMinimapManager_e9336c*>(self), marker, 0);
    fn_7100ea585c(reinterpret_cast<UnkMmOwner_b0199*>(self));
    return key;
}
