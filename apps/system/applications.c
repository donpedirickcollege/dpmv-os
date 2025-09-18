#include "applications.h"
#include "windows11_ui.h"
#include "kernel.h"
#include "memory.h"
#include "security.h"

static dpmv_browser_t dpmv_browser;
static dpmv_security_center_t security_center;
static dpmv_office_suite_t office_suite;
static dpmv_terminal_t terminal;
static dpmv_calculator_t calculator;
static dpmv_media_player_t media_player;

void init_system_applications(void) {
    init_dpmv_browser();
    init_security_center();
    init_office_suite();
    init_terminal_application();
    init_calculator_application();
    init_media_player();
    init_mail_client();
    init_teams_application();
    init_development_ide();
    
    register_application_callbacks();
    setup_application_icons();
    load_application_settings();
}

void init_dpmv_browser(void) {
    dpmv_browser.window = create_window(200, 100, 1200, 800, "DPMV Browser");
    dpmv_browser.window->min_width = 800;
    dpmv_browser.window->min_height = 600;
    
    dpmv_browser.address_bar.x = 120;
    dpmv_browser.address_bar.y = 45;
    dpmv_browser.address_bar.width = 800;
    dpmv_browser.address_bar.height = 36;
    dpmv_browser.address_bar.corner_radius = 18;
    dpmv_browser.address_bar.background_color = create_color(255, 255, 255, 25);
    
    strcpy(dpmv_browser.address_bar.placeholder, "Search with DPMV or enter address");
    strcpy(dpmv_browser.home_url, "https://donpedrickcollege.tech");
    strcpy(dpmv_browser.current_url, dpmv_browser.home_url);
    
    dpmv_browser.tabs_count = 1;
    dpmv_browser.active_tab = 0;
    
    create_browser_tab("Don Pedrick College", dpmv_browser.home_url);
    setup_browser_toolbar();
    setup_security_indicators();
    init_ad_blocker();
    init_privacy_protection();
}

void create_browser_tab(const char* title, const char* url) {
    if (dpmv_browser.tabs_count >= MAX_BROWSER_TABS) return;
    
    browser_tab_t* tab = &dpmv_browser.tabs[dpmv_browser.tabs_count];
    strcpy(tab->title, title);
    strcpy(tab->url, url);
    tab->loading = false;
    tab->secure = strncmp(url, "https://", 8) == 0;
    tab->favicon = load_favicon(url);
    tab->history_index = 0;
    tab->history_count = 1;
    strcpy(tab->history[0], url);
    
    dpmv_browser.tabs_count++;
    dpmv_browser.active_tab = dpmv_browser.tabs_count - 1;
}

void setup_browser_toolbar(void) {
    browser_toolbar_t* toolbar = &dpmv_browser.toolbar;
    toolbar->height = 40;
    toolbar->background_color = create_color(32, 32, 32, 242);
    
    add_toolbar_button("back", "/icons/back.png", "Go back", browser_back_callback);
    add_toolbar_button("forward", "/icons/forward.png", "Go forward", browser_forward_callback);
    add_toolbar_button("refresh", "/icons/refresh.png", "Reload", browser_refresh_callback);
    add_toolbar_button("home", "/icons/home.png", "Home", browser_home_callback);
    add_toolbar_button("bookmarks", "/icons/bookmarks.png", "Bookmarks", browser_bookmarks_callback);
    add_toolbar_button("settings", "/icons/settings.png", "Settings", browser_settings_callback);
    add_toolbar_button("security", "/icons/shield.png", "Security Center", security_center_callback);
}

void init_security_center(void) {
    security_center.window = create_window(150, 80, 1400, 900, "DPMV Security Center");
    security_center.window->min_width = 1000;
    security_center.window->min_height = 700;
    
    security_center.threat_level = THREAT_LEVEL_LOW;
    security_center.real_time_protection = true;
    security_center.firewall_enabled = true;
    security_center.scan_running = false;
    security_center.last_scan_time = 0;
    security_center.threats_detected = 0;
    security_center.threats_blocked = 0;
    
    create_security_dashboard();
    init_penetration_tools_panel();
    init_threat_monitor_panel();
    init_firewall_panel();
    init_encryption_panel();
    setup_security_alerts();
}

