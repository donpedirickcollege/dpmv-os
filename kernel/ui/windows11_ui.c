#include "windows11_ui.h"
#include "kernel.h"
#include "memory.h"
#include "glassmorphic_ui.h"

static desktop_environment_t desktop_env;
static taskbar_t win11_taskbar;
static start_menu_t start_menu;
static window_snap_manager_t snap_manager;
static virtual_desktop_manager_t virtual_desktops;
static notification_system_t notification_center;

void init_windows11_desktop(void) {
    init_desktop_environment();
    init_windows11_taskbar();
    init_start_menu();
    init_snap_layouts();
    init_virtual_desktops();
    init_notification_center();
    init_widgets_panel();
    init_file_explorer();
    init_settings_app();
    
    load_windows11_wallpapers();
    setup_desktop_animations();
    start_desktop_compositor();
}

void init_desktop_environment(void) {
    desktop_env.width = graphics_ctx.width;
    desktop_env.height = graphics_ctx.height;
    desktop_env.wallpaper_mode = WALLPAPER_DYNAMIC;
    desktop_env.theme = THEME_GLASSMORPHIC;
    desktop_env.accent_color = create_color(0, 120, 215, 255);
    desktop_env.rounded_corners = true;
    desktop_env.transparency_enabled = true;
    desktop_env.animations_enabled = true;
    
    create_desktop_canvas();
    load_desktop_icons();
    setup_desktop_context_menu();
}

void init_windows11_taskbar(void) {
    win11_taskbar.x = 0;
    win11_taskbar.y = desktop_env.height - 60;
    win11_taskbar.width = desktop_env.width;
    win11_taskbar.height = 60;
    win11_taskbar.position = TASKBAR_BOTTOM;
    win11_taskbar.alignment = TASKBAR_CENTER;
    win11_taskbar.auto_hide = false;
    win11_taskbar.transparency = 0.85f;
    win11_taskbar.blur_strength = 30;
    win11_taskbar.corner_radius = 8;
    
    win11_taskbar.background_color = create_color(32, 32, 32, 217);
    win11_taskbar.highlight_color = create_color(255, 255, 255, 25);
    win11_taskbar.active_color = desktop_env.accent_color;
    
    create_taskbar_items();
    setup_taskbar_animations();
    create_system_tray();
}

void create_taskbar_items(void) {
    add_taskbar_item("start", "Start Menu", "/icons/start-icon.png", true, start_menu_callback);
    add_taskbar_item("search", "Search", "/icons/search-icon.png", true, search_callback);
    add_taskbar_item("task-view", "Task View", "/icons/task-view-icon.png", true, task_view_callback);
    add_taskbar_item("widgets", "Widgets", "/icons/widgets-icon.png", true, widgets_callback);
    add_taskbar_item("chat", "Microsoft Teams", "/icons/teams-icon.png", true, teams_callback);
    
    add_taskbar_separator();
    
    add_taskbar_item("explorer", "File Explorer", "/icons/explorer-icon.png", true, explorer_callback);
    add_taskbar_item("edge", "DPMV Browser", "/icons/browser-icon.png", true, browser_callback);
    add_taskbar_item("mail", "Mail", "/icons/mail-icon.png", true, mail_callback);
    add_taskbar_item("calculator", "Calculator", "/icons/calc-icon.png", false, calculator_callback);
    add_taskbar_item("notepad", "Notepad", "/icons/notepad-icon.png", false, notepad_callback);
    add_taskbar_item("settings", "Settings", "/icons/settings-icon.png", false, settings_callback);
    add_taskbar_item("security", "DPMV Security", "/icons/security-icon.png", true, security_callback);
}

void init_start_menu(void) {
    start_menu.width = 640;
    start_menu.height = 740;
    start_menu.x = (desktop_env.width - start_menu.width) / 2;
    start_menu.y = desktop_env.height - win11_taskbar.height - start_menu.height - 8;
    start_menu.visible = false;
    start_menu.transparency = 0.95f;
    start_menu.blur_radius = 40;
    start_menu.corner_radius = 12;
    
    start_menu.background_color = create_color(32, 32, 32, 242);
    start_menu.search_background = create_color(255, 255, 255, 13);
    start_menu.item_hover_color = create_color(255, 255, 255, 13);
    
    create_start_menu_sections();
    load_pinned_apps();
    load_recent_files();
    setup_power_options();
    setup_user_profile();
}

