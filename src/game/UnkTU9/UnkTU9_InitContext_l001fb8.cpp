// Unit 9: the constructor of the debug UI's context (Dear ImGui's, docs/references.md): its
// input and output block (window size, frame time, file names, key map, allocator hooks), its style
// (fn_71000026cc), its lists and its overlay draw list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <stdlib.h>
#include <string.h>

#include "types.h"

struct UnkTunables_l0026cc;
void fn_71000026cc(UnkTunables_l0026cc* self);
struct UnkPoseBuffer_l002e74;
void fn_7100002e74(UnkPoseBuffer_l002e74* self);
struct UnkBlendState_ovb0003;
void fn_7100003448(UnkBlendState_ovb0003* self);
// The default clipboard and input-method hooks (defined in this unit).
__attribute__((visibility("hidden"))) u64 fn_7100002b10();
__attribute__((visibility("hidden"))) char* fn_7100002b30(char* p0, char* p1);
__attribute__((visibility("hidden"))) void fn_7100002bd0();

// The default font atlas.
__attribute__((visibility("hidden"))) extern u8 g_unk_7101d477a8[];

struct UnkVec2_l001fb8 {
    f32 x;
    f32 y;
    UnkVec2_l001fb8() : x(0.0f), y(0.0f) {}
    UnkVec2_l001fb8(f32 x_, f32 y_) : x(x_), y(y_) {}
};

struct UnkRect_l001fb8 {
    UnkVec2_l001fb8 min;
    UnkVec2_l001fb8 max;
    UnkRect_l001fb8() : min(3.4028235e+38f, 3.4028235e+38f), max(-3.4028235e+38f, -3.4028235e+38f) {}
};

struct UnkVector_l001fb8 {
    s32 size;
    s32 capacity;
    void* data;
    UnkVector_l001fb8() : size(0), capacity(0), data(nullptr) {}
};

// The input and output block.
struct UnkIO_l001fb8 {
    UnkVec2_l001fb8 display_size;     // 0x0
    f32 delta_time;                   // 0x8
    f32 ini_saving_rate;              // 0xc
    const char* ini_filename;         // 0x10
    const char* log_filename;         // 0x18
    f32 double_click_time;            // 0x20
    f32 double_click_max_distance;    // 0x24
    f32 drag_threshold;               // 0x28
    s32 key_map[19];                  // 0x2c
    f32 key_repeat_delay;             // 0x78
    f32 key_repeat_rate;              // 0x7c
    void* user_data;                  // 0x80
    void* fonts;                      // 0x88
    f32 font_scale;                   // 0x90
    void* font_default;               // 0x98
    UnkVec2_l001fb8 framebuffer_scale;  // 0xa0
    u8 pad_0xa8[0x18];                // the visible area and the platform's habits
    void* render_draw_lists;
    u64 (*get_clipboard)();           // 0xc8
    char* (*set_clipboard)(char*, char*);  // 0xd0
    void* clipboard_user_data;
    void* (*alloc)(size_t);           // 0xe0
    void (*free)(void*);              // 0xe8
    void (*set_ime_position)();       // 0xf0
    u8 pad_0xf8[0x8];
    UnkVec2_l001fb8 mouse_pos;        // 0x100
    u8 pad_0x108[0x254];
    UnkVec2_l001fb8 mouse_pos_prev;   // 0x35c
    u8 pad_0x364[0x54];
    f32 mouse_down_duration[5];       // 0x3b8
    f32 mouse_down_duration_prev[5];  // 0x3cc
    u8 pad_0x3e0[0x14];
    f32 keys_down_duration[512];      // 0x3f4
    f32 keys_down_duration_prev[512];  // 0xbf4
    u8 pad_0x13f4[0x4];

    UnkIO_l001fb8() {
        memset(static_cast<void*>(this), 0, sizeof(*this));
        display_size = UnkVec2_l001fb8(-1.0f, -1.0f);
        delta_time = 1.0f / 60.0f;
        ini_saving_rate = 5.0f;
        ini_filename = "imgui.ini";
        log_filename = "imgui_log.txt";
        fonts = g_unk_7101d477a8;
        font_scale = 1.0f;
        font_default = nullptr;
        framebuffer_scale = UnkVec2_l001fb8(1.0f, 1.0f);
        mouse_pos = UnkVec2_l001fb8(-1.0f, -1.0f);
        mouse_pos_prev = UnkVec2_l001fb8(-1.0f, -1.0f);
        double_click_time = 0.30f;
        double_click_max_distance = 6.0f;
        drag_threshold = 6.0f;
        for (s32 i = 0; i < 5; i++)
            mouse_down_duration[i] = mouse_down_duration_prev[i] = -1.0f;
        for (s32 i = 0; i < 512; i++)
            keys_down_duration[i] = keys_down_duration_prev[i] = -1.0f;
        for (s32 i = 0; i < 19; i++)
            key_map[i] = -1;
        key_repeat_delay = 0.250f;
        key_repeat_rate = 0.050f;
        user_data = nullptr;
        render_draw_lists = nullptr;
        alloc = malloc;
        free = ::free;
        get_clipboard = fn_7100002b10;
        set_clipboard = fn_7100002b30;
        clipboard_user_data = nullptr;
        set_ime_position = fn_7100002bd0;
    }
};
static_assert(sizeof(UnkIO_l001fb8) == 0x13f8, "layout");

