// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x60 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CAttack.h"

struct UnkWeakRef_4963fc {
    WeakHandle* handle;

    inline UnkWeakRef_4963fc& operator=(const UnkWeakRef_4963fc& other) {
        if (this != &other)
            CopyWeakRef(&handle, other.handle);
        return *this;
    }
};

struct UnkListener_4963fc {
    virtual ~UnkListener_4963fc();
    u64 field_0x8;
    u64 field_0x10;
    UnkWeakRef_4963fc field_0x18;
};

struct UnkAttack_4963fc : CAttack {
    ~UnkAttack_4963fc() override;
    u64 field_0x28;
    base::math::Vector3 field_0x30;
};

struct UnkRecord_4963fc : UnkAttack_4963fc {
    ~UnkRecord_4963fc() override;
    UnkRecord_4963fc& operator=(const UnkRecord_4963fc& other) asm("_Z13fn_71004963fcP16UnkRecord_4963fcPKS_");
    u64 field_0x40;
    UnkListener_4963fc field_0x48;
};

UnkRecord_4963fc& UnkRecord_4963fc::operator=(const UnkRecord_4963fc& other) = default;
