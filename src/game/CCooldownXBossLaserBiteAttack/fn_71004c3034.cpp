// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x90 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/spatial/COBox2D.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CAttack.h"

struct UnkWeakRef_4c3034 {
    WeakHandle* handle;

    inline UnkWeakRef_4c3034& operator=(const UnkWeakRef_4c3034& other) {
        if (this != &other)
            CopyWeakRef(&handle, other.handle);
        return *this;
    }
};

struct UnkListener_4c3034 {
    virtual ~UnkListener_4c3034();
    u64 field_0x8;
    u64 field_0x10;
    UnkWeakRef_4c3034 field_0x18;
};

struct UnkBox_4c3034 : base::spatial::COBox2D {
    UnkBox_4c3034& operator=(const UnkBox_4c3034& other) {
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

struct UnkAttack_4c3034 : CAttack {
    ~UnkAttack_4c3034() override;
    u64 field_0x28;
    UnkBox_4c3034 field_0x30;
    void* field_0x58;
    bool field_0x60;
};

struct UnkRecord_4c3034 : UnkAttack_4c3034 {
    ~UnkRecord_4c3034() override;
    UnkRecord_4c3034& operator=(const UnkRecord_4c3034& other) asm("_Z13fn_71004c3034P16UnkRecord_4c3034PKS_");
    u64 field_0x68;
    f32 field_0x70;
    bool field_0x74;
    UnkListener_4c3034 field_0x78;
};

UnkRecord_4c3034& UnkRecord_4c3034::operator=(const UnkRecord_4c3034& other) = default;
