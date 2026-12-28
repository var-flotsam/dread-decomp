// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x58 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "reflected/CChozoCommanderGroundAttack.h"
#include "reflected/CKraidAttack.h"

class CCharClassChozoCommanderEnergyShardsAttack;

struct UnkRecord_42b5f0 : CChozoCommanderGroundAttack {
    ~UnkRecord_42b5f0() override;
    CCharClassChozoCommanderEnergyShardsAttack* field_0x50;
    WeakHandle* field_0x58;
};

UnkRecord_42b5f0* fn_710042b5f0(UnkRecord_42b5f0* self, const UnkRecord_42b5f0* other) {
    self->CChozoCommanderGroundAttack::operator=(*other);
    self->field_0x50 = other->field_0x50;
    if (self != other)
        CopyWeakRef(&self->field_0x58, other->field_0x58);
    return self;
}

// The same for a record in another unit, with the weak reference at +0x60 (fn_71005f3ce8).
class CCharClassKraidBouncingCreaturesAttack;

struct UnkWeakRef_71005f3ce8 {
    WeakHandle* handle;

    inline UnkWeakRef_71005f3ce8& operator=(const UnkWeakRef_71005f3ce8& other) {
        if (this != &other)
            CopyWeakRef(&handle, other.handle);
        return *this;
    }
};

struct UnkListener_71005f3ce8 {
    virtual ~UnkListener_71005f3ce8();
    u64 field_0x8;
    u64 field_0x10;
    UnkWeakRef_71005f3ce8 field_0x18;
};

struct UnkRecord_71005f3ce8 : CKraidAttack {
    ~UnkRecord_71005f3ce8() override;
    UnkRecord_71005f3ce8& operator=(const UnkRecord_71005f3ce8& other) asm("_Z13fn_71005f3ce8P20UnkRecord_71005f3ce8PKS_");
    CCharClassKraidBouncingCreaturesAttack* field_0x30;
    s32 field_0x38;
    s32 field_0x3c;
    f32 field_0x40;
    bool field_0x44;
    UnkListener_71005f3ce8 field_0x48;
};

UnkRecord_71005f3ce8& UnkRecord_71005f3ce8::operator=(const UnkRecord_71005f3ce8& other) = default;