void create_security_dashboard(void) {
    security_dashboard_t* dashboard = &security_center.dashboard;
    
    add_security_card("Real-time Protection", "Active", SECURITY_STATUS_ACTIVE, "/icons/realtime.png");
    add_security_card("Firewall", "Enabled", SECURITY_STATUS_ACTIVE, "/icons/firewall.png");
    add_security_card("Threat Monitoring", "Monitoring", SECURITY_STATUS_ACTIVE, "/icons/monitor.png");
    add_security_card("Virus Scan", "Clean", SECURITY_STATUS_CLEAN, "/icons/scan.png");
    add_security_card("Network Security", "Protected", SECURITY_STATUS_ACTIVE, "/icons/network-shield.png");
    add_security_card("Data Encryption", "Encrypted", SECURITY_STATUS_ACTIVE, "/icons/encryption.png");
    
    dashboard->penetration_tools_available = 600;
    dashboard->last_threat_scan = get_system_time();
    dashboard->security_score = 98;
}

void init_penetration_tools_panel(void) {
    pen_tools_panel_t* panel = &security_center.pen_tools_panel;
    
    add_tool_category("Network Analysis", 45, "/icons/network-tools.png");
    add_tool_item("Nmap", "Network scanner and mapper", "nmap", true);
    add_tool_item("Wireshark", "Network protocol analyzer", "wireshark", true);
    add_tool_item("Netcat", "Networking utility", "nc", true);
    add_tool_item("Masscan", "Fast port scanner", "masscan", true);
    add_tool_item("Zmap", "Internet-wide scanner", "zmap", true);
    
    add_tool_category("Web Security", 38, "/icons/web-tools.png");
    add_tool_item("Burp Suite", "Web security testing", "burpsuite", true);
    add_tool_item("OWASP ZAP", "Web application scanner", "zaproxy", true);
    add_tool_item("SQLMap", "SQL injection tester", "sqlmap", true);
    add_tool_item("Nikto", "Web server scanner", "nikto", true);
    add_tool_item("DirBuster", "Directory brute forcer", "dirbuster", true);
    
    add_tool_category("Exploitation", 52, "/icons/exploit-tools.png");
    add_tool_item("Metasploit", "Exploitation framework", "msfconsole", true);
    add_tool_item("Armitage", "Metasploit GUI", "armitage", true);
    add_tool_item("BeEF", "Browser exploitation", "beef", true);
    add_tool_item("SET", "Social engineering toolkit", "setoolkit", true);
    
    add_tool_category("Wireless Security", 29, "/icons/wireless-tools.png");
    add_tool_item("Aircrack-ng", "WiFi security auditing", "aircrack-ng", true);
    add_tool_item("Reaver", "WPS attack tool", "reaver", true);
    add_tool_item("Kismet", "Wireless detector", "kismet", true);
    add_tool_item("Wifite", "WiFi attack automation", "wifite", true);
    
    add_tool_category("Digital Forensics", 67, "/icons/forensics-tools.png");
    add_tool_item("Autopsy", "Digital forensics platform", "autopsy", true);
    add_tool_item("Volatility", "Memory forensics", "volatility", true);
    add_tool_item("Sleuth Kit", "File system analysis", "sleuthkit", true);
    add_tool_item("Foremost", "File carving tool", "foremost", true);
    
    add_tool_category("Password Attacks", 34, "/icons/password-tools.png");
    add_tool_item("John the Ripper", "Password cracker", "john", true);
    add_tool_item("Hashcat", "Advanced password recovery", "hashcat", true);
    add_tool_item("Hydra", "Network logon cracker", "hydra", true);
    add_tool_item("Medusa", "Parallel login brute-forcer", "medusa", true);
    
    add_tool_category("Cryptography", 25, "/icons/crypto-tools.png");
    add_tool_item("OpenSSL", "Cryptography toolkit", "openssl", true);
    add_tool_item("GPG", "GNU privacy guard", "gpg", true);
    add_tool_item("Steghide", "Steganography tool", "steghide", true);
    
    panel->total_tools = 600;
    panel->categories_count = 7;
    panel->search_enabled = true;
}

