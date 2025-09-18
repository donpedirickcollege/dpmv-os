#include "glassmorphic_ui.h"
#include "kernel.h"
#include "memory.h"

static graphics_context_t graphics_ctx;
static window_manager_t window_mgr;
static animation_engine_t animation_engine;
static framebuffer_t framebuffer;

void init_glassmorphic_ui(void) {
    init_graphics_context();
    init_framebuffer();
    init_window_manager();
    init_animation_engine();
    
    create_desktop_environment();
    load_glassmorphic_theme();
    start_ui_renderer();
}

void init_graphics_context(void) {
    graphics_ctx.width = 1920;
    graphics_ctx.height = 1080;
    graphics_ctx.depth = 32;
    graphics_ctx.pitch = graphics_ctx.width * 4;
    
    graphics_ctx.framebuffer_addr = (uint32_t*)0xE0000000;
    graphics_ctx.double_buffer = true;
    graphics_ctx.hardware_accel = true;
    
    setup_graphics_hardware();
    enable_hardware_acceleration();
}

void init_framebuffer(void) {
    framebuffer.width = graphics_ctx.width;
    framebuffer.height = graphics_ctx.height;
    framebuffer.bpp = 32;
    framebuffer.buffer_size = framebuffer.width * framebuffer.height * 4;
    
    framebuffer.front_buffer = graphics_ctx.framebuffer_addr;
    framebuffer.back_buffer = kmalloc(framebuffer.buffer_size);
    
    clear_framebuffer(&framebuffer);
}

void init_window_manager(void) {
    window_mgr.active_windows = 0;
    window_mgr.focused_window = NULL;
    window_mgr.desktop_window = create_desktop_window();
    
    for (int i = 0; i < MAX_WINDOWS; i++) {
        window_mgr.windows[i] = NULL;
    }
    
    setup_window_effects();
    enable_compositing();
}

void init_animation_engine(void) {
    animation_engine.active_animations = 0;
    animation_engine.frame_rate = 60;
    animation_engine.running = true;
    
    for (int i = 0; i < MAX_ANIMATIONS; i++) {
        animation_engine.animations[i] = NULL;
    }
    
    start_animation_timer();
}

window_t* create_window(uint32_t x, uint32_t y, uint32_t width, uint32_t height, const char* title) {
    if (window_mgr.active_windows >= MAX_WINDOWS) return NULL;
    
    window_t* window = kmalloc(sizeof(window_t));
    window->id = generate_window_id();
    window->x = x;
    window->y = y;
    window->width = width;
    window->height = height;
    window->visible = true;
    window->focused = false;
    window->opacity = 1.0f;
    window->blur_radius = 20;
    window->border_radius = 12;
    
    for (int i = 0; i < 64 && title[i]; i++) {
        window->title[i] = title[i];
    }
    
    window->background_color = create_color(255, 255, 255, 80);
    window->border_color = create_color(255, 255, 255, 40);
    window->shadow_color = create_color(0, 0, 0, 30);
    
    window->canvas = create_canvas(width, height);
    
    add_window_to_manager(window);
    apply_glassmorphic_effects(window);
    
    return window;
}

void render_glassmorphic_window(window_t* window) {
    if (!window || !window->visible) return;
    
    canvas_t* canvas = window->canvas;
    clear_canvas(canvas, window->background_color);
    
    apply_background_blur(canvas, window->blur_radius);
    draw_rounded_rectangle(canvas, 0, 0, window->width, window->height, 
                          window->border_radius, window->background_color);
    
    draw_glassmorphic_border(canvas, window);
    draw_window_shadow(canvas, window);
    draw_window_titlebar(canvas, window);
    
    composite_to_framebuffer(canvas, window->x, window->y);
}

void apply_background_blur(canvas_t* canvas, uint32_t radius) {
    pixel_t* pixels = canvas->pixels;
    pixel_t* temp_buffer = kmalloc(canvas->width * canvas->height * sizeof(pixel_t));
    
    gaussian_blur_horizontal(pixels, temp_buffer, canvas->width, canvas->height, radius);
    gaussian_blur_vertical(temp_buffer, pixels, canvas->width, canvas->height, radius);
    
    kfree(temp_buffer);
}

void draw_glassmorphic_border(canvas_t* canvas, window_t* window) {
    uint32_t x1 = 0, y1 = 0;
    uint32_t x2 = window->width - 1, y2 = window->height - 1;
    
    draw_rounded_stroke(canvas, x1, y1, x2, y2, window->border_radius, 
                       2, window->border_color);
    
    color_t highlight = create_color(255, 255, 255, 60);
    draw_rounded_stroke(canvas, x1 + 1, y1 + 1, x2 - 1, y2 - 1, 
                       window->border_radius - 1, 1, highlight);
}

