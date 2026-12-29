// Unit 2566 (CMinimapManager::CTunableMinimapManager): adds a marker (fn_7100ea5584) 100 below the centre of
// the area's part at `index`, or of the shown rectangle when the area has no record. Returns the marker's key.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkMinimapManagerView.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "types.h"

using base::global::CStrId;

struct UnkPoint_lea5408 {
    f32 x;
    f32 y;

    UnkPoint_lea5408(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint_lea5408(const UnkPoint_lea5408& other) : x(other.x), y(other.y) {}
    UnkPoint_lea5408& operator=(const UnkPoint_lea5408& other) {
        x = other.x;
        y = other.y;
        return *this;
    }
    UnkPoint_lea5408 operator+(const UnkPoint_lea5408& other) const {
        return UnkPoint_lea5408(x + other.x, y + other.y);
    }
    UnkPoint_lea5408 operator*(f32 scale) const { return UnkPoint_lea5408(x * scale, y * scale); }
};

struct UnkBounds_lea5408 {
    UnkPoint_lea5408 min;
    UnkPoint_lea5408 max;

    UnkPoint_lea5408 Center() const { return (min + max) * 0.5f; }
};

struct UnkAreaName_lea5408 {
    u8 pad_0x0[0x30];
    u32 hashA;  // 0x30
    u32 hashB;  // 0x34
};

struct UnkMinimapManager_lea5408 {
    u8 pad_0x0[0xd63d30];
    UnkBounds_lea5408 view;  // 0xd63d30
    u8 pad_0xd63d40[0xd64210 - 0xd63d40];
    u8 records[8];    // 0xd64210
    u32 bucketCount;  // 0xd64218
    u32 modulus;      // 0xd6421c

    UnkMinimapIconNode* Find(const CStrId& id) {
        if (id.data == &g_string_pool->empty || bucketCount == 0)
            return nullptr;
        UnkAreaName_lea5408* name = reinterpret_cast<UnkAreaName_lea5408*>(id.data);
        u32 bucket = (name->hashA ^ name->hashB) % modulus;
        if (bucket >= bucketCount)
            return nullptr;
        UnkMinimapIconNode* record = *reinterpret_cast<UnkMinimapIconNode**>(
            fn_7100eb3814(reinterpret_cast<UnkRecordBuckets*>(records), bucket));
        while (record && reinterpret_cast<base::global::StringPoolEntry*>(record->key) != id.data)
            record = record->next;
        return record;
    }
};
static_assert(__builtin_offsetof(UnkMinimapManager_lea5408, records) == 0xd64210, "");

struct UnkOwner_lea5584;
struct UnkPoint_lea5584;
u32 fn_7100ea5584(UnkOwner_lea5584* self, u32 kind, const UnkPoint_lea5584* position, const CStrId* id,
                  u32 field_0x20);

u32 fn_7100ea5408(UnkMinimapManager_lea5408* self, u32 kind, const CStrId* id, u32 index) {
    UnkPoint_lea5408 center = self->view.Center();
    if (UnkMinimapIconNode* record = self->Find(*id))
        center = reinterpret_cast<UnkBounds_lea5408&>(record->Item(index)->box).Center();
    UnkPoint_lea5408 position = center;
    position.y -= 100.0f;
    return fn_7100ea5584(reinterpret_cast<UnkOwner_lea5584*>(self), kind,
                         reinterpret_cast<const UnkPoint_lea5584*>(&position), id, index);
}
