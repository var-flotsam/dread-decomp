// Looks up an entity's record in a hash map at 0xd64210 (keyed by the object at entity+0x30,
// hashed from two words at 0x30; buckets read through fn_7100eb3814) and passes a box around
// the record's position (100 units to either side, its height up) to fn_7100e796c4, first
// initialising the record's part at 0xc once.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMinimapManagerView.h"
#include "game/UnkTU2565.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "types.h"

struct UnkEntityRef_e9bf60 {
    u8 unk_0x0[0x30];
    UnkKeyObject_b0200* key;
};

struct UnkEntityArg {
    u8 unk_0x0[0x30];
    UnkEntityRef_e9bf60* entity;
};

struct UnkRecordOwner {
    u8 unk_0x0[0x118];
    u8 field_0x118[0xd64210 - 0x118];
    UnkKeyBuckets_b0200 records;
};

// A box as its two corners.
struct UnkBox2_le9bf60 {
    UnkMinimapVec2 min;
    UnkMinimapVec2 max;

    UnkBox2_le9bf60(const UnkMinimapVec2& min_, const UnkMinimapVec2& max_) : min(min_), max(max_) {}
};

bool fn_7100e9bf60(UnkRecordOwner* self, UnkEntityArg* arg) {
    if (!self->records.count)
        return false;
    UnkEntityRef_e9bf60* entity = arg->entity;
    u32 hash = entity->key->hash_a ^ entity->key->hash_b;
    u32 i = hash % self->records.capacity;
    if (i >= self->records.count)
        return false;
    UnkMinimapIconNode* record = *reinterpret_cast<UnkMinimapIconNode**>(
        fn_7100eb3814(reinterpret_cast<UnkRecordBuckets*>(&self->records), i));
    for (; record; record = record->next) {
        if (record->key == entity->key)
            break;
    }
    if (!record)
        return false;
    const UnkMinimapVec2 center = record->items()->center;
    const UnkMinimapNodeItem* item = record->Item(0);
    const f32 height = item->box.max_y - item->box.min_y;
    UnkBox2_le9bf60 box(UnkMinimapVec2(center.x - 100.0f, center.y), UnkMinimapVec2(center.x + 100.0f, center.y + height));
    const UnkBox_e9bf60* area = reinterpret_cast<const UnkBox_e9bf60*>(&box);
    fn_7100e796c4(self->field_0x118, area, area);
    return false;
}
