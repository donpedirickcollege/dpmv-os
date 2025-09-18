#ifndef WINDOWS11_UI_H
#define WINDOWS11_UI_H

#include <stdint.h>
#include <stdbool.h>
#include "glassmorphic_ui.h"

#define MAX_TASKBAR_ITEMS 32
#define MAX_VIRTUAL_DESKTOPS 16
#define MAX_NOTIFICATIONS 100
#define MAX_WIDGETS 16
#define MAX_START_MENU_ITEMS 64
#define MAX_QUICK_SETTINGS 12

typedef enum {
    TASKBAR_BOTTOM = 0,
    TASKBAR_TOP = 1,
    TASKBAR_LEFT = 2,
    TASKBAR_RIGHT = 3
} taskbar_position_t;

typedef enum {
    TASKBAR_LEFT_ALIGN = 0,
    TASKBAR_CENTER = 1,
    TASKBAR_RIGHT_ALIGN = 2
} taskbar_alignment_t;

typedef enum {
    WALLPAPER_STATIC = 0,
    WALLPAPER_DYNAMIC = 1,
    WALLPAPER_SLIDESHOW = 2
} wallpaper_mode_t;

typedef enum {
    THEME_LIGHT = 0,
    THEME_DARK = 1,
    THEME_GLASSMORPHIC = 2,
    THEME_HIGH_CONTRAST = 3
} theme_mode_t;

typedef enum {
    NOTIFICATION_INFO = 0,
    NOTIFICATION_WARNING = 1,
    NOTIFICATION_ERROR = 2,
    NOTIFICATION_SUCCESS = 3,
    NOTIFICATION_SYSTEM = 4
} notification_type_t;

typedef enum {
    SIDEBAR_CATEGORY = 0,
    SIDEBAR_LOCATION = 1,
    SIDEBAR_DRIVE = 2,
    SIDEBAR_NETWORK = 3
} sidebar_item_type_t;

typedef struct {
    uint32_t x, y, width, height;
} snap_zone_t;

typedef struct {
    char id[32];
    char name[64];
    char tooltip[128];
    char icon_path[256];
    bool pinned;
    bool active;
    bool visible;
    uint32_t x, width;
    window_t* associated_window;
    void (*callback)(void);
} taskbar_item_t;

typedef struct {
    uint32_t x, y, width, height;
    taskbar_position_t position;
    taskbar_alignment_t alignment;
    bool auto_hide;
    float transparency;
    uint32_t blur_strength;
    uint32_t corner_radius;
    color_t background_color;
    color_t highlight_color;
    color_t active_color;
    taskbar_item_t items[MAX_TASKBAR_ITEMS];
    uint32_t item_count;
    bool separator_after[MAX_TASKBAR_ITEMS];
} taskbar_t;

typedef struct {
    uint32_t x, y, width, height;
    char placeholder[64];
    color_t background_color;
    color_t text_color;
    uint32_t corner_radius;
    bool focused;
    char text[256];
    uint32_t cursor_position;
} search_box_t;

typedef struct {
    uint32_t x, y, width, height;
    bool visible;
    float transparency;
    uint32_t blur_radius;
    uint32_t corner_radius;
    color_t background_color;
    color_t search_background;
    color_t item_hover_color;
    search_box_t search_box;
    void* pinned_apps[24];
    void* recent_files[12];
    void* power_options;
    void* user_profile;
} start_menu_t;

typedef struct {
    bool active;
    uint32_t window_count;
    char name[32];
    window_t* windows[64];
    canvas_t* thumbnail;
} virtual_desktop_t;

typedef struct {
    virtual_desktop_t desktops[MAX_VIRTUAL_DESKTOPS];
    uint32_t desktop_count;
    uint32_t active_desktop;
    uint32_t max_desktops;
    uint32_t switch_animation_duration;
    bool task_view_active;
} virtual_desktop_manager_t;

typedef struct {
    snap_zone_t snap_zones[8];
    uint32_t zone_count;
    bool snap_assist_enabled;
    color_t zone_highlight_color;
    color_t zone_border_color;
    window_t* dragging_window;
    snap_zone_t* active_zone;
} window_snap_manager_t;

