// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x60 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CAttack.h"

struct UnkWeakRef_467b2c {
    WeakHandle* handle;

    inline UnkWeakRef_467b2c& operator=(const UnkWeakRef_467b2c& other) {
        if (this != &other)
            CopyWeakRef(&handle, other.handle);
        return *this;
    }
};

struct UnkRecord_467b2c : CAttack {
    ~UnkRecord_467b2c() override;
    UnkRecord_467b2c& operator=(const UnkRecord_467b2c& other) asm("_Z13fn_7100467b2cP16UnkRecord_467b2cPKS_");
    u64 field_0x28;
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    f32 field_0x3c;
    s32 field_0x40;
    u32 field_0x44;
    f32 field_0x48;
    bool field_0x4c;
    base::math::Vector3 field_0x50;
    bool field_0x5c;
    bool field_0x5d;
    bool field_0x5e;
    bool field_0x5f;
    UnkWeakRef_467b2c field_0x60;
    bool field_0x68;
    u32 field_0x6c;
};

UnkRecord_467b2c& UnkRecord_467b2c::operator=(const UnkRecord_467b2c& other) = default;
