#ifndef APPLICATIONS_H
#define APPLICATIONS_H

#include <stdint.h>
#include <stdbool.h>
#include "windows11_ui.h"

#define MAX_BROWSER_TABS 20
#define MAX_BOOKMARKS 100
#define MAX_HISTORY_ENTRIES 1000
#define MAX_SECURITY_TOOLS 600
#define MAX_DOCUMENTS 50
#define MAX_CALCULATOR_BUTTONS 20
#define MAX_MEDIA_FORMATS 50
#define MAX_TERMINAL_LINES 1000

typedef enum {
    THREAT_LEVEL_LOW = 0,
    THREAT_LEVEL_MEDIUM = 1,
    THREAT_LEVEL_HIGH = 2,
    THREAT_LEVEL_CRITICAL = 3
} threat_level_t;

typedef enum {
    SECURITY_STATUS_ACTIVE = 0,
    SECURITY_STATUS_INACTIVE = 1,
    SECURITY_STATUS_CLEAN = 2,
    SECURITY_STATUS_WARNING = 3,
    SECURITY_STATUS_CRITICAL = 4
} security_status_t;

typedef enum {
    TEXT_ALIGN_LEFT = 0,
    TEXT_ALIGN_CENTER = 1,
    TEXT_ALIGN_RIGHT = 2,
    TEXT_ALIGN_JUSTIFY = 3
} text_alignment_t;

typedef enum {
    CALC_OP_NONE = 0,
    CALC_OP_ADD = 1,
    CALC_OP_SUBTRACT = 2,
    CALC_OP_MULTIPLY = 3,
    CALC_OP_DIVIDE = 4
} calculator_operation_t;

typedef enum {
    BUTTON_ZERO, BUTTON_ONE, BUTTON_TWO, BUTTON_THREE, BUTTON_FOUR,
    BUTTON_FIVE, BUTTON_SIX, BUTTON_SEVEN, BUTTON_EIGHT, BUTTON_NINE,
    BUTTON_ADD, BUTTON_SUBTRACT, BUTTON_MULTIPLY, BUTTON_DIVIDE,
    BUTTON_EQUALS, BUTTON_DECIMAL, BUTTON_CLEAR, BUTTON_CLEAR_ENTRY,
    BUTTON_BACKSPACE
} calculator_button_t;

typedef enum {
    MEDIA_STATE_STOPPED = 0,
    MEDIA_STATE_PLAYING = 1,
    MEDIA_STATE_PAUSED = 2,
    MEDIA_STATE_BUFFERING = 3
} media_state_t;

typedef enum {
    REPEAT_NONE = 0,
    REPEAT_ONE = 1,
    REPEAT_ALL = 2
} repeat_mode_t;

typedef struct {
    char title[128];
    char url[512];
    char favicon[256];
    bool loading;
    bool secure;
    char history[100][512];
    uint32_t history_count;
    uint32_t history_index;
} browser_tab_t;

typedef struct {
    uint32_t height;
    color_t background_color;
    void* buttons[10];
    uint32_t button_count;
} browser_toolbar_t;

typedef struct {
    uint32_t x, y, width, height;
    uint32_t corner_radius;
    color_t background_color;
    char placeholder[128];
    char text[512];
    uint32_t cursor_position;
    bool focused;
    bool secure_connection;
} browser_address_bar_t;

typedef struct {
    window_t* window;
    browser_tab_t tabs[MAX_BROWSER_TABS];
    uint32_t tabs_count;
    uint32_t active_tab;
    browser_toolbar_t toolbar;
    browser_address_bar_t address_bar;
    char home_url[256];
    char current_url[512];
    void* bookmarks[MAX_BOOKMARKS];
    uint32_t bookmark_count;
    bool ad_blocker_enabled;
    bool privacy_mode;
    bool javascript_enabled;
} dpmv_browser_t;

typedef struct {
    char name[64];
    char status[32];
    security_status_t status_type;
    char icon[256];
    uint64_t last_updated;
} security_card_t;

typedef struct {
    security_card_t cards[10];
    uint32_t card_count;
    uint32_t penetration_tools_available;
    uint64_t last_threat_scan;
    uint32_t security_score;
} security_dashboard_t;

typedef struct {
    char name[64];
    char description[256];
    char command[128];
    bool installed;
    char icon[256];
    char category[64];
} security_tool_t;

typedef struct {
    char name[64];
    uint32_t tool_count;
    char icon[256];
    security_tool_t tools[100];
} tool_category_t;

