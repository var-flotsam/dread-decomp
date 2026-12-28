// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0xc0 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "base/snd/SoundHandle.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CAttack.h"

struct UnkWeakRef_48572c {
    WeakHandle* handle;

    inline UnkWeakRef_48572c& operator=(const UnkWeakRef_48572c& other) {
        if (this != &other)
            CopyWeakRef(&handle, other.handle);
        return *this;
    }
};

struct UnkListener_48572c {
    virtual ~UnkListener_48572c();
    u64 field_0x8;
    u64 field_0x10;
    UnkWeakRef_48572c field_0x18;
};

struct UnkAttack_48572c : CAttack {
    ~UnkAttack_48572c() override;
    u64 field_0x28;
    base::math::Vector3 field_0x30;
};

struct UnkRecord_48572c : UnkAttack_48572c {
    ~UnkRecord_48572c() override;
    UnkRecord_48572c& operator=(const UnkRecord_48572c& other) asm("_Z13fn_710048572cP16UnkRecord_48572cPKS_");
    u64 field_0x40;
    bool field_0x48;
    f32 field_0x4c;
    f32 field_0x50;
    s32 field_0x54;
    f32 field_0x58;
    f32 field_0x5c;
    f32 field_0x60;
    f32 field_0x64;
    base::math::Vector3 field_0x68;
    base::math::Vector3 field_0x74;
    base::math::Vector3 field_0x80;
    base::math::Vector3 field_0x8c;
    base::snd::SoundHandle field_0x98;
    UnkListener_48572c field_0xa8;
};

UnkRecord_48572c& UnkRecord_48572c::operator=(const UnkRecord_48572c& other) = default;
