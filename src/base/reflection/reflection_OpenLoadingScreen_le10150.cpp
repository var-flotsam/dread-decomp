// Unit 2557 (tools/tu_map.py): opens the loading screen. It silences the rumble and the music, picks the loading
// scene's channel for the kind of trip and the best suit the player holds, puts the background up in the mode
// flagged at +0xb8, fades in and starts the trip's music.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDefaultAllocator.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"
#include "base/input/UnkRumbleManager.h"
#include "base/math/CVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/tunable/CTunable.h"
#include "engine/scene/UnkToggle.h"
#include "game/CBossAIComponent.h"
#include "game/CInventoryComponent.h"
#include "game/UnkActor.h"
#include "game/UnkFadeColor.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiFrames.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkItemProperties.h"
#include "game/UnkMask.h"
#include "game/UnkMinimapVec3.h"
#include "game/UnkModeFlags.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU223.h"
#include "game/UnkTU254.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2557.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU286.h"
#include "game/UnkTU287.h"
#include "game/UnkTU315.h"
#include "game/UnkTU441.h"
#include "game/UnkTU58.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game_s2/WeakHandle.h"
#include "reflected/ELoadingScreen.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::math::CVector2D;

struct UnkContainer_71011da0c0;
struct UnkUnit2557Obj;
struct UnkLoadingScreen_le10d80;
void fn_7100fdca28(void* manager, bool);
void fn_71002199b0(UnkRenderManager* self);
void fn_71002199b4(UnkRenderManager* self);
void fn_71011da0c0(UnkContainer_71011da0c0* self, bool flag);
void fn_71011f5e90(UnkGuiFrame* frame);
void fn_7100e10d80(UnkLoadingScreen_le10d80* self);
CFilePathStrId fn_7100ddb4f0(u32 index);

// The view a render node shows its texture through.
struct UnkView_le10150 {
    u8 pad_0x0[0x78];
    void* layer;  // 0x78
    u8 pad_0x80[0x10];
    CVector2D pos;   // 0x90
    CVector2D size;  // 0x98
};
static_assert(__builtin_offsetof(UnkView_le10150, size) == 0x98, "UnkView_le10150 layout");

// The background's scene node.
struct UnkBackground_le10150 {
    u8 pad_0x0[0x18];
    UnkToggle item;  // 0x18
    u8 pad_0x128[0x50];
    UnkView_le10150* view;  // 0x178

    void SetPos(f32 x, f32 y) {
        UnkView_le10150* v = view;
        v->pos.x = x;
        v->pos.y = y;
        ViewChanged(v);
    }
    void SetSize(f32 x, f32 y) {
        UnkView_le10150* v = view;
        v->size.x = x;
        v->size.y = y;
        ViewChanged(v);
    }
    void ViewChanged(UnkView_le10150* v) {
        fn_71001c36c0(reinterpret_cast<UnkMinimapView*>(v), &v->pos, &v->size);
        item.flag_0xfb = true;
    }
};
static_assert(__builtin_offsetof(UnkBackground_le10150, view) == 0x178, "UnkBackground_le10150 layout");

struct UnkFade_le10150 {
    u8 pad_0x0[0x18];
    u8 node[1];  // 0x18
};

struct UnkLoadingScreen_le10150 {
    ELoadingScreen kind;  // which trip is loading
    u8 pad_0x4[0xc];
    WeakHandle* gui;  // 0x10
    u8 pad_0x18[0x8];
    UnkFade_le10150* fade;  // 0x20
    s32 channel;            // 0x28: the loading scene; 0x50 when there is none
    u8 pad_0x2c[0x1bc];
    bool open;  // 0x1e8
};
static_assert(__builtin_offsetof(UnkLoadingScreen_le10150, open) == 0x1e8, "UnkLoadingScreen_le10150 layout");

static inline base::input::UnkRumbleManager* RumbleManager_le10150() {
    base::input::UnkRumbleManager* rumble = g_unk_7101d47348;
    if (!rumble) {
        rumble = static_cast<base::input::UnkRumbleManager*>(AllocateObject(0x2210, 0x3f));
        fn_71000733e4(rumble);
        g_unk_7101d47348 = rumble;
    }
    return rumble;
}