typedef struct {
    char title[128];
    char message[512];
    char icon[256];
    notification_type_t type;
    uint64_t timestamp;
    uint32_t duration;
    bool visible;
    color_t color;
    uint32_t id;
} notification_t;

typedef struct {
    uint32_t x, y, width, height;
    bool visible;
    float transparency;
    uint32_t blur_radius;
    uint32_t corner_radius;
    color_t background_color;
    color_t header_color;
    color_t notification_color;
    notification_t notifications[MAX_NOTIFICATIONS];
    uint32_t notification_count;
    void* quick_settings[MAX_QUICK_SETTINGS];
    uint32_t quick_settings_count;
} notification_system_t;

typedef struct {
    char name[64];
    char description[256];
    uint32_t width, height;
    bool enabled;
    void* data;
    void (*render)(canvas_t* canvas, uint32_t x, uint32_t y);
    void (*update)(void);
} widget_t;

typedef struct {
    uint32_t x, y, width, height;
    bool visible;
    float transparency;
    uint32_t blur_radius;
    color_t background_color;
    widget_t widgets[MAX_WIDGETS];
    uint32_t widget_count;
} widgets_panel_t;

typedef struct {
    char name[64];
    char path[512];
    sidebar_item_type_t type;
    char icon[256];
    bool expanded;
    bool selected;
} sidebar_item_t;

typedef struct {
    uint32_t width;
    color_t background_color;
    sidebar_item_t items[32];
    uint32_t item_count;
    uint32_t selected_index;
} explorer_sidebar_t;

typedef struct {
    uint32_t width, height;
    uint32_t min_width, min_height;
    float transparency;
    uint32_t blur_radius;
    uint32_t corner_radius;
    color_t background_color;
    color_t sidebar_color;
    color_t header_color;
    explorer_sidebar_t sidebar;
    char current_path[512];
    void* file_list;
    void* ribbon;
} file_explorer_t;

typedef struct {
    char name[128];
    char description[256];
    char icon[256];
    void (*callback)(void);
} settings_category_t;

typedef struct {
    uint32_t width, height;
    float transparency;
    uint32_t blur_radius;
    uint32_t corner_radius;
    color_t background_color;
    color_t sidebar_color;
    color_t content_color;
    settings_category_t categories[20];
    uint32_t category_count;
    uint32_t selected_category;
    search_box_t search_box;
} settings_app_t;

typedef struct {
    uint32_t width, height;
    wallpaper_mode_t wallpaper_mode;
    theme_mode_t theme;
    color_t accent_color;
    bool rounded_corners;
    bool transparency_enabled;
    bool animations_enabled;
    canvas_t* desktop_canvas;
    canvas_t* wallpaper;
    taskbar_t* taskbar;
    start_menu_t* start_menu;
    widgets_panel_t widgets_panel;
    file_explorer_t file_explorer;
    settings_app_t settings_app;
    void* desktop_icons[32];
    uint32_t icon_count;
} desktop_environment_t;

extern desktop_environment_t desktop_env;
extern taskbar_t win11_taskbar;
extern start_menu_t start_menu;
extern window_snap_manager_t snap_manager;
extern virtual_desktop_manager_t virtual_desktops;
extern notification_system_t notification_center;

void init_windows11_desktop(void);
void init_desktop_environment(void);
void init_windows11_taskbar(void);
void init_start_menu(void);
void init_snap_layouts(void);
void init_virtual_desktops(void);
void init_notification_center(void);
void init_widgets_panel(void);
void init_file_explorer(void);
void init_settings_app(void);

void create_taskbar_items(void);
void create_start_menu_sections(void);
void create_search_box(void);
void create_settings_categories(void);

void render_windows11_desktop(void);
void render_taskbar(void);
void render_start_menu(void);
void render_notification_center(void);
void render_widgets_panel(void);

void load_windows11_wallpapers(void);
void setup_desktop_animations(void);
void start_desktop_compositor(void);

void handle_taskbar_click(uint32_t x, uint32_t y);
void handle_desktop_click(uint32_t x, uint32_t y);
void handle_window_drag(window_t* window, uint32_t x, uint32_t y);

