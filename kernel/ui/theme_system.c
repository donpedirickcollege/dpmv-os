#include "theme_system.h"
#include "windows11_ui.h"
#include "glassmorphic_ui.h"
#include "kernel.h"
#include "memory.h"

static theme_engine_t theme_engine;
static wallpaper_system_t wallpaper_system;
static color_scheme_t active_color_scheme;

void init_theme_system(void) {
    init_theme_engine();
    init_wallpaper_system();
    load_default_themes();
    load_color_schemes();
    setup_dynamic_themes();
    apply_default_theme();
}

void init_theme_engine(void) {
    theme_engine.active_theme = 0;
    theme_engine.theme_count = 0;
    theme_engine.auto_dark_mode = true;
    theme_engine.high_contrast = false;
    theme_engine.reduced_motion = false;
    theme_engine.transparency_enabled = true;
    theme_engine.blur_enabled = true;
    theme_engine.animations_enabled = true;
    theme_engine.rounded_corners_enabled = true;
    
    theme_engine.accent_color = create_color(0, 120, 215, 255);
    theme_engine.background_color = create_color(32, 32, 32, 255);
    theme_engine.foreground_color = create_color(255, 255, 255, 255);
    
    setup_theme_callbacks();
}

void init_wallpaper_system(void) {
    wallpaper_system.current_wallpaper = 0;
    wallpaper_system.wallpaper_count = 0;
    wallpaper_system.slideshow_enabled = false;
    wallpaper_system.slideshow_interval = 300;
    wallpaper_system.dynamic_wallpaper_enabled = true;
    wallpaper_system.last_change_time = get_system_time();
    
    load_default_wallpapers();
    setup_wallpaper_timer();
}

void load_default_themes(void) {
    create_theme("Windows 11 Light", THEME_LIGHT, 
                create_color(0, 120, 215, 255),
                create_color(255, 255, 255, 255),
                create_color(0, 0, 0, 255),
                true, true, true);
    
    create_theme("Windows 11 Dark", THEME_DARK,
                create_color(0, 120, 215, 255),
                create_color(32, 32, 32, 255),
                create_color(255, 255, 255, 255),
                true, true, true);
    
    create_theme("Don Pedrick College", THEME_CUSTOM,
                create_color(30, 58, 138, 255),
                create_color(15, 23, 42, 255),
                create_color(241, 245, 249, 255),
                true, true, true);
    
    create_theme("High Contrast Light", THEME_HIGH_CONTRAST,
                create_color(0, 0, 255, 255),
                create_color(255, 255, 255, 255),
                create_color(0, 0, 0, 255),
                false, false, false);
    
    create_theme("High Contrast Dark", THEME_HIGH_CONTRAST,
                create_color(255, 255, 0, 255),
                create_color(0, 0, 0, 255),
                create_color(255, 255, 255, 255),
                false, false, false);
    
    create_theme("DPMV Security", THEME_CUSTOM,
                create_color(255, 69, 58, 255),
                create_color(20, 20, 20, 255),
                create_color(255, 255, 255, 255),
                true, true, true);
    
    create_theme("Glassmorphic Blue", THEME_CUSTOM,
                create_color(0, 191, 255, 255),
                create_color(16, 24, 48, 240),
                create_color(255, 255, 255, 255),
                true, true, true);
    
    create_theme("Academic Excellence", THEME_CUSTOM,
                create_color(245, 158, 11, 255),
                create_color(30, 58, 138, 255),
                create_color(248, 250, 252, 255),
                true, true, true);
}

void create_theme(const char* name, theme_type_t type, color_t accent, color_t background, color_t foreground, bool transparency, bool blur, bool animations) {
    if (theme_engine.theme_count >= MAX_THEMES) return;
    
    theme_t* theme = &theme_engine.themes[theme_engine.theme_count];
    strcpy(theme->name, name);
    theme->type = type;
    theme->accent_color = accent;
    theme->background_color = background;
    theme->foreground_color = foreground;
    theme->transparency_enabled = transparency;
    theme->blur_enabled = blur;
    theme->animations_enabled = animations;
    
    generate_theme_colors(theme);
    theme_engine.theme_count++;
}

