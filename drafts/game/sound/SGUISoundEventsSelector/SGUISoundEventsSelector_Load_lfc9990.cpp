// sound::SGUISoundEventsSelector's unit (tools/tu_map.py unit 2625): loads the GUI sound events
// resource ("system/snd/guisoundevents") through the sound manager, or builds it when the manager has
// none. Names and layouts are placeholders.
#include "base/UnkResKey.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/StrIdInline.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2527.h"
#include "types.h"

using base::global::CFilePathStrId;

// A counted reference to a resource; assignment takes its source by value.
struct UnkSoundRef_lfc9990 {
    base::core::CAsset* ptr;

    UnkSoundRef_lfc9990() : ptr(nullptr) {}
    UnkSoundRef_lfc9990(const UnkSoundRef_lfc9990& other) : ptr(other.ptr) {
        if (ptr)
            ++ptr->ref_count;
    }
    UnkSoundRef_lfc9990& operator=(UnkSoundRef_lfc9990 other) {
        if (ptr != other.ptr) {
            base::core::CAsset* p = other.ptr;
            if (p)
                ++p->ref_count;
            base::core::CAsset* old = ptr;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            ptr = p;
        }
        return *this;
    }
    ~UnkSoundRef_lfc9990() {
        if (ptr && --ptr->ref_count == 0)
            fn_710001737c(ptr);
    }
};

// The resource loader the sound manager keeps at +8.
struct UnkSoundLoader_lfc9990 {
    virtual void vf_0x0();
    virtual UnkSoundRef_lfc9990 Load(const UnkResKey* key, u32 kind, void* a);
};

struct UnkSoundManagerView_lfc9990 {
    u8 pad_0x0[0x8];
    u8 loader[0x8];  // 0x8

    UnkSoundLoader_lfc9990* Loader() { return reinterpret_cast<UnkSoundLoader_lfc9990*>(loader); }
};

struct UnkSoundEventsOwner_lfc9990 {
    u8 pad_0x0[0x38];
    base::core::CAsset* resource;  // 0x38

    void SetResource(base::core::CAsset* p) {
        if (resource != p) {
            if (p)
                ++p->ref_count;
            base::core::CAsset* old = resource;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            resource = p;
        }
    }
};

base::core::CAsset* fn_71010232cc(UnkResKey key);

static inline const CFilePathStrId& AsPath(const UnkResPathId& id) {
    return reinterpret_cast<const CFilePathStrId&>(id);
}

void fn_7100fc9990(UnkSoundEventsOwner_lfc9990* self) {
    UnkResKey key(reinterpret_cast<const UnkResType*>(g_unk_71727ba230)->name,
                  CFilePathStrId(base::global::StrIdInline(), "system/snd/guisoundevents", true));
    UnkSoundRef_lfc9990 resource;
    {
        UnkSoundRef_lfc9990 loaded =
            reinterpret_cast<UnkSoundManagerView_lfc9990*>(g_unk_7101d47318)->Loader()->Load(&key, 0xb, nullptr);
        resource = loaded;
    }
    self->SetResource(resource.ptr);
    if (!self->resource)
        self->SetResource(fn_71010232cc(UnkResKey(key.type, AsPath(key.path))));
}