static inline UnkMgr_0xf18* MusicManager_le10150() {
    UnkMgr_0xf18* music = g_unk_71726bc560;
    if (!music) {
        music = static_cast<UnkMgr_0xf18*>(AllocateObject(0xf18, 0x3f));
        fn_7100fd3804(music);
        g_unk_71726bc560 = music;
    }
    return music;
}

static inline UnkStruct_0x128* SceneState_le10150() {
    UnkStruct_0x128* state = g_unk_7101d47320;
    if (!state) {
        state = static_cast<UnkStruct_0x128*>(AllocateObject(0x150, 0x3f));
        fn_7100ef3494(state);
        g_unk_7101d47320 = state;
    }
    return state;
}

static inline bool HasItem_le10150(UnkInventory* inventory, UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return fn_71011428bc(inventory, qid);
}

// The first of a trip's three loading scenes, or the one for the best suit the player holds.
static inline s32 SuitChannel_le10150(s32 first, bool varia, bool gravity, bool hyper) {
    s32 channel = first;
    if (hyper)
        channel = first + 2;
    if (varia)
        channel = first + 1;
    if (gravity)
        channel = first + 2;
    return channel;
}

// The background's node for the texture at `path`, added on layer 3.
static inline UnkBackground_le10150* CreateBackground_le10150(UnkRenderManager* render, const CFilePathStrId& path) {
    UnkQuadNode_ovb0259* created = nullptr;
    fn_710035d9e0(render->field_0x218, &path, &created, &CStrId::Empty());
    fn_7100219ae0(render, reinterpret_cast<UnkSceneNode*>(created), 3);
    return reinterpret_cast<UnkBackground_le10150*>(created);
}

// The text of an id, counted as read.
static inline const CRntString& ReadText_le10150(const CStrId& id) {
    ++id.data->reads;
    return id.data->string;
}

// Plays `name` under `mode` with the default times.
static inline void PlaySong_le10150(UnkMgr_0xf18* music, const CRntString& name, UnkMask mode) {
    fn_7100fd90d8(-1.0f, -1.0f, music, &name, 8, reinterpret_cast<const UnkMusicMode*>(&mode), 0, 0, nullptr);
}

