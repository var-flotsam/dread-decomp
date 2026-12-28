// Copy assignment of a record: unless it is assigned to itself, copies its plain fields from `other`
// and makes the weak reference at +0x50 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "reflected/CAttack.h"

struct UnkWeakRef_49f0c8 {
    WeakHandle* handle;

    inline UnkWeakRef_49f0c8& operator=(const UnkWeakRef_49f0c8& other) {
        if (this != &other)
            CopyWeakRef(&handle, other.handle);
        return *this;
    }
};

struct UnkListener_49f0c8 {
    virtual ~UnkListener_49f0c8();
    u64 field_0x8;
    u64 field_0x10;
    UnkWeakRef_49f0c8 field_0x18;
};

struct UnkRecord_49f0c8 : CAttack {
    ~UnkRecord_49f0c8() override;
    u64 field_0x28;
    u32 field_0x30;
    UnkListener_49f0c8 field_0x38;
    UnkWeakTarget* field_0x58;
    f32 field_0x60;
};

UnkRecord_49f0c8* fn_710049f0c8(UnkRecord_49f0c8* self, const UnkRecord_49f0c8* other) {
    if (self != other)
        *self = *other;
    return self;
}