void create_start_menu_sections(void) {
    create_search_box();
    create_pinned_apps_section();
    create_recommended_section();
    create_all_apps_section();
    create_power_user_section();
}

void create_search_box(void) {
    search_box_t* search_box = &start_menu.search_box;
    search_box->x = 24;
    search_box->y = 24;
    search_box->width = start_menu.width - 48;
    search_box->height = 44;
    search_box->placeholder = "Type here to search";
    search_box->background_color = start_menu.search_background;
    search_box->text_color = create_color(255, 255, 255, 255);
    search_box->corner_radius = 6;
    
    setup_search_functionality(search_box);
}

void init_snap_layouts(void) {
    snap_manager.snap_zones[0] = create_snap_zone(0, 0, desktop_env.width / 2, desktop_env.height - win11_taskbar.height);
    snap_manager.snap_zones[1] = create_snap_zone(desktop_env.width / 2, 0, desktop_env.width / 2, desktop_env.height - win11_taskbar.height);
    snap_manager.snap_zones[2] = create_snap_zone(0, 0, desktop_env.width, (desktop_env.height - win11_taskbar.height) / 2);
    snap_manager.snap_zones[3] = create_snap_zone(0, (desktop_env.height - win11_taskbar.height) / 2, desktop_env.width, (desktop_env.height - win11_taskbar.height) / 2);
    
    snap_manager.snap_assist_enabled = true;
    snap_manager.zone_highlight_color = create_color(0, 120, 215, 100);
    snap_manager.zone_border_color = create_color(0, 120, 215, 200);
}

void init_virtual_desktops(void) {
    virtual_desktops.desktop_count = 1;
    virtual_desktops.active_desktop = 0;
    virtual_desktops.max_desktops = 16;
    virtual_desktops.switch_animation_duration = 300;
    
    for (int i = 0; i < MAX_VIRTUAL_DESKTOPS; i++) {
        virtual_desktops.desktops[i].active = false;
        virtual_desktops.desktops[i].window_count = 0;
        strcpy(virtual_desktops.desktops[i].name, "Desktop ");
        virtual_desktops.desktops[i].name[8] = '1' + i;
        virtual_desktops.desktops[i].name[9] = '\0';
    }
    
    virtual_desktops.desktops[0].active = true;
    virtual_desktops.desktops[0].window_count = 0;
}

void init_notification_center(void) {
    notification_center.x = desktop_env.width - 400;
    notification_center.y = win11_taskbar.y - 600;
    notification_center.width = 380;
    notification_center.height = 580;
    notification_center.visible = false;
    notification_center.transparency = 0.95f;
    notification_center.blur_radius = 40;
    notification_center.corner_radius = 12;
    
    notification_center.background_color = create_color(32, 32, 32, 242);
    notification_center.header_color = create_color(255, 255, 255, 242);
    notification_center.notification_color = create_color(255, 255, 255, 13);
    
    create_quick_settings();
    setup_notification_list();
}

void init_widgets_panel(void) {
    widgets_panel_t* widgets = &desktop_env.widgets_panel;
    widgets->x = 0;
    widgets->y = 0;
    widgets->width = 800;
    widgets->height = desktop_env.height - win11_taskbar.height;
    widgets->visible = false;
    widgets->transparency = 0.95f;
    widgets->blur_radius = 40;
    
    widgets->background_color = create_color(32, 32, 32, 242);
    
    create_weather_widget();
    create_news_widget();
    create_calendar_widget();
    create_to_do_widget();
    create_photos_widget();
    create_security_widget();
}

void init_file_explorer(void) {
    file_explorer_t* explorer = &desktop_env.file_explorer;
    explorer->width = 1000;
    explorer->height = 700;
    explorer->min_width = 640;
    explorer->min_height = 480;
    explorer->transparency = 0.95f;
    explorer->blur_radius = 40;
    explorer->corner_radius = 12;
    
    explorer->background_color = create_color(32, 32, 32, 242);
    explorer->sidebar_color = create_color(255, 255, 255, 8);
    explorer->header_color = create_color(255, 255, 255, 13);
    
    setup_explorer_sidebar();
    setup_explorer_ribbon();
    setup_explorer_views();
    setup_quick_access();
}