void init_office_suite(void) {
    office_suite.word_processor.window = NULL;
    office_suite.spreadsheet.window = NULL;
    office_suite.presentation.window = NULL;
    
    office_suite.recent_documents_count = 0;
    office_suite.templates_count = 0;
    
    setup_office_templates();
    init_document_formats();
    setup_collaboration_features();
}

void init_dpmv_word(void) {
    if (office_suite.word_processor.window) return;
    
    office_suite.word_processor.window = create_window(100, 50, 1200, 800, "DPMV Word");
    office_suite.word_processor.window->min_width = 800;
    office_suite.word_processor.window->min_height = 600;
    
    word_processor_t* word = &office_suite.word_processor;
    word->document_width = 8.5 * 96;
    word->document_height = 11 * 96;
    word->zoom_level = 100;
    word->font_size = 12;
    strcpy(word->font_family, "Calibri");
    word->bold = false;
    word->italic = false;
    word->underline = false;
    word->text_alignment = TEXT_ALIGN_LEFT;
    
    create_word_ribbon();
    create_document_canvas(word);
    setup_spell_checker();
    setup_grammar_checker();
    init_auto_save();
}

void init_dpmv_excel(void) {
    if (office_suite.spreadsheet.window) return;
    
    office_suite.spreadsheet.window = create_window(120, 70, 1300, 800, "DPMV Excel");
    office_suite.spreadsheet.window->min_width = 900;
    office_suite.spreadsheet.window->min_height = 600;
    
    spreadsheet_t* excel = &office_suite.spreadsheet;
    excel->rows = 1048576;
    excel->columns = 16384;
    excel->active_cell.row = 1;
    excel->active_cell.col = 1;
    excel->selected_range.start_row = 1;
    excel->selected_range.start_col = 1;
    excel->selected_range.end_row = 1;
    excel->selected_range.end_col = 1;
    
    create_excel_ribbon();
    create_spreadsheet_grid(excel);
    init_formula_engine();
    setup_chart_engine();
    init_pivot_tables();
}

void init_dpmv_powerpoint(void) {
    if (office_suite.presentation.window) return;
    
    office_suite.presentation.window = create_window(140, 90, 1400, 900, "DPMV PowerPoint");
    office_suite.presentation.window->min_width = 1000;
    office_suite.presentation.window->min_height = 700;
    
    presentation_t* ppt = &office_suite.presentation;
    ppt->slide_count = 1;
    ppt->current_slide = 0;
    ppt->slide_width = 1920;
    ppt->slide_height = 1080;
    ppt->presentation_mode = false;
    
    create_powerpoint_ribbon();
    create_slide_thumbnails_panel(ppt);
    create_slide_canvas(ppt);
    setup_animation_engine();
    setup_transition_effects();
    init_presenter_view();
}

void init_terminal_application(void) {
    terminal.window = create_window(300, 200, 1000, 600, "DPMV Terminal");
    terminal.window->min_width = 400;
    terminal.window->min_height = 300;
    
    terminal.background_color = create_color(12, 12, 12, 245);
    terminal.text_color = create_color(255, 255, 255, 255);
    terminal.cursor_color = create_color(255, 255, 255, 255);
    terminal.selection_color = create_color(255, 255, 255, 51);
    
    strcpy(terminal.font_family, "Consolas");
    terminal.font_size = 14;
    terminal.line_height = 18;
    
    terminal.rows = 30;
    terminal.columns = 80;
    terminal.cursor_row = 0;
    terminal.cursor_col = 0;
    terminal.cursor_visible = true;
    terminal.cursor_blink = true;
    
    init_terminal_buffer();
    setup_shell_integration();
    init_command_history();
    setup_tab_completion();
    load_terminal_themes();
    
    print_terminal_welcome();
}

