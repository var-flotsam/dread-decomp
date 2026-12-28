// CRumbleComponent's unit (its reflection is src/reflection/CRumbleComponent.cpp): the component
// that plays controller rumbles through the rumble manager (base/input/UnkRumbleManager.h) and
// keeps a record of each one it started.
// Holds fn_71009dacbc (start a rumble).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleManager.h"
#include "game/CRumbleComponent.h"
#include "game/UnkHandle.h"
#include "game/UnkHandleTarget.h"
#include "game/UnkTU50.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;
using base::input::UnkRumbleManager;

// The rumble manager, created on first use.

static inline UnkRumbleManager* RumbleManager() {
    if (!g_unk_7101d47348) {
        UnkRumbleManager* m = static_cast<UnkRumbleManager*>(AllocateObject(sizeof(UnkRumbleManager), 0x3f));
        fn_71000733e4(m);
        g_unk_7101d47348 = m;
    }
    return g_unk_7101d47348;
}

// The rumble's file: a CFilePathStrId assigned as CStrId is (on the file-path pool).
struct UnkRumbleParamsPath : CFilePathStrId {
    UnkRumbleParamsPath& operator=(const UnkRumbleParamsPath& other) {
        if (data != other.data) {
            StringPoolEntry* d = other.data;
            StringPool* pool = g_file_path_pool;
            if (d != &pool->empty)
                ++d->ref_count;
            if (data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0)
                    StringPool_Release(pool, data);
            }
            data = d;
        }
        return *this;
    }
};

// Two of its members have a user-written assignment: three words copied one by one, and a single
// 8-byte word. The fields around them are copied as blocks.
struct UnkRumbleWords3 {
    u32 x, y, z;
    UnkRumbleWords3& operator=(const UnkRumbleWords3& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

struct UnkRumbleWord {
    u64 value;
    UnkRumbleWord& operator=(const UnkRumbleWord& o) {
        value = o.value;
        return *this;
    }
};

// What a rumble is played from (0x48 bytes): its file and settings.
struct UnkRumbleParams {
    UnkRumbleParamsPath path;
    u64 field_0x8;
    u32 field_0x10;
    UnkRumbleWords3 field_0x14;
    UnkRumbleWord field_0x20;
    u64 field_0x28;
    u64 field_0x30;
    u64 field_0x38;
    u16 field_0x40;
};

// A rumble the component started (0x68 bytes): its handle, what it was played from and two flags.
struct UnkRumbleRecord {
    UnkHandle handle;
    UnkRumbleParams params;
    u8 unk_0x58[8];
    bool field_0x60;
    bool field_0x61;
    bool field_0x62;
};
static_assert(sizeof(UnkRumbleRecord) == 0x68, "UnkRumbleRecord layout");

struct UnkRumbleRecords : base::global::CRntVector<UnkRumbleRecord> {
    UnkRumbleRecord& Back() {
        u32 n = count;
        UnkRumbleRecord* end = data + n;
        return n ? end[-1] : *end;
    }
};

struct CRumbleComponent {
    u8 unk_0x0[0x40];
    u8 field_0x40[8];
    UnkRumbleRecords records;  // 0x48
};

// Starts a rumble when the manager is enabled, hands it the component's field at +0x40 and records
// it with the two flags; returns its handle (the null handle when disabled). The callers pass a third flag
// that it does not read.
UnkHandle fn_71009dacbc(CRumbleComponent* self, const UnkRumbleParams* params, bool a, bool b, bool unused) {
    if (!fn_710007453c(RumbleManager()))
        return g_unk_7101d586c0;
    UnkHandle handle = fn_7100074354(RumbleManager(), params);
    if (handle.target && handle.serial != ~0ull && handle.target->field_0x8 == handle.serial &&
        handle.target->field_0x0)
        fn_7100072030(handle.target->field_0x0, self->field_0x40);
    fn_71009dbdb8(&self->records, self->records.count + 1);
    UnkRumbleRecord& r = self->records.Back();
    r.handle = handle;
    r.params = *params;
    r.field_0x60 = a;
    r.field_0x61 = b;
    r.field_0x62 = false;
    return handle;
}