void generate_theme_colors(theme_t* theme) {
    theme->window_background = adjust_color_opacity(theme->background_color, 240);
    theme->taskbar_background = adjust_color_opacity(theme->background_color, 220);
    theme->menu_background = adjust_color_opacity(theme->background_color, 242);
    theme->button_background = adjust_color_opacity(theme->accent_color, 180);
    theme->button_hover = adjust_color_brightness(theme->accent_color, 1.2f);
    theme->button_pressed = adjust_color_brightness(theme->accent_color, 0.8f);
    theme->text_primary = theme->foreground_color;
    theme->text_secondary = adjust_color_opacity(theme->foreground_color, 180);
    theme->text_muted = adjust_color_opacity(theme->foreground_color, 120);
    theme->border_color = adjust_color_opacity(theme->foreground_color, 40);
    theme->shadow_color = create_color(0, 0, 0, 50);
    theme->highlight_color = adjust_color_opacity(theme->accent_color, 100);
    theme->selection_color = adjust_color_opacity(theme->accent_color, 80);
    theme->focus_color = theme->accent_color;
}

void load_color_schemes(void) {
    create_color_scheme("Default Blue", 
                       create_color(0, 120, 215, 255),
                       create_color(0, 103, 184, 255),
                       create_color(0, 88, 158, 255));
    
    create_color_scheme("Forest Green",
                       create_color(34, 197, 94, 255),
                       create_color(22, 163, 74, 255),
                       create_color(21, 128, 61, 255));
    
    create_color_scheme("Sunset Orange",
                       create_color(249, 115, 22, 255),
                       create_color(234, 88, 12, 255),
                       create_color(194, 65, 12, 255));
    
    create_color_scheme("Royal Purple",
                       create_color(147, 51, 234, 255),
                       create_color(126, 34, 206, 255),
                       create_color(107, 33, 168, 255));
    
    create_color_scheme("Don Pedrick Gold",
                       create_color(245, 158, 11, 255),
                       create_color(217, 119, 6, 255),
                       create_color(180, 83, 9, 255));
    
    create_color_scheme("Security Red",
                       create_color(239, 68, 68, 255),
                       create_color(220, 38, 38, 255),
                       create_color(185, 28, 28, 255));
}

void create_color_scheme(const char* name, color_t primary, color_t secondary, color_t tertiary) {
    if (theme_engine.color_scheme_count >= MAX_COLOR_SCHEMES) return;
    
    color_scheme_t* scheme = &theme_engine.color_schemes[theme_engine.color_scheme_count];
    strcpy(scheme->name, name);
    scheme->primary_color = primary;
    scheme->secondary_color = secondary;
    scheme->tertiary_color = tertiary;
    
    theme_engine.color_scheme_count++;
}

void load_default_wallpapers(void) {
    add_wallpaper("Don Pedrick College Campus", "/wallpapers/campus.jpg", WALLPAPER_STATIC);
    add_wallpaper("DPMV Abstract", "/wallpapers/dpmv-abstract.jpg", WALLPAPER_STATIC);
    add_wallpaper("Academic Excellence", "/wallpapers/academic.jpg", WALLPAPER_STATIC);
    add_wallpaper("Security Matrix", "/wallpapers/security.jpg", WALLPAPER_ANIMATED);
    add_wallpaper("Glassmorphic Waves", "/wallpapers/glassmorphic.jpg", WALLPAPER_DYNAMIC);
    add_wallpaper("Don Pedrick Night", "/wallpapers/campus-night.jpg", WALLPAPER_STATIC);
    add_wallpaper("Binary Code", "/wallpapers/binary.jpg", WALLPAPER_ANIMATED);
    add_wallpaper("College Library", "/wallpapers/library.jpg", WALLPAPER_STATIC);
    add_wallpaper("Technology Hub", "/wallpapers/tech-hub.jpg", WALLPAPER_STATIC);
    add_wallpaper("DPMV Logo Animation", "/wallpapers/logo-animated.mp4", WALLPAPER_ANIMATED);
}

