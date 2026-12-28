// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x68 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CAttack.h"

struct UnkWeakRef_4820d8 {
    WeakHandle* handle;

    inline UnkWeakRef_4820d8& operator=(const UnkWeakRef_4820d8& other) {
        if (this != &other)
            CopyWeakRef(&handle, other.handle);
        return *this;
    }
};

struct UnkListener_4820d8 {
    virtual ~UnkListener_4820d8();
    u64 field_0x8;
    u64 field_0x10;
    UnkWeakRef_4820d8 field_0x18;
};

struct UnkAttack_4820d8 : CAttack {
    ~UnkAttack_4820d8() override;
    u64 field_0x28;
    base::math::Vector3 field_0x30;
};

struct UnkSpinAttack_4820d8 : UnkAttack_4820d8 {
    ~UnkSpinAttack_4820d8() override;
    u64 field_0x40;
};

struct UnkRecord_4820d8 : UnkSpinAttack_4820d8 {
    ~UnkRecord_4820d8() override;
    UnkRecord_4820d8& operator=(const UnkRecord_4820d8& other) asm("_Z13fn_71004820d8P16UnkRecord_4820d8PKS_");
    u64 field_0x48;
    UnkListener_4820d8 field_0x50;
};

UnkRecord_4820d8& UnkRecord_4820d8::operator=(const UnkRecord_4820d8& other) = default;
