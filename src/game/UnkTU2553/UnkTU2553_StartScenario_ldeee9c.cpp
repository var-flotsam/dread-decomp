// CGameManager::CTunableGameManager's unit (tools/tu_map.py unit 2553): starts the scenario named at +0x4e8: shows
// the loading screen with its localized name, quiets the previous one, loads its .bmssd file and runs the start-up
// step after loading.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/WideString.h"
#include "base/file/CPackManagerDevice.h"
#include "base/file/UnkFileDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/StringPoolInternals.h"
#include "base/global/timeline/CEvent.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleManager.h"
#include "base/snd/CSoundSystem.h"
#include "game/CActorComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CCameraComponent.h"
#include "game/CScenario.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkMask.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2538.h"
#include "game/UnkTU2544.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2557.h"
#include "game/UnkTU2572.h"
#include "game/UnkTU2733.h"
#include "game/UnkTU2737.h"
#include "game/UnkTU315.h"
#include "game/UnkTU57.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;

struct UnkResourceGroup;

CRntString fn_710006c080(const char32_t* text);
void fn_7100e100f8(UnkLoadingScreen* self, bool shown);
void fn_7100ecb00c(UnkResourceGroup* self);
void fn_7100defe10(UnkGameManager* self);
void fn_7100df026c(UnkGameManager* self, const CFilePathStrId& path);
void fn_7100df0544(UnkGameManager* self, const CFilePathStrId& path);
void fn_7100df19c0(UnkGameManager* self);
void fn_71011a5648(UnkObj_71011a50cc* self);

// The text the language gives for a key.
struct UnkDialogText : UnkGuiText {
    ~UnkDialogText() { fn_7100066e44(this); }
    const u32* Chars() const {
        return reinterpret_cast<const u32*>(reinterpret_cast<const base::WideString*>(this)->characters);
    }
};

// The scenario file's path id, built from its text.
struct UnkStartFile : base::global::FilePathStrIdBase {
    explicit UnkStartFile(const CRntString& path) { fn_710001a270(this, path, true); }
    ~UnkStartFile() { Id().~CFilePathStrId(); }
    CFilePathStrId& Id() { return static_cast<CFilePathStrId&>(static_cast<base::global::FilePathStrIdBase&>(*this)); }
};

// The game's mode (its name at +0x8), the player's handle and the members of the game manager this function uses
// that the shared layout leaves as padding.
struct UnkStartMode {
    void** vtable;
    CRntString name;
    void vf_0xa0() { reinterpret_cast<void (*)(UnkStartMode*)>(vtable[0xa0 / 8])(this); }
};
struct UnkStartActor {
    u8 pad_0x0[0x1a8];
    void* field_0x1a8;
};
struct UnkStartHandle {
    u8 pad_0x0[0x10];
    UnkStartActor* obj;
};
struct UnkGameManagerStartView {
    u8 pad_0x0[0x498];
    UnkStartMode* mode;
    u8 pad_0x4a0[0x18];
    CRntString world;     // 0x4b8
    CRntString scenario;  // 0x4e8
    u8 pad_0x518[0x60];
    bool field_0x578;
    u8 pad_0x579[0x8f];
    UnkGameManagerSub_0x608* field_0x608;
    u8 pad_0x610[0x10];
    CRntString root;  // 0x620
    u8 pad_0x650[0x1408];
    bool field_0x1a58;
    bool field_0x1a59;
    u8 pad_0x1a5a[0x826];
    bool field_0x2280;
    u8 pad_0x2281[0x717];
    UnkStartHandle* field_0x2998;
};
static_assert(__builtin_offsetof(UnkGameManagerStartView, root) == 0x620, "layout");
static_assert(__builtin_offsetof(UnkGameManagerStartView, field_0x2280) == 0x2280, "layout");
static_assert(__builtin_offsetof(UnkGameManagerStartView, field_0x2998) == 0x2998, "layout");

struct UnkTeamManagerFlag {
    u8 pad_0x0[0xf0];
    bool field_0xf0;
};

typedef UnkBufferString<0x100, g_inline_string_256_allocator_vtable> UnkText256;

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

static inline const char* Text(const CRntString& str) {
    return str.data ? str.data : g_empty_text;
}

static inline CRntString Concat(const CRntString& a, const char* b) {
    return CRntString_ConcatCString(&a, b);
}

static inline void Assign(CRntString& dst, const CRntString& src) {
    CRntString_Assign(&dst, &src);
}