void setup_explorer_sidebar(void) {
    explorer_sidebar_t* sidebar = &desktop_env.file_explorer.sidebar;
    sidebar->width = 200;
    sidebar->background_color = create_color(255, 255, 255, 8);
    
    add_sidebar_item("Quick access", SIDEBAR_CATEGORY, "/icons/quick-access.png");
    add_sidebar_item("Desktop", SIDEBAR_LOCATION, "/icons/desktop.png");
    add_sidebar_item("Downloads", SIDEBAR_LOCATION, "/icons/downloads.png");
    add_sidebar_item("Documents", SIDEBAR_LOCATION, "/icons/documents.png");
    add_sidebar_item("Pictures", SIDEBAR_LOCATION, "/icons/pictures.png");
    add_sidebar_item("Music", SIDEBAR_LOCATION, "/icons/music.png");
    add_sidebar_item("Videos", SIDEBAR_LOCATION, "/icons/videos.png");
    
    add_sidebar_separator();
    add_sidebar_item("This PC", SIDEBAR_CATEGORY, "/icons/this-pc.png");
    add_sidebar_item("C: (System)", SIDEBAR_DRIVE, "/icons/drive-c.png");
    add_sidebar_item("D: (Data)", SIDEBAR_DRIVE, "/icons/drive-d.png");
    
    add_sidebar_separator();
    add_sidebar_item("Network", SIDEBAR_LOCATION, "/icons/network.png");
}

void init_settings_app(void) {
    settings_app_t* settings = &desktop_env.settings_app;
    settings->width = 1100;
    settings->height = 700;
    settings->transparency = 0.95f;
    settings->blur_radius = 40;
    settings->corner_radius = 12;
    
    settings->background_color = create_color(32, 32, 32, 242);
    settings->sidebar_color = create_color(255, 255, 255, 8);
    settings->content_color = create_color(255, 255, 255, 4);
    
    create_settings_categories();
    create_settings_search();
    setup_settings_navigation();
}

void create_settings_categories(void) {
    add_settings_category("System", "Display, notifications, apps, power", "/icons/system.png", system_settings_callback);
    add_settings_category("Bluetooth & devices", "Mouse, keyboard, pen, audio, devices", "/icons/bluetooth.png", bluetooth_settings_callback);
    add_settings_category("Network & internet", "Wi-Fi, Ethernet, VPN, mobile hotspot", "/icons/network.png", network_settings_callback);
    add_settings_category("Personalization", "Background, lock screen, colors, themes", "/icons/personalization.png", personalization_callback);
    add_settings_category("Apps", "Uninstall, defaults, optional features", "/icons/apps.png", apps_settings_callback);
    add_settings_category("Accounts", "Your accounts, email, sync, work, family", "/icons/accounts.png", accounts_callback);
    add_settings_category("Time & language", "Date, time, language, region", "/icons/time.png", time_settings_callback);
    add_settings_category("Gaming", "Xbox Game Bar, captures, Game Mode", "/icons/gaming.png", gaming_callback);
    add_settings_category("Accessibility", "Narrator, magnifier, captions", "/icons/accessibility.png", accessibility_callback);
    add_settings_category("Privacy & security", "Windows permissions, encryption, antivirus", "/icons/privacy.png", privacy_callback);
    add_settings_category("Windows Update", "Windows Update, delivery optimization, recovery", "/icons/update.png", update_callback);
    add_settings_category("DPMV Security", "Advanced security, penetration tools, monitoring", "/icons/security.png", dpmv_security_callback);
}

void render_windows11_desktop(void) {
    clear_desktop_canvas();
    
    render_desktop_wallpaper();
    render_desktop_icons();
    render_open_windows();
    render_taskbar();
    
    if (start_menu.visible) {
        render_start_menu();
    }
    
    if (notification_center.visible) {
        render_notification_center();
    }
    
    if (desktop_env.widgets_panel.visible) {
        render_widgets_panel();
    }
    
    render_window_effects();
    render_cursor();
    
    present_desktop_frame();
}

void render_taskbar(void) {
    canvas_t* canvas = create_canvas(win11_taskbar.width, win11_taskbar.height);
    
    apply_glassmorphic_effect(canvas, win11_taskbar.background_color, win11_taskbar.blur_strength, win11_taskbar.corner_radius);
    
    draw_taskbar_background(canvas);
    draw_taskbar_items(canvas);
    draw_system_tray(canvas);
    draw_taskbar_hover_effects(canvas);
    
    composite_to_desktop(canvas, win11_taskbar.x, win11_taskbar.y);
    destroy_canvas(canvas);
}