void add_wallpaper(const char* name, const char* path, wallpaper_type_t type) {
    if (wallpaper_system.wallpaper_count >= MAX_WALLPAPERS) return;
    
    wallpaper_t* wallpaper = &wallpaper_system.wallpapers[wallpaper_system.wallpaper_count];
    strcpy(wallpaper->name, name);
    strcpy(wallpaper->file_path, path);
    wallpaper->type = type;
    wallpaper->loaded = false;
    wallpaper->canvas = NULL;
    wallpaper->animation_frame = 0;
    wallpaper->animation_frames = 1;
    
    if (load_wallpaper_file(wallpaper)) {
        wallpaper->loaded = true;
        wallpaper_system.wallpaper_count++;
    }
}

bool load_wallpaper_file(wallpaper_t* wallpaper) {
    if (wallpaper->type == WALLPAPER_ANIMATED) {
        return load_animated_wallpaper(wallpaper);
    } else {
        return load_static_wallpaper(wallpaper);
    }
}

bool load_static_wallpaper(wallpaper_t* wallpaper) {
    int fd = dpmvfs_open(wallpaper->file_path, O_READ, 0);
    if (fd < 0) return false;
    
    uint32_t file_size = get_file_size(fd);
    if (file_size == 0) {
        dpmvfs_close(fd);
        return false;
    }
    
    void* image_data = kmalloc(file_size);
    if (!image_data) {
        dpmvfs_close(fd);
        return false;
    }
    
    int bytes_read = dpmvfs_read(fd, image_data, file_size);
    dpmvfs_close(fd);
    
    if (bytes_read != file_size) {
        kfree(image_data);
        return false;
    }
    
    wallpaper->canvas = decode_image(image_data, file_size, desktop_env.width, desktop_env.height);
    kfree(image_data);
    
    return wallpaper->canvas != NULL;
}

void apply_theme(uint32_t theme_index) {
    if (theme_index >= theme_engine.theme_count) return;
    
    theme_t* theme = &theme_engine.themes[theme_index];
    theme_engine.active_theme = theme_index;
    
    theme_engine.accent_color = theme->accent_color;
    theme_engine.background_color = theme->background_color;
    theme_engine.foreground_color = theme->foreground_color;
    theme_engine.transparency_enabled = theme->transparency_enabled;
    theme_engine.blur_enabled = theme->blur_enabled;
    theme_engine.animations_enabled = theme->animations_enabled;
    
    update_desktop_theme();
    update_taskbar_theme();
    update_window_themes();
    update_application_themes();
    
    refresh_desktop_rendering();
    
    save_theme_settings();
    
    show_notification("Theme Applied", theme->name, NOTIFICATION_INFO, 2000);
}

void apply_color_scheme(uint32_t scheme_index) {
    if (scheme_index >= theme_engine.color_scheme_count) return;
    
    color_scheme_t* scheme = &theme_engine.color_schemes[scheme_index];
    active_color_scheme = *scheme;
    
    theme_engine.accent_color = scheme->primary_color;
    
    theme_t* current_theme = &theme_engine.themes[theme_engine.active_theme];
    current_theme->accent_color = scheme->primary_color;
    generate_theme_colors(current_theme);
    
    apply_theme(theme_engine.active_theme);
}

