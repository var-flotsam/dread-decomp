// Copy assignment of a record: copies its plain fields from `other`, makes the weak reference at +0x88
// refer to what the other one refers to (unless it is assigned to itself), copies more fields, assigns
// the sub-records at +0xa0 (fn_7100d62ca8) and +0x1d8 (fn_71004c5c2c) and copies 11 bytes at +0x77c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/spatial/COBox2D.h"
#include "game/logic/collision/CPolygonCollectionShape.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CAttack.h"

void fn_71004c5c2c(void* self, const void* other);

struct UnkWeakRef_4c5a14 {
    WeakHandle* handle;

    inline UnkWeakRef_4c5a14& operator=(const UnkWeakRef_4c5a14& other) {
        if (this != &other)
            CopyWeakRef(&handle, other.handle);
        return *this;
    }
};

struct UnkListener_4c5a14 {
    virtual ~UnkListener_4c5a14();
    u64 field_0x8;
    u64 field_0x10;
    UnkWeakRef_4c5a14 field_0x18;
};

struct UnkBox_4c5a14 : base::spatial::COBox2D {
    UnkBox_4c5a14& operator=(const UnkBox_4c5a14& other) {
        center.x = other.center.x;
        center.y = other.center.y;
        axis_x.x = other.axis_x.x;
        axis_x.y = other.axis_x.y;
        axis_y.x = other.axis_y.x;
        axis_y.y = other.axis_y.y;
        size.x = other.size.x;
        size.y = other.size.y;
        angle = other.angle;
        offset = other.offset;
        return *this;
    }
};

struct UnkAttack_4c5a14 : CAttack {
    ~UnkAttack_4c5a14() override;
    u64 field_0x28;
    UnkBox_4c5a14 field_0x30;
    void* field_0x58;
    bool field_0x60;
};

struct UnkPolygons_4c5a14 {
    alignas(8) u8 field_0x0[0x120];

    inline UnkPolygons_4c5a14& operator=(const UnkPolygons_4c5a14& other) {
        fn_7100d62ca8(this, &other);
        return *this;
    }
};

struct UnkStretches_4c5a14 {
    alignas(4) u8 field_0x0[0x5a4];

    inline UnkStretches_4c5a14& operator=(const UnkStretches_4c5a14& other) {
        fn_71004c5c2c(this, &other);
        return *this;
    }
};

struct UnkRecord_4c5a14 : UnkAttack_4c5a14 {
    ~UnkRecord_4c5a14() override;
    UnkRecord_4c5a14& operator=(const UnkRecord_4c5a14& other) asm("_Z13fn_71004c5a14P16UnkRecord_4c5a14PKS_");
    u64 field_0x68;
    UnkListener_4c5a14 field_0x70;
    u8 field_0x90[8];
    s32 field_0x98;
    UnkPolygons_4c5a14 field_0xa0;
    u32 field_0x1c0;
    u32 field_0x1c4;
    u32 field_0x1c8;
    void* field_0x1d0;
    UnkStretches_4c5a14 field_0x1d8;
    f32 field_0x77c;
    u32 field_0x780;
    bool field_0x784;
    bool field_0x785;
    bool field_0x786;
};

// NON_MATCHING(minor): the 24-byte copy at +0x1c0 and the 11-byte copy at +0x77c load and store in a different order
UnkRecord_4c5a14& UnkRecord_4c5a14::operator=(const UnkRecord_4c5a14& other) = default;