void render_start_menu(void) {
    canvas_t* canvas = create_canvas(start_menu.width, start_menu.height);
    
    apply_glassmorphic_effect(canvas, start_menu.background_color, start_menu.blur_radius, start_menu.corner_radius);
    
    draw_start_menu_background(canvas);
    draw_search_box(canvas);
    draw_pinned_apps(canvas);
    draw_recommended_section(canvas);
    draw_user_profile(canvas);
    draw_power_options(canvas);
    
    composite_to_desktop(canvas, start_menu.x, start_menu.y);
    destroy_canvas(canvas);
}

void handle_taskbar_click(uint32_t x, uint32_t y) {
    if (y < win11_taskbar.y || y > win11_taskbar.y + win11_taskbar.height) return;
    
    taskbar_item_t* item = get_taskbar_item_at(x, y);
    if (item && item->callback) {
        play_click_sound();
        animate_taskbar_item_click(item);
        item->callback();
    }
}

void start_menu_callback(void) {
    if (start_menu.visible) {
        animate_start_menu_hide();
        start_menu.visible = false;
    } else {
        animate_start_menu_show();
        start_menu.visible = true;
        focus_search_box();
    }
}

void task_view_callback(void) {
    show_task_view_interface();
    show_virtual_desktops();
    animate_window_thumbnails();
}

void widgets_callback(void) {
    if (desktop_env.widgets_panel.visible) {
        animate_widgets_hide();
        desktop_env.widgets_panel.visible = false;
    } else {
        animate_widgets_show();
        desktop_env.widgets_panel.visible = true;
        refresh_widget_data();
    }
}

void snap_window_to_zone(window_t* window, snap_zone_t* zone) {
    if (!window || !zone) return;
    
    animate_window_snap(window, zone);
    
    window->x = zone->x;
    window->y = zone->y;
    window->width = zone->width;
    window->height = zone->height;
    window->snapped = true;
    window->snap_zone = zone;
    
    update_window_layout(window);
}

void create_virtual_desktop(void) {
    if (virtual_desktops.desktop_count >= virtual_desktops.max_desktops) return;
    
    uint32_t new_index = virtual_desktops.desktop_count;
    virtual_desktop_t* desktop = &virtual_desktops.desktops[new_index];
    
    desktop->active = false;
    desktop->window_count = 0;
    strcpy(desktop->name, "Desktop ");
    desktop->name[8] = '1' + new_index;
    desktop->name[9] = '\0';
    
    virtual_desktops.desktop_count++;
    
    animate_new_desktop_creation(desktop);
}

void switch_virtual_desktop(uint32_t desktop_index) {
    if (desktop_index >= virtual_desktops.desktop_count) return;
    if (desktop_index == virtual_desktops.active_desktop) return;
    
    virtual_desktops.desktops[virtual_desktops.active_desktop].active = false;
    virtual_desktops.desktops[desktop_index].active = true;
    
    animate_desktop_switch(virtual_desktops.active_desktop, desktop_index);
    
    virtual_desktops.active_desktop = desktop_index;
    
    hide_inactive_desktop_windows();
    show_active_desktop_windows();
}

void show_notification(const char* title, const char* message, notification_type_t type, uint32_t duration) {
    notification_t* notification = create_notification();
    if (!notification) return;
    
    strcpy(notification->title, title);
    strcpy(notification->message, message);
    notification->type = type;
    notification->duration = duration;
    notification->timestamp = get_system_time();
    notification->visible = true;
    
    switch (type) {
        case NOTIFICATION_INFO:
            notification->icon = "/icons/info.png";
            notification->color = create_color(0, 120, 215, 255);
            break;
        case NOTIFICATION_WARNING:
            notification->icon = "/icons/warning.png";
            notification->color = create_color(255, 140, 0, 255);
            break;
        case NOTIFICATION_ERROR:
            notification->icon = "/icons/error.png";
            notification->color = create_color(255, 69, 58, 255);
            break;
        case NOTIFICATION_SUCCESS:
            notification->icon = "/icons/success.png";
            notification->color = create_color(52, 199, 89, 255);
            break;
    }
    
    animate_notification_show(notification);
    add_to_notification_center(notification);
    play_notification_sound(type);
}