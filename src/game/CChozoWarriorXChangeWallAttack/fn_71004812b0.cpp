// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x60 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CAttack.h"

struct UnkWeakRef_4812b0 {
    WeakHandle* handle;

    inline UnkWeakRef_4812b0& operator=(const UnkWeakRef_4812b0& other) {
        if (this != &other)
            CopyWeakRef(&handle, other.handle);
        return *this;
    }
};

struct UnkListener_4812b0 {
    virtual ~UnkListener_4812b0();
    u64 field_0x8;
    u64 field_0x10;
    UnkWeakRef_4812b0 field_0x18;
};

struct UnkAttack_4812b0 : CAttack {
    ~UnkAttack_4812b0() override;
    u64 field_0x28;
    base::math::Vector3 field_0x30;
};

struct UnkRecord_4812b0 : UnkAttack_4812b0 {
    ~UnkRecord_4812b0() override;
    UnkRecord_4812b0& operator=(const UnkRecord_4812b0& other) asm("_Z13fn_71004812b0P16UnkRecord_4812b0PKS_");
    u64 field_0x40;
    UnkListener_4812b0 field_0x48;
};

UnkRecord_4812b0& UnkRecord_4812b0::operator=(const UnkRecord_4812b0& other) = default;
