// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x88 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/spatial/COBox2D.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CAttack.h"

struct UnkWeakRef_4ca1a0 {
    WeakHandle* handle;

    inline UnkWeakRef_4ca1a0& operator=(const UnkWeakRef_4ca1a0& other) {
        if (this != &other)
            CopyWeakRef(&handle, other.handle);
        return *this;
    }
};

struct UnkListener_4ca1a0 {
    virtual ~UnkListener_4ca1a0();
    u64 field_0x8;
    u64 field_0x10;
    UnkWeakRef_4ca1a0 field_0x18;
};

struct UnkBox_4ca1a0 : base::spatial::COBox2D {
    UnkBox_4ca1a0& operator=(const UnkBox_4ca1a0& other) {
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

struct UnkAttack_4ca1a0 : CAttack {
    ~UnkAttack_4ca1a0() override;
    u64 field_0x28;
    UnkBox_4ca1a0 field_0x30;
    void* field_0x58;
    bool field_0x60;
};

struct UnkRecord_4ca1a0 : UnkAttack_4ca1a0 {
    ~UnkRecord_4ca1a0() override;
    UnkRecord_4ca1a0& operator=(const UnkRecord_4ca1a0& other) asm("_Z13fn_71004ca1a0P16UnkRecord_4ca1a0PKS_");
    u64 field_0x68;
    UnkListener_4ca1a0 field_0x70;
};

UnkRecord_4ca1a0& UnkRecord_4ca1a0::operator=(const UnkRecord_4ca1a0& other) = default;
