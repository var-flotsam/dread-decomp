// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x60 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CAttack.h"

struct UnkWeakRef_48362c {
    WeakHandle* handle;

    inline UnkWeakRef_48362c& operator=(const UnkWeakRef_48362c& other) {
        if (this != &other)
            CopyWeakRef(&handle, other.handle);
        return *this;
    }
};

struct UnkListener_48362c {
    virtual ~UnkListener_48362c();
    u64 field_0x8;
    u64 field_0x10;
    UnkWeakRef_48362c field_0x18;
};

struct UnkAttack_48362c : CAttack {
    ~UnkAttack_48362c() override;
    u64 field_0x28;
    base::math::Vector3 field_0x30;
};

struct UnkRecord_48362c : UnkAttack_48362c {
    ~UnkRecord_48362c() override;
    UnkRecord_48362c& operator=(const UnkRecord_48362c& other) asm("_Z13fn_710048362cP16UnkRecord_48362cPKS_");
    u64 field_0x40;
    UnkListener_48362c field_0x48;
};

UnkRecord_48362c& UnkRecord_48362c::operator=(const UnkRecord_48362c& other) = default;