struct UnkStyle_l001fb8 {
    u8 data[0x330];
    UnkStyle_l001fb8() { fn_71000026cc(reinterpret_cast<UnkTunables_l0026cc*>(this)); }
};

// What one frame has to draw.
struct UnkDrawData_l001fb8 {
    bool valid;
    void* lists;
    s32 list_count;
    s32 vertex_count;
    s32 index_count;

    UnkDrawData_l001fb8() {
        valid = false;
        lists = nullptr;
        list_count = vertex_count = index_count = 0;
    }
};

struct UnkDrawList_l001fb8 {
    UnkVector_l001fb8 commands;
    UnkVector_l001fb8 indices;
    UnkVector_l001fb8 vertices;
    const char* owner_name;  // 0x30
    u32 next_vertex;
    void* vertex_write;
    void* index_write;
    UnkVector_l001fb8 clip_rects;  // 0x50
    UnkVector_l001fb8 textures;
    UnkVector_l001fb8 path;
    s32 current_channel;
    s32 channel_count;
    UnkVector_l001fb8 channels;  // 0x88

    UnkDrawList_l001fb8() {
        owner_name = nullptr;
        fn_7100002e74(reinterpret_cast<UnkPoseBuffer_l002e74*>(this));
    }
};
static_assert(sizeof(UnkDrawList_l001fb8) == 0x98, "layout");

struct UnkCursorImage_l001fb8 {
    s32 type;
    UnkVec2_l001fb8 hot_offset;
    UnkVec2_l001fb8 size;
    UnkVec2_l001fb8 uv_min[2];
    UnkVec2_l001fb8 uv_max[2];
};

struct UnkTextEdit_l001fb8 {
    u64 data[0x19d];
    UnkTextEdit_l001fb8() { memset(static_cast<void*>(this), 0, sizeof(*this)); }
};

struct UnkFont_l001fb8 {
    u64 data[0xe];
    UnkFont_l001fb8() { fn_7100003448(reinterpret_cast<UnkBlendState_ovb0003*>(this)); }
};

struct UnkContext_l001fb8 {
    bool initialized;
    UnkIO_l001fb8 io;        // 0x8
    UnkStyle_l001fb8 style;  // 0x1400
    void* font;              // 0x1730
    f32 font_size;
    f32 font_base_size;
    UnkVec2_l001fb8 white_pixel_uv;

    f32 time;  // 0x1748
    s32 frame_count;
    s32 last_frame_ended;
    s32 last_frame_rendered;
    UnkVector_l001fb8 windows;  // 0x1758
    UnkVector_l001fb8 window_sort_buffer;
    void* current_window;
    UnkVector_l001fb8 window_stack;
    void* focused_window;  // 0x1790
    void* hovered_window;
    void* hovered_root_window;
    u32 hovered_id;
    bool hovered_id_allow_overlap;
    u32 previous_hovered_id;
    u32 active_id;
    u32 previous_active_id;
    bool active_id_is_alive;
    bool active_id_is_new;
    bool active_id_allow_overlap;
    UnkVec2_l001fb8 active_id_click_offset;  // 0x17c0
    void* active_id_window;
    void* moved_window;
    u32 moved_window_id;
    UnkVector_l001fb8 settings;  // 0x17e0
    f32 settings_dirty_timer;
    UnkVector_l001fb8 color_modifiers;
    UnkVector_l001fb8 style_modifiers;
    UnkVector_l001fb8 font_stack;
    UnkVector_l001fb8 open_popups;
    UnkVector_l001fb8 current_popups;

    // What the next window or tree node gets.
    UnkVec2_l001fb8 next_position;  // 0x1848
    UnkVec2_l001fb8 next_size;
    UnkVec2_l001fb8 next_content_size;
    bool next_collapsed;
    s32 next_position_condition;
    s32 next_size_condition;
    s32 next_content_size_condition;
    s32 next_collapsed_condition;
    UnkRect_l001fb8 next_size_limits;  // 0x1874
    void* next_size_callback;
    void* next_size_callback_user_data;
    bool next_focus;
    bool field_0x1899;
    bool next_tree_node_open;
    s32 next_tree_node_condition;

    UnkDrawData_l001fb8 draw_data;  // 0x18a0
    UnkVector_l001fb8 draw_lists[3];
    f32 modal_darkening;
    UnkDrawList_l001fb8 overlay;  // 0x18f8
    s32 cursor;
    UnkCursorImage_l001fb8 cursor_images[7];

