// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0xa0 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "reflected/CChozoCommanderAirAttack.h"

struct UnkWeakRef_42a63c {
    WeakHandle* handle;

    inline UnkWeakRef_42a63c& operator=(const UnkWeakRef_42a63c& other) {
        if (this != &other)
            CopyWeakRef(&handle, other.handle);
        return *this;
    }
};

struct UnkListener_42a63c {
    virtual ~UnkListener_42a63c();
    u64 field_0x8;
    u64 field_0x10;
    UnkWeakRef_42a63c field_0x18;
};

struct UnkRecord_42a63c : CChozoCommanderAirAttack {
    ~UnkRecord_42a63c() override;
    UnkRecord_42a63c& operator=(const UnkRecord_42a63c& other) asm("_Z13fn_710042a63cP16UnkRecord_42a63cPKS_");
    u64 field_0x50;
    s32 field_0x58;
    void* field_0x60;
    bool field_0x68;
    f32 field_0x6c;
    f32 field_0x70;
    f32 field_0x74;
    f32 field_0x78;
    f32 field_0x7c;
    f32 field_0x80;
    UnkListener_42a63c field_0x88;
    bool field_0xa8;
    u32 field_0xac;
};

UnkRecord_42a63c& UnkRecord_42a63c::operator=(const UnkRecord_42a63c& other) = default;