typedef struct {
    tool_category_t categories[10];
    uint32_t categories_count;
    uint32_t total_tools;
    bool search_enabled;
    char search_query[128];
} pen_tools_panel_t;

typedef struct {
    window_t* window;
    threat_level_t threat_level;
    bool real_time_protection;
    bool firewall_enabled;
    bool scan_running;
    uint64_t last_scan_time;
    uint32_t threats_detected;
    uint32_t threats_blocked;
    security_dashboard_t dashboard;
    pen_tools_panel_t pen_tools_panel;
    void* threat_monitor_panel;
    void* firewall_panel;
    void* encryption_panel;
} dpmv_security_center_t;

typedef struct {
    window_t* window;
    uint32_t document_width;
    uint32_t document_height;
    uint32_t zoom_level;
    char font_family[64];
    uint32_t font_size;
    bool bold;
    bool italic;
    bool underline;
    text_alignment_t text_alignment;
    color_t text_color;
    color_t background_color;
    canvas_t* document_canvas;
    void* ribbon;
    void* ruler;
    bool spell_check_enabled;
    bool grammar_check_enabled;
} word_processor_t;

typedef struct {
    uint32_t row;
    uint32_t col;
} cell_reference_t;

typedef struct {
    cell_reference_t start;
    cell_reference_t end;
} cell_range_t;

typedef struct {
    uint32_t start_row, start_col;
    uint32_t end_row, end_col;
} selected_range_t;

typedef struct {
    window_t* window;
    uint32_t rows;
    uint32_t columns;
    cell_reference_t active_cell;
    selected_range_t selected_range;
    void* cell_data;
    void* ribbon;
    void* formula_bar;
    void* sheet_tabs;
    bool formula_mode;
    char current_formula[256];
} spreadsheet_t;

typedef struct {
    uint32_t slide_number;
    canvas_t* content;
    void* animations;
    void* transitions;
    char title[128];
    char notes[512];
} presentation_slide_t;

typedef struct {
    window_t* window;
    presentation_slide_t slides[100];
    uint32_t slide_count;
    uint32_t current_slide;
    uint32_t slide_width;
    uint32_t slide_height;
    bool presentation_mode;
    void* ribbon;
    void* slide_panel;
    void* notes_panel;
    uint32_t animation_count;
    uint32_t transition_count;
} presentation_t;

typedef struct {
    word_processor_t word_processor;
    spreadsheet_t spreadsheet;
    presentation_t presentation;
    void* recent_documents[MAX_DOCUMENTS];
    uint32_t recent_documents_count;
    void* templates[50];
    uint32_t templates_count;
    bool collaboration_enabled;
    bool cloud_sync_enabled;
} dpmv_office_suite_t;

typedef struct {
    char text[16];
    uint32_t x, y, width, height;
    calculator_button_t type;
    color_t background_color;
    color_t text_color;
    bool pressed;
} calc_button_t;

typedef struct {
    window_t* window;
    double display_value;
    double memory_value;
    double previous_value;
    calculator_operation_t operation;
    bool new_number;
    bool error_state;
    char display_text[32];
    calc_button_t buttons[MAX_CALCULATOR_BUTTONS];
    uint32_t button_count;
} dpmv_calculator_t;

typedef struct {
    char line[256];
    color_t color;
    uint64_t timestamp;
} terminal_line_t;

typedef struct {
    window_t* window;
    terminal_line_t buffer[MAX_TERMINAL_LINES];
    uint32_t buffer_size;
    uint32_t current_line;
    uint32_t rows;
    uint32_t columns;
    uint32_t cursor_row;
    uint32_t cursor_col;
    bool cursor_visible;
    bool cursor_blink;
    color_t background_color;
    color_t text_color;
    color_t cursor_color;
    color_t selection_color;
    char font_family[64];
    uint32_t font_size;
    uint32_t line_height;
    char command_history[100][256];
    uint32_t history_count;
    uint32_t history_index;
    char current_command[256];
    uint32_t command_position;
} dpmv_terminal_t;

typedef struct {
    char file_path[512];
    char title[128];
    uint64_t duration;
    uint32_t width;
    uint32_t height;
    uint32_t bitrate;
    uint32_t framerate;
    char format[32];
    char codec[32];
} media_file_t;

typedef struct {
    window_t* window;
    media_state_t state;
    uint64_t position;
    uint64_t duration;
    uint32_t volume;
    bool muted;
    bool fullscreen;
    repeat_mode_t repeat_mode;
    bool shuffle_enabled;
    media_file_t current_file;
    void* playlist;
    void* equalizer;
    void* video_renderer;
    void* audio_engine;
} dpmv_media_player_t;