    UnkTextEdit_l001fb8 text_edit;  // 0x1b00
    UnkFont_l001fb8 password_font;
    u32 scalar_as_text_id;
    UnkVector_l001fb8 color_edit_modes;
    f32 drag_value;  // 0x2870
    UnkVec2_l001fb8 last_drag_delta;
    f32 drag_speed_ratio;
    f32 drag_slow_scale;
    f32 drag_fast_scale;
    UnkVec2_l001fb8 scrollbar_click_offset;
    char tooltip[1024];
    char* private_clipboard;
    UnkVec2_l001fb8 ime_position_request;  // 0x2c98
    UnkVec2_l001fb8 ime_position;

    bool log_enabled;  // 0x2ca8
    void* log_file;
    void* log_clipboard;
    s32 log_start_depth;
    s32 log_auto_expand_depth;

    f32 frame_times[120];  // 0x2cc8
    s32 frame_time_index;
    f32 frame_time_sum;
    s32 capture_mouse_next_frame;
    s32 capture_keyboard_next_frame;
    char scratch[1024 * 3 + 1];  // 0x2eb8

    UnkContext_l001fb8();
};
static_assert(__builtin_offsetof(UnkContext_l001fb8, focused_window) == 0x1790, "layout");
static_assert(__builtin_offsetof(UnkContext_l001fb8, next_size_limits) == 0x1874, "layout");
static_assert(__builtin_offsetof(UnkContext_l001fb8, overlay) == 0x18f8, "layout");
static_assert(__builtin_offsetof(UnkContext_l001fb8, text_edit) == 0x1b00, "layout");
static_assert(__builtin_offsetof(UnkContext_l001fb8, drag_value) == 0x2870, "layout");
static_assert(__builtin_offsetof(UnkContext_l001fb8, log_enabled) == 0x2ca8, "layout");
static_assert(__builtin_offsetof(UnkContext_l001fb8, scratch) == 0x2eb8, "layout");

UnkContext_l001fb8::UnkContext_l001fb8() {
    initialized = false;
    font = nullptr;
    font_size = font_base_size = 0.0f;
    white_pixel_uv = UnkVec2_l001fb8(0.0f, 0.0f);

    time = 0.0f;
    frame_count = 0;
    last_frame_ended = last_frame_rendered = -1;
    current_window = nullptr;
    focused_window = nullptr;
    hovered_window = nullptr;
    hovered_root_window = nullptr;
    hovered_id = 0;
    hovered_id_allow_overlap = false;
    previous_hovered_id = 0;
    active_id = 0;
    previous_active_id = 0;
    active_id_is_alive = false;
    active_id_is_new = false;
    active_id_allow_overlap = false;
    active_id_click_offset = UnkVec2_l001fb8(-1.0f, -1.0f);
    active_id_window = nullptr;
    moved_window = nullptr;
    moved_window_id = 0;
    settings_dirty_timer = 0.0f;

    next_position = UnkVec2_l001fb8(0.0f, 0.0f);
    next_size = UnkVec2_l001fb8(0.0f, 0.0f);
    next_collapsed = false;
    next_position_condition = 0;
    next_size_condition = 0;
    next_content_size_condition = 0;
    next_collapsed_condition = 0;
    next_size_limits = UnkRect_l001fb8();
    next_size_callback = nullptr;
    next_size_callback_user_data = nullptr;
    next_focus = false;
    field_0x1899 = false;
    next_tree_node_open = false;
    next_tree_node_condition = 0;

    scalar_as_text_id = 0;
    drag_value = 0.0f;
    last_drag_delta = UnkVec2_l001fb8(0.0f, 0.0f);
    drag_speed_ratio = 0.01f;
    drag_slow_scale = 0.01f;
    drag_fast_scale = 10.0f;
    scrollbar_click_offset = UnkVec2_l001fb8(0.0f, 0.0f);
    memset(tooltip, 0, sizeof(tooltip));
    private_clipboard = nullptr;
    ime_position_request = ime_position = UnkVec2_l001fb8(-1.0f, -1.0f);

    modal_darkening = 0.0f;
    overlay.owner_name = "##Overlay";
    cursor = 0;
    memset(static_cast<void*>(cursor_images), 0, sizeof(cursor_images));

    log_enabled = false;
    log_file = nullptr;
    log_clipboard = nullptr;
    log_start_depth = 0;
    log_auto_expand_depth = 2;

    memset(frame_times, 0, sizeof(frame_times));
    frame_time_index = 0;
    frame_time_sum = 0.0f;
    capture_mouse_next_frame = capture_keyboard_next_frame = -1;
    memset(scratch, 0, sizeof(scratch));
}

// The constructor under its address's name: for Clang 9, the matching compiler, an alias of its
// symbol; for a newer Clang (the port's) a function that runs it.
#if defined(__clang__) && __clang_major__ <= 9
void fn_7100001fb8(UnkContext_l001fb8*) __attribute__((alias("_ZN18UnkContext_l001fb8C1Ev")));
#else
void fn_7100001fb8(UnkContext_l001fb8* self) {
    new (self) UnkContext_l001fb8();
}
#endif