void set_wallpaper(uint32_t wallpaper_index) {
    if (wallpaper_index >= wallpaper_system.wallpaper_count) return;
    
    wallpaper_t* wallpaper = &wallpaper_system.wallpapers[wallpaper_index];
    if (!wallpaper->loaded) return;
    
    wallpaper_system.current_wallpaper = wallpaper_index;
    
    if (desktop_env.wallpaper) {
        destroy_canvas(desktop_env.wallpaper);
    }
    
    desktop_env.wallpaper = create_canvas(desktop_env.width, desktop_env.height);
    if (wallpaper->canvas) {
        copy_canvas(desktop_env.wallpaper, wallpaper->canvas);
    }
    
    if (wallpaper->type == WALLPAPER_DYNAMIC) {
        setup_dynamic_wallpaper_effects(wallpaper);
    }
    
    refresh_desktop_rendering();
    save_wallpaper_settings();
    
    show_notification("Wallpaper Changed", wallpaper->name, NOTIFICATION_INFO, 2000);
}

void enable_slideshow(uint32_t interval_seconds) {
    wallpaper_system.slideshow_enabled = true;
    wallpaper_system.slideshow_interval = interval_seconds;
    wallpaper_system.last_change_time = get_system_time();
    
    setup_wallpaper_timer();
}

void disable_slideshow(void) {
    wallpaper_system.slideshow_enabled = false;
}

void update_wallpaper_slideshow(void) {
    if (!wallpaper_system.slideshow_enabled) return;
    
    uint64_t current_time = get_system_time();
    uint64_t elapsed = current_time - wallpaper_system.last_change_time;
    
    if (elapsed >= wallpaper_system.slideshow_interval * 1000) {
        uint32_t next_wallpaper = (wallpaper_system.current_wallpaper + 1) % wallpaper_system.wallpaper_count;
        set_wallpaper(next_wallpaper);
        wallpaper_system.last_change_time = current_time;
    }
}

void setup_dynamic_themes(void) {
    if (!theme_engine.auto_dark_mode) return;
    
    uint32_t current_hour = get_current_hour();
    
    if (current_hour >= 18 || current_hour <= 6) {
        if (theme_engine.active_theme != 1) {
            apply_theme(1);
        }
    } else {
        if (theme_engine.active_theme != 0) {
            apply_theme(0);
        }
    }
}

void update_desktop_theme(void) {
    desktop_env.theme = theme_engine.themes[theme_engine.active_theme].type;
    desktop_env.accent_color = theme_engine.accent_color;
    desktop_env.transparency_enabled = theme_engine.transparency_enabled;
    desktop_env.animations_enabled = theme_engine.animations_enabled;
    desktop_env.rounded_corners = theme_engine.rounded_corners_enabled;
}

void update_taskbar_theme(void) {
    theme_t* theme = &theme_engine.themes[theme_engine.active_theme];
    
    win11_taskbar.background_color = theme->taskbar_background;
    win11_taskbar.highlight_color = theme->highlight_color;
    win11_taskbar.active_color = theme->accent_color;
    win11_taskbar.transparency = theme->transparency_enabled ? 0.85f : 1.0f;
}

void update_window_themes(void) {
    theme_t* theme = &theme_engine.themes[theme_engine.active_theme];
    
    for (int i = 0; i < window_mgr.active_windows; i++) {
        window_t* window = window_mgr.windows[i];
        if (window) {
            window->background_color = theme->window_background;
            window->border_color = theme->border_color;
            window->shadow_color = theme->shadow_color;
            window->opacity = theme->transparency_enabled ? 0.95f : 1.0f;
        }
    }
}

void update_application_themes(void) {
    theme_t* theme = &theme_engine.themes[theme_engine.active_theme];
    
    if (desktop_env.file_explorer.width > 0) {
        desktop_env.file_explorer.background_color = theme->window_background;
        desktop_env.file_explorer.sidebar_color = theme->menu_background;
        desktop_env.file_explorer.header_color = theme->button_background;
    }
    
    if (desktop_env.settings_app.width > 0) {
        desktop_env.settings_app.background_color = theme->window_background;
        desktop_env.settings_app.sidebar_color = theme->menu_background;
        desktop_env.settings_app.content_color = theme->window_background;
    }
    
    if (start_menu.width > 0) {
        start_menu.background_color = theme->menu_background;
        start_menu.search_background = theme->button_background;
        start_menu.item_hover_color = theme->highlight_color;
    }
}