void print_terminal_welcome(void) {
    terminal_print("Don Pedrick College OS Terminal\n");
    terminal_print("DPMV OS v0.1 test\n");
    terminal_print("Developed by Dineth Nethsara\n");
    terminal_print("Support: +94741566800\n");
    terminal_print("Website: donpedrickcollege.tech\n\n");
    terminal_print("Type 'help' for available commands.\n");
    terminal_print("Type 'security-tools' to access penetration testing suite.\n\n");
    terminal_show_prompt();
}

void terminal_show_prompt(void) {
    char prompt[256];
    snprintf(prompt, sizeof(prompt), "dpmv@%s:~$ ", get_hostname());
    terminal_print(prompt);
}

void init_calculator_application(void) {
    calculator.window = create_window(400, 250, 350, 500, "Calculator");
    calculator.window->min_width = 320;
    calculator.window->min_height = 450;
    calculator.window->resizable = false;
    
    calculator.display_value = 0.0;
    calculator.memory_value = 0.0;
    calculator.operation = CALC_OP_NONE;
    calculator.previous_value = 0.0;
    calculator.new_number = true;
    calculator.error_state = false;
    
    strcpy(calculator.display_text, "0");
    
    create_calculator_buttons();
    setup_calculator_layouts();
}

void create_calculator_buttons(void) {
    calc_button_t* buttons = calculator.buttons;
    
    add_calc_button(0, "C", 10, 100, 80, 60, BUTTON_CLEAR, create_color(255, 69, 58, 255));
    add_calc_button(1, "CE", 95, 100, 80, 60, BUTTON_CLEAR_ENTRY, create_color(255, 149, 0, 255));
    add_calc_button(2, "⌫", 180, 100, 80, 60, BUTTON_BACKSPACE, create_color(255, 149, 0, 255));
    add_calc_button(3, "÷", 265, 100, 80, 60, BUTTON_DIVIDE, create_color(255, 149, 0, 255));
    
    add_calc_button(4, "7", 10, 165, 80, 60, BUTTON_SEVEN, create_color(99, 99, 102, 255));
    add_calc_button(5, "8", 95, 165, 80, 60, BUTTON_EIGHT, create_color(99, 99, 102, 255));
    add_calc_button(6, "9", 180, 165, 80, 60, BUTTON_NINE, create_color(99, 99, 102, 255));
    add_calc_button(7, "×", 265, 165, 80, 60, BUTTON_MULTIPLY, create_color(255, 149, 0, 255));
    
    add_calc_button(8, "4", 10, 230, 80, 60, BUTTON_FOUR, create_color(99, 99, 102, 255));
    add_calc_button(9, "5", 95, 230, 80, 60, BUTTON_FIVE, create_color(99, 99, 102, 255));
    add_calc_button(10, "6", 180, 230, 80, 60, BUTTON_SIX, create_color(99, 99, 102, 255));
    add_calc_button(11, "-", 265, 230, 80, 60, BUTTON_SUBTRACT, create_color(255, 149, 0, 255));
    
    add_calc_button(12, "1", 10, 295, 80, 60, BUTTON_ONE, create_color(99, 99, 102, 255));
    add_calc_button(13, "2", 95, 295, 80, 60, BUTTON_TWO, create_color(99, 99, 102, 255));
    add_calc_button(14, "3", 180, 295, 80, 60, BUTTON_THREE, create_color(99, 99, 102, 255));
    add_calc_button(15, "+", 265, 295, 80, 125, BUTTON_ADD, create_color(255, 149, 0, 255));
    
    add_calc_button(16, "0", 10, 360, 165, 60, BUTTON_ZERO, create_color(99, 99, 102, 255));
    add_calc_button(17, ".", 180, 360, 80, 60, BUTTON_DECIMAL, create_color(99, 99, 102, 255));
    add_calc_button(18, "=", 265, 360, 80, 60, BUTTON_EQUALS, create_color(255, 149, 0, 255));
    
    calculator.button_count = 19;
}

