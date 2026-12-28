// CGameManager::CTunableGameManager's unit (tools/tu_map.py unit 2553): winds the game down for a level change:
// quiets the model, render, sound and rumble managers, applies the file device mode, clears the running
// objects, fades the music out and drops the pending file path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/file/CPackManagerDevice.h"
#include "base/file/UnkFileDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleManager.h"
#include "base/snd/CSoundSystem.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkMask.h"
#include "game/UnkModelManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU315.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;

struct UnkSoundSystem_b65a1;
struct UnkOwner_b0188;

char* fn_7100089888(char* p0, u32 p1);

// The object behind g_unk_7101d47330: a list of counted objects at +0x68 and a flag at +0xb14.
struct UnkShutdownCounted {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;
};
struct UnkShutdownNode {
    UnkShutdownCounted* object;
    UnkShutdownNode* next;
};
struct UnkShutdownAllocator {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48(UnkShutdownNode* node);
};
struct UnkShutdownList {
    u32 count;
    UnkShutdownNode* head;
    UnkShutdownNode* tail;
    UnkShutdownAllocator* allocator;

    void Clear() {
        UnkShutdownNode* node = head;
        while (node) {
            UnkShutdownNode* current = node;
            node = node->next;
            if (auto* held = current->object; held && --held->ref_count == 0)
                held->vf_0x10();
            allocator->vf_0x48(current);
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};
struct UnkShutdownOwner {
    u8 pad_0x0[0x68];
    UnkShutdownList field_0x68;
    u8 pad_0x88[0xa8c];
    u8 field_0xb14;
};
static_assert(__builtin_offsetof(UnkShutdownOwner, field_0xb14) == 0xb14, "layout");

// The members of the game manager this function reads that the shared layout leaves as padding.
struct UnkGameManagerShutdownView {
    u8 pad_0x0[0x600];
    u32 field_0x600;
    u32 field_0x604;
    u8 pad_0x608[0x8];
    CFilePathStrId field_0x610;
    u8 pad_0x618[0x1e29];
    u8 field_0x2441;
    u8 field_0x2442;
};

template <class T>
static inline T* Instance(T*& slot, u64 size, void (*construct)(T*)) {
    T* object = slot;
    if (!object) {
        object = static_cast<T*>(AllocateObject(size, 0x3f));
        construct(object);
        slot = object;
    }
    return object;
}

static inline void Assign(CFilePathStrId& dst, const CFilePathStrId& src) {
    if (dst.data == src.data)
        return;
    StringPoolEntry* incoming = src.data;
    StringPool* pool = g_file_path_pool;
    if (incoming != &pool->empty)
        ++incoming->ref_count;
    if (dst.data != &pool->empty) {
        --dst.data->ref_count;
        if (dst.data->ref_count == 0)
            StringPool_Release(pool, dst.data);
    }
    dst.data = incoming;
}

static inline void* MusicManager() {
    void* manager = g_unk_71726bc560;
    if (!manager) {
        manager = AllocateObject(0xf18, 0x3f);
        fn_7100fd3804(manager);
        g_unk_71726bc560 = static_cast<UnkMgr_0xf18*>(manager);
    }
    return manager;
}

// `flag` is passed by every caller and never read here.
void fn_7100e01164(UnkGameManager* self, bool flag) {
    UnkGameManagerShutdownView* view = reinterpret_cast<UnkGameManagerShutdownView*>(self);
    fn_71011aa820(Instance(g_unk_71726b0cd8, 0x1e8, fn_71011a870c));
    fn_7100219210(reinterpret_cast<char*>(g_unk_7101d47300));
    fn_71002191a4(g_unk_7101d47300, 0);
    fn_7100de6ee8(self);
    fn_71002191a4(g_unk_7101d47300, 0);
    fn_7100108030(reinterpret_cast<UnkSoundSystem_b65a1*>(g_unk_7101d4d820), true, true);
    fn_7100073f48(Instance(g_unk_7101d47348, 0x2210, fn_71000733e4), 1, 1);

    switch (view->field_0x604) {
    case 0:
        fn_7100089888(reinterpret_cast<char*>(Instance(g_unk_7101d4d828, 0x1348, fn_71000893a8)), 0);
        break;
    case 1:
        fn_7100089888(reinterpret_cast<char*>(Instance(g_unk_7101d4d828, 0x1348, fn_71000893a8)), 1);
        break;
    case 2:
        fn_7100089894(Instance(g_unk_7101d4d828, 0x1348, fn_71000893a8));
        break;
    }

    fn_7101196bf4(static_cast<UnkOwner_b0188*>(g_unk_7101d47330), false);
    static_cast<UnkShutdownOwner*>(g_unk_7101d47330)->field_0x68.Clear();
    static_cast<UnkShutdownOwner*>(g_unk_7101d47330)->field_0xb14 = 0;
    fn_7100def930(self, view->field_0x600);

    void* music = MusicManager();
    fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(music), UnkMask(2), UnkMaskOf<UnkMusicMaskTag>::All(), 0.2f);
    fn_7100108b1c(g_unk_7101d4d820);
    fn_7100108030(reinterpret_cast<UnkSoundSystem_b65a1*>(g_unk_7101d4d820), true, true);
    fn_7100073f48(Instance(g_unk_7101d47348, 0x2210, fn_71000733e4), 1, 1);
    fn_71002191a4(g_unk_7101d47300, 4);
    fn_7100de6ee8(self);

    if (view->field_0x610.data != &g_file_path_pool->empty) {
        fn_7100e00b48(self);
        Assign(view->field_0x610, g_empty_file_path_id);
    }

    fn_7100089894(Instance(g_unk_7101d4d828, 0x1348, fn_71000893a8));
    fn_710008989c(Instance(g_unk_7101d4d828, 0x1348, fn_71000893a8));
    view->field_0x2441 = 0;
    view->field_0x2442 = 0;
}
