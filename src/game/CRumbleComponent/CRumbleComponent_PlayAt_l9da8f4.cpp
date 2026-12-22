// CRumbleComponent's unit: starts a rumble at the point the owner's component at +0x228 gives for `name`, or else
// at the owner's position, and records it. Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleManager.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CRumbleComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkHandleTarget.h"
#include "game/UnkTU50.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;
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

void fn_7100072484(char* p0, char* p1);

// A rumble the component started (0x68 bytes): its handle, what it was played from, the name and flags.
struct UnkRumbleRecord_l9da8f4 {
    UnkHandle handle;
    UnkRumbleParams params;
    CStrId name;  // 0x58
    bool field_0x60;
    bool field_0x61;
    bool field_0x62;
};
static_assert(sizeof(UnkRumbleRecord_l9da8f4) == 0x68, "UnkRumbleRecord_l9da8f4 layout");

struct UnkRumbleRecords_l9da8f4 : base::global::CRntVector<UnkRumbleRecord_l9da8f4> {
    UnkRumbleRecord_l9da8f4& Back() {
        u32 n = count;
        UnkRumbleRecord_l9da8f4* end = data + n;
        return n ? end[-1] : *end;
    }
};

struct UnkRumbleRecords;
void fn_71009dbdb8(UnkRumbleRecords* self, u32 count);  // resizes

struct UnkRumbleOwner_l9da8f4 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x228 - 0x68];
    void* field_0x228;
};

struct UnkRumbleComponent_l9da8f4 {
    u8 pad_0x0[0x30];
    UnkRumbleOwner_l9da8f4* owner;  // 0x30
    u8 pad_0x38[0x40 - 0x38];
    u8 field_0x40[8];
    UnkRumbleRecords_l9da8f4 records;  // 0x48
};

// The id table's slot at +0x2128 (UnkGameManagerIdTable has no member for it yet).
struct UnkIdTableSlot2128_l9da8f4 {
    u8 pad_0x0[0x2128];
    CStrId field_0x2128;
};

static inline const CStrId& IdTableSlot2128() {
    return reinterpret_cast<const UnkIdTableSlot2128_l9da8f4&>(GameManagerIdTable()).field_0x2128;
}

// Whether the name is one of the two ids of the table.
static inline bool IsReserved(const CStrId& name) {
    return name == IdTableSlot2128() || name == GameManagerIdTable().field_0xd40;
}

// Adds the record of a started rumble.
static inline void AddRecord(UnkRumbleRecords_l9da8f4& records, const UnkHandle& handle, const UnkRumbleParams& params,
                             const CStrId& name, const bool& a, const bool& b, bool c) {
    fn_71009dbdb8(reinterpret_cast<UnkRumbleRecords*>(&records), records.count + 1);
    UnkRumbleRecord_l9da8f4& r = records.Back();
    r.handle = handle;
    r.params = params;
    r.name = name;
    r.field_0x60 = a;
    r.field_0x61 = b;
    r.field_0x62 = c;
}

UnkHyperBeamEffectHandle fn_71009da8f4(CRumbleComponent* component, const UnkHyperBeamEffectDesc* desc,
                                       const CStrId* name, bool a, bool b, u32 c) {
    UnkRumbleComponent_l9da8f4* self = reinterpret_cast<UnkRumbleComponent_l9da8f4*>(component);
    const UnkRumbleParams* params = reinterpret_cast<const UnkRumbleParams*>(desc);
    if (!fn_710007453c(RumbleManager()))
        return reinterpret_cast<const UnkHyperBeamEffectHandle&>(g_unk_7101d586c0);

    base::math::CVector3D point;
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = 0.0f;
    bool found = false;
    if (name->data != &g_string_pool->empty) {
        void* target = self->owner->field_0x228;
        if (!IsReserved(*name)) {
            u64 key;
            if (target) {
                key = name->data->string.key;
                found = fn_710117364c(target, &key, reinterpret_cast<UnkGrappleAnswer_b50*>(&point));
            }
        }
    }
    if (!found) {
        UnkRumbleOwner_l9da8f4* owner = self->owner;
        point = base::math::CVector3D{owner->x, owner->y, owner->z};
    }

    UnkHandle handle = fn_7100074354(RumbleManager(), params);
    if (handle.target && handle.serial != ~0ull && handle.target->field_0x8 == handle.serial &&
        handle.target->field_0x0) {
        fn_7100072030(handle.target->field_0x0, self->field_0x40);
        void* rumble = handle.target->field_0x8 == handle.serial ? handle.target->field_0x0 : nullptr;
        fn_7100072484(static_cast<char*>(rumble), reinterpret_cast<char*>(&point));
    }
    AddRecord(self->records, handle, *params, *name, a, b, true);
    return reinterpret_cast<const UnkHyperBeamEffectHandle&>(handle);
}