void init_media_player(void) {
    media_player.window = create_window(200, 150, 1000, 700, "DPMV Media Player");
    media_player.window->min_width = 640;
    media_player.window->min_height = 480;
    
    media_player.state = MEDIA_STATE_STOPPED;
    media_player.position = 0;
    media_player.duration = 0;
    media_player.volume = 50;
    media_player.muted = false;
    media_player.fullscreen = false;
    media_player.repeat_mode = REPEAT_NONE;
    media_player.shuffle_enabled = false;
    
    create_media_controls();
    setup_media_formats();
    init_audio_engine();
    init_video_decoder();
    setup_playlist_manager();
}

void explorer_callback(void) {
    if (!desktop_env.file_explorer.width) {
        init_file_explorer();
    }
    
    window_t* explorer_window = create_window(100, 80, 
                                            desktop_env.file_explorer.width,
                                            desktop_env.file_explorer.height,
                                            "File Explorer");
    
    show_window(explorer_window);
    focus_window(explorer_window);
    
    render_file_explorer(explorer_window);
}

void browser_callback(void) {
    if (!dpmv_browser.window) {
        init_dpmv_browser();
    }
    
    show_window(dpmv_browser.window);
    focus_window(dpmv_browser.window);
    
    render_browser_window();
}

void security_callback(void) {
    if (!security_center.window) {
        init_security_center();
    }
    
    show_window(security_center.window);
    focus_window(security_center.window);
    
    render_security_center();
    update_threat_statistics();
}

void calculator_callback(void) {
    if (!calculator.window) {
        init_calculator_application();
    }
    
    show_window(calculator.window);
    focus_window(calculator.window);
    
    render_calculator();
}

void notepad_callback(void) {
    init_dpmv_word();
    show_window(office_suite.word_processor.window);
    focus_window(office_suite.word_processor.window);
    render_word_processor();
}

void teams_callback(void) {
    window_t* teams_window = create_window(150, 100, 1200, 800, "DPMV Teams");
    show_window(teams_window);
    focus_window(teams_window);
    
    render_teams_interface(teams_window);
    show_notification("DPMV Teams", "Welcome to DPMV Teams - Don Pedrick College Communication Platform", NOTIFICATION_INFO, 3000);
}

void execute_penetration_tool(const char* tool_name, const char* args) {
    char command[512];
    snprintf(command, sizeof(command), "dpmv-%s %s", tool_name, args);
    
    process_t* tool_process = create_process((void*)execute_shell_command, command, PRIVILEGE_USER);
    if (tool_process) {
        show_notification("Security Tool", "Launching penetration testing tool", NOTIFICATION_INFO, 2000);
    } else {
        show_notification("Error", "Failed to launch security tool", NOTIFICATION_ERROR, 3000);
    }
}

void render_file_explorer(window_t* window) {
    canvas_t* canvas = window->canvas;
    clear_canvas(canvas, desktop_env.file_explorer.background_color);
    
    apply_glassmorphic_effect(canvas, desktop_env.file_explorer.background_color, 
                             desktop_env.file_explorer.blur_radius,
                             desktop_env.file_explorer.corner_radius);
    
    render_explorer_sidebar(canvas);
    render_explorer_toolbar(canvas);
    render_file_list(canvas);
    render_status_bar(canvas);
}

void render_browser_window(void) {
    canvas_t* canvas = dpmv_browser.window->canvas;
    clear_canvas(canvas, create_color(32, 32, 32, 242));
    
    render_browser_tabs(canvas);
    render_browser_toolbar(canvas);
    render_address_bar(canvas);
    render_web_content(canvas);
    render_security_indicators(canvas);
}

void render_security_center(void) {
    canvas_t* canvas = security_center.window->canvas;
    clear_canvas(canvas, create_color(32, 32, 32, 242));
    
    render_security_dashboard(canvas);
    render_threat_monitor(canvas);
    render_penetration_tools(canvas);
    render_firewall_status(canvas);
    render_security_alerts(canvas);
}