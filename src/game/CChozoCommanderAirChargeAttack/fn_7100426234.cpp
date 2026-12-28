// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x80 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CChozoCommanderAirAttack.h"

struct UnkWeakRef_426234 {
    WeakHandle* handle;

    inline UnkWeakRef_426234& operator=(const UnkWeakRef_426234& other) {
        if (this != &other)
            CopyWeakRef(&handle, other.handle);
        return *this;
    }
};

struct UnkListener_426234 {
    virtual ~UnkListener_426234();
    u64 field_0x8;
    u64 field_0x10;
    UnkWeakRef_426234 field_0x18;
};

struct UnkRecord_426234 : CChozoCommanderAirAttack {
    ~UnkRecord_426234() override;
    UnkRecord_426234& operator=(const UnkRecord_426234& other) asm("_Z13fn_7100426234P16UnkRecord_426234PKS_");
    u64 field_0x50;
    s32 field_0x58;
    base::math::Vector3 field_0x5c;
    UnkListener_426234 field_0x68;
};

UnkRecord_426234& UnkRecord_426234::operator=(const UnkRecord_426234& other) = default;