void fn_7100e10150(UnkUnit2557Obj* screen) {
    UnkLoadingScreen_le10150* self = reinterpret_cast<UnkLoadingScreen_le10150*>(screen);
    fn_7100073f48(RumbleManager_le10150(), true, true);
    fn_7100fd7b44(reinterpret_cast<UnkMusicMgr_b0019*>(MusicManager_le10150()), UnkMask(4),
                  UnkMaskOf<UnkMusicMaskTag>::All(), 0.2f);

    CStrId song = CStrId::Empty();
    if (UnkGuiFrame* frame = fn_71011b7a4c(g_unk_717271e8f8, 3))
        fn_71011f5e90(frame);

    bool varia = false;
    bool gravity = false;
    bool hyper = false;
    if (UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100defcd4(g_unk_7101d47310))) {
        if (UnkInventory* inventory = player->field_0x270) {
            varia = HasItem_le10150(inventory, g_unk_717275a498);
            gravity = HasItem_le10150(inventory, g_unk_717275a458);
            hyper = HasItem_le10150(inventory, g_unk_717275a418);
        }
    }
    const bool has_varia = varia;
    const bool has_gravity = gravity;
    const bool has_hyper = hyper;

    switch (self->kind) {
    case ELoadingScreen::E_LOADINGSCREEN_TRAIN_LEFT:
    case ELoadingScreen::E_LOADINGSCREEN_TRAIN_LEFT_AQUA:
        self->channel = SuitChannel_le10150(0xc, has_varia, has_gravity, has_hyper);
        song.ReleaseAndTake(CStrId("train_left_loading", true));
        break;
    case ELoadingScreen::E_LOADINGSCREEN_TRAIN_RIGHT:
    case ELoadingScreen::E_LOADINGSCREEN_TRAIN_RIGHT_AQUA:
        self->channel = SuitChannel_le10150(0xf, has_varia, has_gravity, has_hyper);
        song.ReleaseAndTake(CStrId("train_right_loading", true));
        break;
    case ELoadingScreen::E_LOADINGSCREEN_TELEPORTER:
        self->channel = SuitChannel_le10150(9, has_varia, has_gravity, has_hyper);
        song.ReleaseAndTake(CStrId("teleport_loading", true));
        break;
    case ELoadingScreen::E_LOADINGSCREEN_MAIN_ELEVATOR_UP:
        self->channel = SuitChannel_le10150(0, has_varia, has_gravity, has_hyper);
        song.ReleaseAndTake(CStrId("capsule_up_loading", true));
        break;
    case ELoadingScreen::E_LOADINGSCREEN_MAIN_ELEVATOR_DOWN:
        self->channel = SuitChannel_le10150(0, has_varia, has_gravity, has_hyper);
        song.ReleaseAndTake(CStrId("capsule_down_loading", true));
        break;
    case ELoadingScreen::E_LOADINGSCREEN_ELEVATOR_UP:
        self->channel = SuitChannel_le10150(3, has_varia, has_gravity, has_hyper);
        song.ReleaseAndTake(CStrId("elevator_up_loading", true));
        break;
    case ELoadingScreen::E_LOADINGSCREEN_ELEVATOR_DOWN:
        self->channel = SuitChannel_le10150(6, has_varia, has_gravity, has_hyper);
        song.ReleaseAndTake(CStrId("elevator_down_loading", true));
        break;
    default:
        break;
    }

    if (self->channel != 0x50) {
        fn_7100f003e8(SceneState_le10150(), -30000);
        fn_7100f01838(SceneState_le10150(), self->channel);
    }

    if (!self->gui || !self->gui->target) {
        UnkGuiRoot* root = g_unk_717271e8f8;
        CRntString name("LoadingScreen");
        UnkGuiDisplayObject* object =
            CGUIManager_FindDisplayObjectByPath(root, reinterpret_cast<const char* const*>(&name));
        AssignRef(&self->gui, GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(object)));
    }

    if (g_unk_71727c0708) {
        fn_71002199d8(g_unk_7101d47300, static_cast<UnkItemBase_71011a91c4*>(g_unk_71727c0708), 0);
        g_unk_71727c0708 = nullptr;
    }

    f32 fade_time;
    if (g_unk_71726bc570->field_0xb8) {
        CFilePathStrId path = fn_7100ddb4f0(g_unk_71726bc570->field_0x100 - 1);
        UnkBackground_le10150* background = CreateBackground_le10150(g_unk_7101d47300, path);
        g_unk_71727c0708 = background;
        fn_710020ac34(&background->item, true);
        fn_71001c3770(reinterpret_cast<UnkMinimapView*>(background->view), 1);
        fn_710020ad90(&background->item, -30000);
        fn_710019c564(background->view->layer, 1.0f, 1.0f, 1.0f, 1.0f);
        fn_710020a4c4(&background->item, UnkMinimapVec3(0.0f, 0.0f, 0.0f));
        f32 height = fn_7100132fb0();
        CVector2D scale;
        scale.x = 1.0f;
        scale.y = height;
        fn_710020a5a0(reinterpret_cast<UnkStruct_710020a5a0*>(&background->item), &scale);
        background->SetPos(0.0f, 0.0f);
        background->SetSize(0.78125f, 0.87890625f);
        fade_time = 0.0f;
    } else {
        fade_time = 0.3f;
    }

    fn_7100e10d80(reinterpret_cast<UnkLoadingScreen_le10d80*>(self));
    fn_71011da0c0(reinterpret_cast<UnkContainer_71011da0c0*>(self->gui ? self->gui->target : nullptr), true);
    fn_7100fdca28(MusicManager_le10150(), true);
    fn_71011b6b5c(g_unk_717271e8f8, 0);
    {
        void* node = self->fade->node;
        UnkFadeColor to(0.0f, 0.0f, 0.0f, 1.0f);
        UnkFadeColor from(0.0f, 0.0f, 0.0f, 0.0f);
        fn_7100209968(node, fade_time, &to, &from);
    }
    fn_7100209fec(self->fade->node, true);
    fn_7100219974(g_unk_7101d47300, 1);
    fn_71002199b0(g_unk_7101d47300);
    if (self->channel != 0x50 && song.data != &g_string_pool->empty)
        PlaySong_le10150(MusicManager_le10150(), ReadText_le10150(song),
                         UnkMask(base::reflection::refl_GetZeroValue<0x717274f508>()));
    fn_71002199b4(g_unk_7101d47300);
    fn_71000810b0(100);
    self->open = true;
}
