// Unit 2702 (CAIComponent): builds a request from a spec (its owner, other object and nine settings,
// kind -1, flags 0x38) and hands it with the spec's target to fn_7101100e04. Names and layouts are placeholders.
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkTakumakuRequest;
struct UnkTakumakuSettings;

struct UnkSettingsBlock_l100d0c {
    u32 values[9];
};

struct UnkSettings_l100d0c {
    s32 kind;
    UnkSettingsBlock_l100d0c block;  // 0x4
    u32 field_0x28;
    u32 flags;  // 0x2c

    UnkSettings_l100d0c() = default;
    explicit UnkSettings_l100d0c(UnkSettingsBlock_l100d0c block_)
        : kind(-1), block(block_), field_0x28(0), flags(0x38) {}
};

// A counted reference; dropping the last count calls the object's vf_0x10.
struct UnkRef_l100d0c {
    UnkRefObject* p;

    ~UnkRef_l100d0c() {
        if (UnkRefObject* held = p; held && --held->ref_count == 0)
            held->vf_0x10();
    }
};

struct UnkRequest_l100d0c {
    UnkRef_l100d0c owner;
    UnkRef_l100d0c other;
    UnkSettings_l100d0c settings;  // 0x10
    u32 field_0x40;
};

struct UnkSpec_l100d0c {
    u8 pad_0x0[0x10];
    WeakHandle* target;  // 0x10
    u8 pad_0x18[0x48];
    UnkWeakTarget* owner;  // 0x60
    u8 pad_0x68[0x4];
    UnkSettingsBlock_l100d0c block;  // 0x6c
    u8 pad_0x90[0x8];
    UnkWeakTarget* other;  // 0x98
};
static_assert(__builtin_offsetof(UnkSpec_l100d0c, other) == 0x98, "other");

struct UnkRequester_l100d0c;
struct UnkRequestArg_l100d0c;

void fn_71006d4d4c(UnkTakumakuRequest* self, UnkWeakTarget* owner, const UnkTakumakuSettings* src,
                   UnkWeakTarget* other);
void fn_7101100e04(UnkRequester_l100d0c* self, UnkWeakTarget* target, UnkRequest_l100d0c* request,
                   UnkRequestArg_l100d0c* arg);

void fn_7101100d0c(UnkRequester_l100d0c* self, UnkSpec_l100d0c* spec, UnkRequestArg_l100d0c* arg) {
    UnkSettings_l100d0c settings(spec->block);
    UnkRequest_l100d0c request;
    fn_71006d4d4c(reinterpret_cast<UnkTakumakuRequest*>(&request), spec->owner,
                  reinterpret_cast<const UnkTakumakuSettings*>(&settings), spec->other);
    WeakHandle* handle = spec->target;
    fn_7101100e04(self, handle ? handle->target : nullptr, &request, arg);
}