extern dpmv_browser_t dpmv_browser;
extern dpmv_security_center_t security_center;
extern dpmv_office_suite_t office_suite;
extern dpmv_terminal_t terminal;
extern dpmv_calculator_t calculator;
extern dpmv_media_player_t media_player;

void init_system_applications(void);
void register_application_callbacks(void);
void setup_application_icons(void);
void load_application_settings(void);

void init_dpmv_browser(void);
void init_security_center(void);
void init_office_suite(void);
void init_terminal_application(void);
void init_calculator_application(void);
void init_media_player(void);
void init_mail_client(void);
void init_teams_application(void);
void init_development_ide(void);

void init_dpmv_word(void);
void init_dpmv_excel(void);
void init_dpmv_powerpoint(void);

void create_browser_tab(const char* title, const char* url);
void setup_browser_toolbar(void);
void setup_security_indicators(void);
void init_ad_blocker(void);
void init_privacy_protection(void);

void create_security_dashboard(void);
void init_penetration_tools_panel(void);
void init_threat_monitor_panel(void);
void init_firewall_panel(void);
void init_encryption_panel(void);
void setup_security_alerts(void);

void setup_office_templates(void);
void init_document_formats(void);
void setup_collaboration_features(void);

void create_word_ribbon(void);
void create_document_canvas(word_processor_t* word);
void setup_spell_checker(void);
void setup_grammar_checker(void);
void init_auto_save(void);

void create_excel_ribbon(void);
void create_spreadsheet_grid(spreadsheet_t* excel);
void init_formula_engine(void);
void setup_chart_engine(void);
void init_pivot_tables(void);

void create_powerpoint_ribbon(void);
void create_slide_thumbnails_panel(presentation_t* ppt);
void create_slide_canvas(presentation_t* ppt);
void setup_animation_engine(void);
void setup_transition_effects(void);
void init_presenter_view(void);

void init_terminal_buffer(void);
void setup_shell_integration(void);
void init_command_history(void);
void setup_tab_completion(void);
void load_terminal_themes(void);
void print_terminal_welcome(void);
void terminal_show_prompt(void);
void terminal_print(const char* text);

void create_calculator_buttons(void);
void setup_calculator_layouts(void);
void add_calc_button(uint32_t index, const char* text, uint32_t x, uint32_t y, uint32_t width, uint32_t height, calculator_button_t type, color_t color);

void create_media_controls(void);
void setup_media_formats(void);
void init_audio_engine(void);
void init_video_decoder(void);
void setup_playlist_manager(void);

void add_toolbar_button(const char* id, const char* icon, const char* tooltip, void (*callback)(void));
void add_security_card(const char* name, const char* status, security_status_t status_type, const char* icon);
void add_tool_category(const char* name, uint32_t tool_count, const char* icon);
void add_tool_item(const char* name, const char* description, const char* command, bool installed);

void browser_back_callback(void);
void browser_forward_callback(void);
void browser_refresh_callback(void);
void browser_home_callback(void);
void browser_bookmarks_callback(void);
void browser_settings_callback(void);

void explorer_callback(void);
void browser_callback(void);
void security_callback(void);
void calculator_callback(void);
void notepad_callback(void);
void teams_callback(void);

void execute_penetration_tool(const char* tool_name, const char* args);
void execute_shell_command(const char* command);

void render_file_explorer(window_t* window);
void render_browser_window(void);
void render_security_center(void);
void render_calculator(void);
void render_word_processor(void);
void render_teams_interface(window_t* window);

void render_explorer_sidebar(canvas_t* canvas);
void render_explorer_toolbar(canvas_t* canvas);
void render_file_list(canvas_t* canvas);
void render_status_bar(canvas_t* canvas);

void render_browser_tabs(canvas_t* canvas);
void render_browser_toolbar(canvas_t* canvas);
void render_address_bar(canvas_t* canvas);
void render_web_content(canvas_t* canvas);
void render_security_indicators(canvas_t* canvas);

void render_security_dashboard(canvas_t* canvas);
void render_threat_monitor(canvas_t* canvas);
void render_penetration_tools(canvas_t* canvas);
void render_firewall_status(canvas_t* canvas);
void render_security_alerts(canvas_t* canvas);

void update_threat_statistics(void);
char* get_hostname(void);

#endif