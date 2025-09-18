#ifndef GLASSMORPHIC_UI_H
#define GLASSMORPHIC_UI_H

#include <stdint.h>
#include <stdbool.h>

#define MAX_WINDOWS 64
#define MAX_ANIMATIONS 128

typedef struct {
    uint8_t r, g, b, a;
} color_t;

typedef struct {
    color_t* pixels;
    uint32_t width;
    uint32_t height;
    uint32_t pitch;
} canvas_t;

typedef struct {
    uint32_t width;
    uint32_t height;
    uint32_t depth;
    uint32_t pitch;
    uint32_t* framebuffer_addr;
    bool double_buffer;
    bool hardware_accel;
} graphics_context_t;

typedef struct {
    uint32_t width;
    uint32_t height;
    uint32_t bpp;
    uint32_t buffer_size;
    uint32_t* front_buffer;
    uint32_t* back_buffer;
} framebuffer_t;

typedef struct window {
    uint32_t id;
    uint32_t x, y;
    uint32_t width, height;
    char title[64];
    bool visible;
    bool focused;
    bool minimized;
    bool maximized;
    float opacity;
    uint32_t blur_radius;
    uint32_t border_radius;
    
    color_t background_color;
    color_t border_color;
    color_t shadow_color;
    
    canvas_t* canvas;
    struct window* parent;
    struct window* children[16];
    uint32_t child_count;
} window_t;

typedef struct {
    window_t* windows[MAX_WINDOWS];
    uint32_t active_windows;
    window_t* focused_window;
    window_t* desktop_window;
    struct taskbar* taskbar;
    struct start_menu* start_menu;
} window_manager_t;

typedef struct taskbar {
    uint32_t x, y;
    uint32_t width, height;
    float opacity;
    uint32_t blur_radius;
    color_t background_color;
    color_t border_color;
    
    struct taskbar_item* items[32];
    uint32_t item_count;
    bool auto_hide;
    bool centered_icons;
} taskbar_t;

typedef struct taskbar_item {
    uint32_t id;
    char name[32];
    canvas_t* icon;
    window_t* window;
    bool pinned;
    bool active;
    uint32_t x, width;
} taskbar_item_t;

typedef enum {
    ANIM_FADE_IN,
    ANIM_FADE_OUT,
    ANIM_SLIDE_IN,
    ANIM_SLIDE_OUT,
    ANIM_SCALE_IN,
    ANIM_SCALE_OUT,
    ANIM_BOUNCE,
    ANIM_ELASTIC
} animation_type_t;

typedef enum {
    EASE_LINEAR,
    EASE_IN_QUAD,
    EASE_OUT_QUAD,
    EASE_IN_OUT_QUAD,
    EASE_IN_CUBIC,
    EASE_OUT_CUBIC,
    EASE_IN_OUT_CUBIC
} easing_function_t;

typedef struct animation {
    uint32_t id;
    animation_type_t type;
    easing_function_t easing;
    uint32_t duration;
    float progress;
    bool active;
    uint64_t start_time;
    
    void* target;
    float start_value;
    float end_value;
    float current_value;
} animation_t;

typedef struct {
    animation_t* animations[MAX_ANIMATIONS];
    uint32_t active_animations;
    uint32_t frame_rate;
    bool running;
} animation_engine_t;

typedef struct {
    char* glyph_data;
    uint32_t width;
    uint32_t height;
    uint32_t char_width;
    uint32_t char_height;
} font_t;

typedef union {
    struct {
        uint8_t b, g, r, a;
    };
    uint32_t value;
} pixel_t;

extern font_t default_font;
extern graphics_context_t graphics_ctx;
extern window_manager_t window_mgr;
extern animation_engine_t animation_engine;
extern framebuffer_t framebuffer;

void init_glassmorphic_ui(void);
void init_graphics_context(void);
void init_framebuffer(void);
void init_window_manager(void);
void init_animation_engine(void);

window_t* create_window(uint32_t x, uint32_t y, uint32_t width, uint32_t height, const char* title);
void destroy_window(window_t* window);
void show_window(window_t* window);
void hide_window(window_t* window);
void focus_window(window_t* window);

void render_glassmorphic_window(window_t* window);
void apply_background_blur(canvas_t* canvas, uint32_t radius);
void draw_glassmorphic_border(canvas_t* canvas, window_t* window);
void draw_window_shadow(canvas_t* canvas, window_t* window);
void draw_window_titlebar(canvas_t* canvas, window_t* window);
void draw_window_controls(canvas_t* canvas, window_t* window);

canvas_t* create_canvas(uint32_t width, uint32_t height);
void destroy_canvas(canvas_t* canvas);
void clear_canvas(canvas_t* canvas, color_t color);

color_t create_color(uint8_t r, uint8_t g, uint8_t b, uint8_t a);
void draw_pixel(canvas_t* canvas, uint32_t x, uint32_t y, color_t color);
void draw_rectangle(canvas_t* canvas, uint32_t x, uint32_t y, uint32_t width, uint32_t height, color_t color);
void draw_rounded_rectangle(canvas_t* canvas, uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t radius, color_t color);
void draw_rounded_stroke(canvas_t* canvas, uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2, uint32_t radius, uint32_t thickness, color_t color);
void draw_circle(canvas_t* canvas, uint32_t cx, uint32_t cy, uint32_t radius, color_t color);
void draw_text(canvas_t* canvas, const char* text, uint32_t x, uint32_t y, font_t* font, color_t color);

void gaussian_blur_horizontal(pixel_t* src, pixel_t* dst, uint32_t width, uint32_t height, uint32_t radius);
void gaussian_blur_vertical(pixel_t* src, pixel_t* dst, uint32_t width, uint32_t height, uint32_t radius);

void composite_to_framebuffer(canvas_t* canvas, uint32_t x, uint32_t y);
void clear_framebuffer(framebuffer_t* fb);
void swap_buffers(void);

void create_desktop_environment(void);
void create_wallpaper_system(void);
void create_taskbar(void);
void create_start_menu(void);
void create_notification_system(void);
void create_widget_system(void);

void render_taskbar(void);
void draw_taskbar_items(canvas_t* canvas, taskbar_t* taskbar);
void draw_system_tray(canvas_t* canvas, taskbar_t* taskbar);

animation_t* create_animation(animation_type_t type, uint32_t duration, easing_function_t easing);
void destroy_animation(animation_t* animation);
void update_animations(void);
void apply_easing(animation_t* animation);
void update_animation_target(animation_t* animation);

void render_frame(void);
void render_wallpaper(void);
void render_windows(void);
void render_notifications(void);
void render_cursor(void);

uint32_t generate_window_id(void);
uint32_t generate_animation_id(void);
void add_window_to_manager(window_t* window);
void add_animation_to_engine(animation_t* animation);

void setup_graphics_hardware(void);
void enable_hardware_acceleration(void);
void setup_window_effects(void);
void enable_compositing(void);
void start_animation_timer(void);
void apply_glassmorphic_effects(window_t* window);
void load_glassmorphic_theme(void);
void start_ui_renderer(void);

window_t* create_desktop_window(void);

#endif