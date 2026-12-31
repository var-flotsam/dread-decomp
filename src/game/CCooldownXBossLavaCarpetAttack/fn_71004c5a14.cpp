// Copy assignment of a CCooldownXBossLavaCarpetAttack: member by member, the listener's weak reference
// made to refer to what the other one refers to, the member at +0xa0 by fn_7100d62ca8 and the records at
// +0x1d8 by fn_71004c5c2c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkAnimationListener.h"
#include "game/UnkCooldownXBossAttackData.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "types.h"

// Defined in CCooldownXBossLavaCarpetAttack_Copy_ovb0059.cpp.
void* fn_71004c5c2c(void* self, const void* other);

struct UnkLavaCarpetOutlines_4c5a14 {
    u8 pad_0x0[0x120];
    UnkLavaCarpetOutlines_4c5a14& operator=(const UnkLavaCarpetOutlines_4c5a14& other) {
        fn_7100d62ca8(this, &other);
        return *this;
    }
};

struct UnkLavaCarpetRecords_4c5a14 {
    u8 pad_0x0[0x5a4];
    UnkLavaCarpetRecords_4c5a14& operator=(const UnkLavaCarpetRecords_4c5a14& other) {
        fn_71004c5c2c(this, &other);
        return *this;
    }
};

struct UnkRecord_4c5a14 : UnkCooldownXBossAttackData {
    ~UnkRecord_4c5a14() override;
    u64 field_0x68;
    UnkAnimationListener field_0x70;
    u32 field_0x90;
    u32 field_0x94;
    u32 field_0x98;
    alignas(8) UnkLavaCarpetOutlines_4c5a14 field_0xa0;
    u32 field_0x1c0;
    u32 field_0x1c4;
    u64 field_0x1c8;
    u64 field_0x1d0;
    alignas(8) UnkLavaCarpetRecords_4c5a14 field_0x1d8;
    f32 field_0x77c;
    u32 field_0x780;
    bool field_0x784;
    bool field_0x785;
    bool field_0x786;
};

UnkRecord_4c5a14* fn_71004c5a14(UnkRecord_4c5a14* self, const UnkRecord_4c5a14* other) {
    *self = *other;
    return self;
}
