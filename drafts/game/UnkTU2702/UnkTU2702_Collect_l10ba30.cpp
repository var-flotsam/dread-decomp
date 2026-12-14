// Unit 2702: an AI component rebuilds a list of the entries that accept a request. Names and layouts are
// placeholders.
#include "base/CDeviceQueue.h"
#include "types.h"

using base::file::UnkDevice;
using base::file::UnkDeviceList;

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

struct __attribute__((packed, aligned(4))) UnkCollectEntry_l10ba30 {
    UnkCollectRequest_l10ba30* request;
};

struct UnkCollectAI_l10ba30 {
    u8 pad_0x0[0x1618];
    u32 count;                          // 0x1618
    UnkCollectEntry_l10ba30 entries[1];  // 0x161c
};

struct UnkCollectResult_l10ba30 {
    u8 pad_0x0[0x28];
    UnkDeviceList list;  // 0x28
};

bool fn_710110ba30(UnkCollectAI_l10ba30* self, UnkCollectResult_l10ba30* result, u32 arg) {
    result->list.Clear();
    UnkCollectEntry_l10ba30* begin = self->entries;
    for (UnkCollectEntry_l10ba30* it = begin; it != begin + self->count; ++it) {
        UnkCollectRequest_l10ba30* request = it->request;
        if (request->vf_0x58(result, arg)) {
            UnkDevice* device = reinterpret_cast<UnkDevice*>(request);
            result->list.PushBack(device);
        }
    }
    return result->list.count != 0;
}