// `text` in upper case (ASCII letters only), at most 0xff characters.
static inline UnkText256 UpperCase(const char* text) {
    char upper[0x100];
    upper[0] = 0;
    u32 length = __builtin_strlen(text);
    if (length) {
        for (u32 i = 0; i < length; ++i) {
            char c = text[i];
            upper[i] = (u8)(c - 'a') < 26 ? c - 0x20 : c;
        }
        upper[length] = 0;
    }
    return UnkText256(upper);
}

static inline bool IsViewer(const UnkGameManagerStartView* view) {
    UnkStartMode* mode = view->mode;
    return mode && CRntString_EqualsCString(&mode->name, "VIEWER");
}

void fn_7100deee9c(UnkGameManager* self) {
    UnkGameManagerStartView* view = reinterpret_cast<UnkGameManagerStartView*>(self);
    if (!view->field_0x578)
        fn_7100ecb00c(reinterpret_cast<UnkResourceGroup*>(Instance(g_unk_71727bed88, 0xd8, fn_7100eca4ec)));
    view->field_0x1a58 = true;
    view->field_0x2280 = view->field_0x578;

    bool show = StringBuffer_Differs(reinterpret_cast<char*>(&view->world), "c50_gui") && !IsViewer(view);
    UnkText256 key("#SCENARIO_");
    CRntString_Append(key.Str(), UpperCase(Text(view->scenario)).Str());
    CRntString text = show ? fn_710006c080(reinterpret_cast<const char32_t*>(
                               fn_710119d040(Instance(g_unk_7101d47358, 0x2068, fn_710119c020), CStrId(*key.Str(), true))
                                   .Chars()))
                           : CRntString::Empty();

    if (view->field_0x2998)
        if (UnkStartActor* player = view->field_0x2998->obj)
            if (player->field_0x1a8)
                fn_71011a2a24(self->field_0x608, player);
    fn_7100e100f8(Instance(g_unk_7101d47380, 0x220, fn_7100e0f89c), show);
    fn_7100108030(reinterpret_cast<UnkSoundSystem_b65a1*>(g_unk_7101d4d820), true, false);
    fn_7100073f48(Instance(g_unk_7101d47348, 0x2210, fn_71000733e4), false, false);

    const CRntString& scenario = view->scenario;
    if (!self->field_0x608)
        fn_7100fd7b44(static_cast<UnkMusicMgr_b0019*>(
                          Instance(reinterpret_cast<void*&>(g_unk_71726bc560), 0xf18, fn_7100fd3804)),
                      UnkMask(2), UnkMaskOf<UnkMusicMaskTag>::All(), 0.2f);
    if (self->field_0x608)
        fn_7100defe10(self);
    if (view->mode)
        view->mode->vf_0xa0();
    if (!CRntString_Contains(&scenario, "bossrush"))
        fn_7100dcc2cc(reinterpret_cast<UnkRush_b0195*>(g_unk_71726bc570));

    CRntString path("maps/levels/");
    Assign(path, Concat(Concat(Concat(Concat(Concat(Concat(CRntString_ConcatCStringFirst(Text(view->root), &path),
                                                           Text(view->world)),
                                                    "/"),
                                             Text(view->scenario)),
                                      "/"),
                               Text(view->scenario)),
                        ".bmssd"));
    Assign(path, CRntString_ConcatCStringFirst(Text(view->root), &path));
    UnkStartFile file(path);
    fn_7100df026c(self, file.Id());
    fn_710008989c(Instance(g_unk_7101d4d828, 0x1348, fn_71000893a8));
    if (!IsViewer(view)) {
        if (UnkGameManagerCameraEntity* target = fn_7100decab0(self)) {
            if (CCameraComponent* camera = target->field_0x248) {
                fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(camera), true);
                fn_71010e21f0(camera);
                fn_71010e51e4(camera);
            }
        }
    }
    fn_71011a5648(Instance(g_unk_71727bc260, 0x98, fn_71011a50cc));
    fn_7100df0544(self, file.Id());
    fn_71002191a4(g_unk_7101d47300, 3);
    reinterpret_cast<UnkTeamManagerFlag*>(Instance(g_unk_71726b2398, 0x108, fn_71011a664c))->field_0xf0 = false;
    fn_71011a710c(Instance(g_unk_71726b2398, 0x108, fn_71011a664c));
    fn_710008989c(Instance(g_unk_7101d4d828, 0x1348, fn_71000893a8));
    view->field_0x1a58 = false;
    view->field_0x1a59 = true;
    fn_7100df19c0(self);
    view->field_0x1a59 = false;
    view->field_0x578 = false;
}