void draw_window_shadow(canvas_t* canvas, window_t* window) {
    int32_t shadow_offset = 8;
    int32_t shadow_blur = 20;
    
    for (int i = 0; i < shadow_blur; i++) {
        uint8_t alpha = (shadow_blur - i) * window->shadow_color.a / shadow_blur;
        color_t shadow_color = create_color(window->shadow_color.r, 
                                          window->shadow_color.g,
                                          window->shadow_color.b, alpha);
        
        draw_rounded_rectangle(canvas, shadow_offset + i, shadow_offset + i,
                             window->width - i * 2, window->height - i * 2,
                             window->border_radius + i, shadow_color);
    }
}

void draw_window_titlebar(canvas_t* canvas, window_t* window) {
    uint32_t titlebar_height = 32;
    color_t titlebar_bg = create_color(255, 255, 255, 100);
    
    draw_rounded_rectangle(canvas, 1, 1, window->width - 2, titlebar_height,
                          window->border_radius - 1, titlebar_bg);
    
    color_t title_color = create_color(0, 0, 0, 200);
    draw_text(canvas, window->title, 12, 8, &default_font, title_color);
    
    draw_window_controls(canvas, window);
}

void draw_window_controls(canvas_t* canvas, window_t* window) {
    uint32_t control_size = 12;
    uint32_t control_y = 10;
    uint32_t control_spacing = 20;
    uint32_t start_x = window->width - 60;
    
    color_t close_color = create_color(255, 95, 87, 255);
    color_t minimize_color = create_color(255, 189, 68, 255);
    color_t maximize_color = create_color(40, 201, 64, 255);
    
    draw_circle(canvas, start_x, control_y, control_size / 2, close_color);
    draw_circle(canvas, start_x + control_spacing, control_y, control_size / 2, minimize_color);
    draw_circle(canvas, start_x + control_spacing * 2, control_y, control_size / 2, maximize_color);
}

void create_desktop_environment(void) {
    create_wallpaper_system();
    create_taskbar();
    create_start_menu();
    create_notification_system();
    create_widget_system();
}

void create_taskbar(void) {
    taskbar_t* taskbar = kmalloc(sizeof(taskbar_t));
    taskbar->x = 0;
    taskbar->y = graphics_ctx.height - 60;
    taskbar->width = graphics_ctx.width;
    taskbar->height = 60;
    taskbar->opacity = 0.9f;
    taskbar->blur_radius = 25;
    
    taskbar->background_color = create_color(20, 20, 20, 200);
    taskbar->border_color = create_color(255, 255, 255, 30);
    
    window_mgr.taskbar = taskbar;
}

void render_taskbar(void) {
    taskbar_t* taskbar = window_mgr.taskbar;
    if (!taskbar) return;
    
    canvas_t* canvas = create_canvas(taskbar->width, taskbar->height);
    
    apply_background_blur(canvas, taskbar->blur_radius);
    draw_rounded_rectangle(canvas, 0, 0, taskbar->width, taskbar->height, 
                          15, taskbar->background_color);
    
    draw_taskbar_items(canvas, taskbar);
    draw_system_tray(canvas, taskbar);
    
    composite_to_framebuffer(canvas, taskbar->x, taskbar->y);
    kfree(canvas);
}

animation_t* create_animation(animation_type_t type, uint32_t duration, easing_function_t easing) {
    if (animation_engine.active_animations >= MAX_ANIMATIONS) return NULL;
    
    animation_t* anim = kmalloc(sizeof(animation_t));
    anim->id = generate_animation_id();
    anim->type = type;
    anim->duration = duration;
    anim->easing = easing;
    anim->progress = 0.0f;
    anim->active = true;
    anim->start_time = get_system_time();
    
    add_animation_to_engine(anim);
    return anim;
}

void update_animations(void) {
    uint64_t current_time = get_system_time();
    
    for (int i = 0; i < MAX_ANIMATIONS; i++) {
        animation_t* anim = animation_engine.animations[i];
        if (!anim || !anim->active) continue;
        
        uint64_t elapsed = current_time - anim->start_time;
        anim->progress = (float)elapsed / anim->duration;
        
        if (anim->progress >= 1.0f) {
            anim->progress = 1.0f;
            anim->active = false;
        }
        
        apply_easing(anim);
        update_animation_target(anim);
    }
}

void render_frame(void) {
    clear_framebuffer(&framebuffer);
    
    render_wallpaper();
    render_windows();
    render_taskbar();
    render_notifications();
    render_cursor();
    
    swap_buffers();
}