void enable_dark_mode(void) {
    apply_theme(1);
}

void enable_light_mode(void) {
    apply_theme(0);
}

void toggle_dark_mode(void) {
    theme_t* current_theme = &theme_engine.themes[theme_engine.active_theme];
    if (current_theme->type == THEME_DARK) {
        enable_light_mode();
    } else {
        enable_dark_mode();
    }
}

void enable_high_contrast_mode(bool enable) {
    theme_engine.high_contrast = enable;
    
    if (enable) {
        apply_theme(3);
    } else {
        apply_theme(0);
    }
}

void enable_reduced_motion(bool enable) {
    theme_engine.reduced_motion = enable;
    theme_engine.animations_enabled = !enable;
    
    update_animation_settings();
}

color_t get_theme_accent_color(void) {
    return theme_engine.accent_color;
}

color_t get_theme_background_color(void) {
    return theme_engine.background_color;
}

color_t get_theme_foreground_color(void) {
    return theme_engine.foreground_color;
}

bool is_transparency_enabled(void) {
    return theme_engine.transparency_enabled;
}

bool is_blur_enabled(void) {
    return theme_engine.blur_enabled;
}

bool are_animations_enabled(void) {
    return theme_engine.animations_enabled && !theme_engine.reduced_motion;
}

color_t adjust_color_opacity(color_t color, uint8_t opacity) {
    return create_color(color.r, color.g, color.b, opacity);
}

color_t adjust_color_brightness(color_t color, float factor) {
    uint8_t r = (uint8_t)(color.r * factor > 255 ? 255 : color.r * factor);
    uint8_t g = (uint8_t)(color.g * factor > 255 ? 255 : color.g * factor);
    uint8_t b = (uint8_t)(color.b * factor > 255 ? 255 : color.b * factor);
    return create_color(r, g, b, color.a);
}

void save_theme_settings(void) {
    int fd = dpmvfs_open("/config/theme.conf", O_WRITE | O_CREATE, 0644);
    if (fd < 0) return;
    
    char config_buffer[1024];
    snprintf(config_buffer, sizeof(config_buffer),
        "active_theme=%d\n"
        "auto_dark_mode=%s\n"
        "high_contrast=%s\n"
        "reduced_motion=%s\n"
        "transparency_enabled=%s\n"
        "blur_enabled=%s\n"
        "animations_enabled=%s\n",
        theme_engine.active_theme,
        theme_engine.auto_dark_mode ? "true" : "false",
        theme_engine.high_contrast ? "true" : "false",
        theme_engine.reduced_motion ? "true" : "false",
        theme_engine.transparency_enabled ? "true" : "false",
        theme_engine.blur_enabled ? "true" : "false",
        theme_engine.animations_enabled ? "true" : "false");
    
    dpmvfs_write(fd, config_buffer, strlen(config_buffer));
    dpmvfs_close(fd);
}

void save_wallpaper_settings(void) {
    int fd = dpmvfs_open("/config/wallpaper.conf", O_WRITE | O_CREATE, 0644);
    if (fd < 0) return;
    
    char config_buffer[512];
    snprintf(config_buffer, sizeof(config_buffer),
        "current_wallpaper=%d\n"
        "slideshow_enabled=%s\n"
        "slideshow_interval=%d\n"
        "dynamic_wallpaper_enabled=%s\n",
        wallpaper_system.current_wallpaper,
        wallpaper_system.slideshow_enabled ? "true" : "false",
        wallpaper_system.slideshow_interval,
        wallpaper_system.dynamic_wallpaper_enabled ? "true" : "false");
    
    dpmvfs_write(fd, config_buffer, strlen(config_buffer));
    dpmvfs_close(fd);
}

void apply_default_theme(void) {
    apply_theme(0);
    set_wallpaper(0);
}