void start_menu_callback(void);
void search_callback(void);
void task_view_callback(void);
void widgets_callback(void);
void teams_callback(void);
void explorer_callback(void);
void browser_callback(void);
void mail_callback(void);
void calculator_callback(void);
void notepad_callback(void);
void settings_callback(void);
void security_callback(void);

void snap_window_to_zone(window_t* window, snap_zone_t* zone);
snap_zone_t* get_snap_zone_at(uint32_t x, uint32_t y);
void show_snap_zones(window_t* window);
void hide_snap_zones(void);

void create_virtual_desktop(void);
void switch_virtual_desktop(uint32_t desktop_index);
void move_window_to_desktop(window_t* window, uint32_t desktop_index);
void show_task_view_interface(void);

void show_notification(const char* title, const char* message, notification_type_t type, uint32_t duration);
void clear_all_notifications(void);
notification_t* create_notification(void);
void add_to_notification_center(notification_t* notification);

void create_weather_widget(void);
void create_news_widget(void);
void create_calendar_widget(void);
void create_to_do_widget(void);
void create_photos_widget(void);
void create_security_widget(void);

void setup_explorer_sidebar(void);
void setup_explorer_ribbon(void);
void setup_explorer_views(void);
void setup_quick_access(void);

void add_taskbar_item(const char* id, const char* name, const char* icon, bool pinned, void (*callback)(void));
void add_taskbar_separator(void);
taskbar_item_t* get_taskbar_item_at(uint32_t x, uint32_t y);

void add_sidebar_item(const char* name, sidebar_item_type_t type, const char* icon);
void add_sidebar_separator(void);

void add_settings_category(const char* name, const char* description, const char* icon, void (*callback)(void));

void animate_start_menu_show(void);
void animate_start_menu_hide(void);
void animate_taskbar_item_click(taskbar_item_t* item);
void animate_window_snap(window_t* window, snap_zone_t* zone);
void animate_desktop_switch(uint32_t from_desktop, uint32_t to_desktop);
void animate_notification_show(notification_t* notification);
void animate_widgets_show(void);
void animate_widgets_hide(void);
void animate_new_desktop_creation(virtual_desktop_t* desktop);
void animate_window_thumbnails(void);

void play_click_sound(void);
void play_notification_sound(notification_type_t type);
void play_window_snap_sound(void);
void play_desktop_switch_sound(void);

void apply_glassmorphic_effect(canvas_t* canvas, color_t background, uint32_t blur_strength, uint32_t corner_radius);
void draw_taskbar_background(canvas_t* canvas);
void draw_taskbar_items(canvas_t* canvas);
void draw_system_tray(canvas_t* canvas);
void draw_taskbar_hover_effects(canvas_t* canvas);
void draw_start_menu_background(canvas_t* canvas);
void draw_pinned_apps(canvas_t* canvas);
void draw_recommended_section(canvas_t* canvas);
void draw_user_profile(canvas_t* canvas);
void draw_power_options(canvas_t* canvas);

void create_desktop_canvas(void);
void load_desktop_icons(void);
void setup_desktop_context_menu(void);
void clear_desktop_canvas(void);
void render_desktop_wallpaper(void);
void render_desktop_icons(void);
void render_open_windows(void);
void render_window_effects(void);
void render_cursor(void);
void present_desktop_frame(void);
void composite_to_desktop(canvas_t* canvas, uint32_t x, uint32_t y);

void setup_search_functionality(search_box_t* search_box);
void focus_search_box(void);
void refresh_widget_data(void);
void update_window_layout(window_t* window);
void hide_inactive_desktop_windows(void);
void show_active_desktop_windows(void);
void show_virtual_desktops(void);

snap_zone_t create_snap_zone(uint32_t x, uint32_t y, uint32_t width, uint32_t height);
void create_quick_settings(void);
void setup_notification_list(void);
void load_pinned_apps(void);
void load_recent_files(void);
void setup_power_options(void);
void setup_user_profile(void);
void setup_settings_navigation(void);

void system_settings_callback(void);
void bluetooth_settings_callback(void);
void network_settings_callback(void);
void personalization_callback(void);
void apps_settings_callback(void);
void accounts_callback(void);
void time_settings_callback(void);
void gaming_callback(void);
void accessibility_callback(void);
void privacy_callback(void);
void update_callback(void);
void dpmv_security_callback(void);

#endif