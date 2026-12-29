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

struct UnkVec2_e9bf60 {
    f32 x;
    f32 y;
};

struct UnkBox_e9bf60 {
    UnkVec2_e9bf60 min;
    UnkVec2_e9bf60 max;
};

struct UnkRecordOwner {
    u8 unk_0x0[0x118];
    u8 field_0x118[0xd64210 - 0x118];
    UnkKeyBuckets_b0200 records;
};

// NON_MATCHING(functional): Operations differ from the original (the original loads the record's y as an integer, copied to the box as is and moved to a float register for the sum, and keeps x alone in a callee-saved register; ours loads both as floats); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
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
    f32 x = record->items()->center.x;
    f32 y = record->items()->center.y;
    UnkBox_e9bf60 box;
    box.min.y = record->items()->center.y;
    if (!record->count) {
        fn_7100eb7680(record->items());
        record->count = 1;
    }
    f32 height = record->items()->box.max_y - record->items()->box.min_y;
    box.min.x = x + -100.0f;
    box.max.x = x + 100.0f;
    box.max.y = height + y;
    fn_7100e796c4(self->field_0x118, &box, &box);
    return false;
}
