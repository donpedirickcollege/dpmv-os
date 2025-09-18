#ifndef THEME_SYSTEM_H
#define THEME_SYSTEM_H

#include <stdint.h>
#include <stdbool.h>
#include "glassmorphic_ui.h"

#define MAX_THEMES 20
#define MAX_WALLPAPERS 50
#define MAX_COLOR_SCHEMES 15

typedef enum {
    THEME_LIGHT = 0,
    THEME_DARK = 1,
    THEME_GLASSMORPHIC = 2,
    THEME_HIGH_CONTRAST = 3,
    THEME_CUSTOM = 4
} theme_type_t;

typedef enum {
    WALLPAPER_STATIC = 0,
    WALLPAPER_DYNAMIC = 1,
    WALLPAPER_ANIMATED = 2,
    WALLPAPER_SLIDESHOW = 3
} wallpaper_type_t;

typedef struct {
    char name[64];
    theme_type_t type;
    color_t accent_color;
    color_t background_color;
    color_t foreground_color;
    color_t window_background;
    color_t taskbar_background;
    color_t menu_background;
    color_t button_background;
    color_t button_hover;
    color_t button_pressed;
    color_t text_primary;
    color_t text_secondary;
    color_t text_muted;
    color_t border_color;
    color_t shadow_color;
    color_t highlight_color;
    color_t selection_color;
    color_t focus_color;
    bool transparency_enabled;
    bool blur_enabled;
    bool animations_enabled;
    bool rounded_corners;
} theme_t;

typedef struct {
    char name[64];
    color_t primary_color;
    color_t secondary_color;
    color_t tertiary_color;
} color_scheme_t;

typedef struct {
    char name[128];
    char file_path[256];
    wallpaper_type_t type;
    bool loaded;
    canvas_t* canvas;
    uint32_t animation_frame;
    uint32_t animation_frames;
    uint64_t last_frame_time;
    void* animation_data;
} wallpaper_t;

typedef struct {
    theme_t themes[MAX_THEMES];
    uint32_t theme_count;
    uint32_t active_theme;
    color_scheme_t color_schemes[MAX_COLOR_SCHEMES];
    uint32_t color_scheme_count;
    bool auto_dark_mode;
    bool high_contrast;
    bool reduced_motion;
    bool transparency_enabled;
    bool blur_enabled;
    bool animations_enabled;
    bool rounded_corners_enabled;
    color_t accent_color;
    color_t background_color;
    color_t foreground_color;
} theme_engine_t;

typedef struct {
    wallpaper_t wallpapers[MAX_WALLPAPERS];
    uint32_t wallpaper_count;
    uint32_t current_wallpaper;
    bool slideshow_enabled;
    uint32_t slideshow_interval;
    bool dynamic_wallpaper_enabled;
    uint64_t last_change_time;
    void* slideshow_timer;
} wallpaper_system_t;

extern theme_engine_t theme_engine;
extern wallpaper_system_t wallpaper_system;
extern color_scheme_t active_color_scheme;

void init_theme_system(void);
void init_theme_engine(void);
void init_wallpaper_system(void);

void load_default_themes(void);
void create_theme(const char* name, theme_type_t type, color_t accent, color_t background, color_t foreground, bool transparency, bool blur, bool animations);
void generate_theme_colors(theme_t* theme);

void load_color_schemes(void);
void create_color_scheme(const char* name, color_t primary, color_t secondary, color_t tertiary);

void load_default_wallpapers(void);
void add_wallpaper(const char* name, const char* path, wallpaper_type_t type);
bool load_wallpaper_file(wallpaper_t* wallpaper);
bool load_static_wallpaper(wallpaper_t* wallpaper);
bool load_animated_wallpaper(wallpaper_t* wallpaper);

void apply_theme(uint32_t theme_index);
void apply_color_scheme(uint32_t scheme_index);
void set_wallpaper(uint32_t wallpaper_index);

void enable_slideshow(uint32_t interval_seconds);
void disable_slideshow(void);
void update_wallpaper_slideshow(void);

void setup_dynamic_themes(void);
void update_desktop_theme(void);
void update_taskbar_theme(void);
void update_window_themes(void);
void update_application_themes(void);

void enable_dark_mode(void);
void enable_light_mode(void);
void toggle_dark_mode(void);
void enable_high_contrast_mode(bool enable);
void enable_reduced_motion(bool enable);

color_t get_theme_accent_color(void);
color_t get_theme_background_color(void);
color_t get_theme_foreground_color(void);
bool is_transparency_enabled(void);
bool is_blur_enabled(void);
bool are_animations_enabled(void);

color_t adjust_color_opacity(color_t color, uint8_t opacity);
color_t adjust_color_brightness(color_t color, float factor);

void save_theme_settings(void);
void save_wallpaper_settings(void);
void load_theme_settings(void);
void load_wallpaper_settings(void);

void apply_default_theme(void);
void refresh_desktop_rendering(void);

void setup_theme_callbacks(void);
void setup_wallpaper_timer(void);
void setup_dynamic_wallpaper_effects(wallpaper_t* wallpaper);
void update_animation_settings(void);

canvas_t* decode_image(void* data, uint32_t size, uint32_t target_width, uint32_t target_height);
uint32_t get_file_size(int fd);
void copy_canvas(canvas_t* dest, canvas_t* src);
uint32_t get_current_hour(void);

#endif