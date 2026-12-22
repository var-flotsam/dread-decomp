// Unit 2702: an AI component rebuilds a list of the entries that accept a request. Names and layouts are
// placeholders.
#include "base/UnkSList.h"
#include "types.h"

struct UnkCollectTag_l10ba30;
struct UnkCollectResult_l10ba30;

struct UnkCollectRequest_l10ba30 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual bool vf_0x58(UnkCollectResult_l10ba30* result, u32 arg);
};

#pragma pack(push, 4)
struct UnkCollectEntries_l10ba30 {
    u32 count;                            // 0x0
    UnkCollectRequest_l10ba30* items[1];  // 0x4

    UnkCollectRequest_l10ba30** begin() { return items; }
    UnkCollectRequest_l10ba30** end() { return items + count; }
};
#pragma pack(pop)

struct UnkCollectAI_l10ba30 {
    u8 pad_0x0[0x1618];
    UnkCollectEntries_l10ba30 entries;  // 0x1618
};

struct UnkCollectResult_l10ba30 {
    u8 pad_0x0[0x28];
    base::UnkSList<UnkCollectTag_l10ba30> list;  // 0x28
};

bool fn_710110ba30(UnkCollectAI_l10ba30* self, UnkCollectResult_l10ba30* result, u32 arg) {
    result->list.Clear();
    for (UnkCollectRequest_l10ba30** it = self->entries.begin(); it != self->entries.end(); ++it) {
        UnkCollectRequest_l10ba30* request = *it;
        if (request->vf_0x58(result, arg))
            result->list.PushBack(reinterpret_cast<u64>(request));
    }
    return result->list.count != 0;
}
