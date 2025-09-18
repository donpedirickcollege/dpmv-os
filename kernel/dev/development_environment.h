#ifndef DEVELOPMENT_ENVIRONMENT_H
#define DEVELOPMENT_ENVIRONMENT_H

#include <stdint.h>
#include <stdbool.h>

#define MAX_IDE_INSTANCES 16
#define MAX_COMPILERS 32
#define MAX_DEBUGGERS 16
#define MAX_BUILD_ENGINES 16
#define MAX_VCS_SYSTEMS 8
#define MAX_PROJECT_TEMPLATES 32
#define MAX_CODE_ANALYZERS 16
#define MAX_TESTING_FRAMEWORKS 16

#define IDE_INVALID_ID 0xFFFFFFFF

#define LANG_C 0x01
#define LANG_CPP 0x02
#define LANG_RUST 0x04
#define LANG_GO 0x08
#define LANG_PYTHON 0x10
#define LANG_JAVASCRIPT 0x20
#define LANG_JAVA 0x40
#define LANG_CSHARP 0x80

typedef enum {
    IDE_STATE_INITIALIZING,
    IDE_STATE_READY,
    IDE_STATE_COMPILING,
    IDE_STATE_DEBUGGING,
    IDE_STATE_TESTING,
    IDE_STATE_ERROR
} ide_state_t;

typedef enum {
    OPTIMIZATION_NONE,
    OPTIMIZATION_DEBUG,
    OPTIMIZATION_SIZE,
    OPTIMIZATION_SPEED,
    OPTIMIZATION_AGGRESSIVE
} optimization_level_t;

typedef struct {
    char name[128];
    char executable_path[256];
    char cpp_executable_path[256];
    uint32_t supported_languages;
    char version[32];
    bool available;
} compiler_t;

typedef struct {
    char name[128];
    char executable_path[256];
    uint32_t supported_languages;
    bool available;
} debugger_t;

typedef struct {
    char name[128];
    char executable_path[256];
    char build_file[64];
    bool available;
} build_engine_t;

typedef struct {
    char name[64];
    char executable_path[256];
    char metadata_dir[64];
    bool available;
} vcs_system_t;

typedef struct {
    char name[128];
    char template_path[256];
    char description[512];
    uint32_t language;
    bool available;
} project_template_t;

typedef struct {
    char name[128];
    char executable_path[256];
    uint32_t supported_languages;
    bool available;
} code_analyzer_tool_t;

typedef struct {
    char name[128];
    uint32_t language;
    char library_path[256];
    bool available;
} testing_framework_tool_t;

typedef struct {
    optimization_level_t optimization;
    bool debug_symbols;
    bool warnings_as_errors;
    bool static_analysis;
    bool run_tests;
    char additional_flags[512];
} compiler_options_t;

typedef struct {
    bool attach_to_process;
    uint32_t process_id;
    bool remote_debugging;
    char remote_host[256];
    uint16_t remote_port;
    char symbol_path[512];
} debug_options_t;

typedef struct {
    uint32_t id;
    char name[128];
    char project_path[512];
    ide_state_t state;
    
    uint64_t creation_time;
    uint32_t open_files;
    uint32_t active_language;
    
    void* ui_context;
    void* editor_context;
    void* project_context;
} ide_instance_t;

typedef struct {
    uint32_t language;
    char project_root[512];
    char main_file[256];
    char build_file[256];
    char test_directory[256];
    uint32_t file_count;
    uint64_t total_size;
} project_info_t;

typedef struct {
    bool success;
    char output_file[512];
    char error_message[1024];
    uint32_t warning_count;
    uint32_t error_count;
    uint64_t compilation_time;
} compilation_result_t;

typedef struct {
    debugger_t* debugger;
    char executable_path[512];
    debug_options_t options;
    uint32_t session_id;
    bool active;
    void* ui_context;
} debug_session_t;

typedef struct {
    uint32_t issues_found;
    uint32_t critical_issues;
    uint32_t major_issues;
    uint32_t minor_issues;
    uint32_t code_smells;
    float maintainability_index;
    float complexity_score;
} analysis_result_t;

typedef struct {
    analysis_result_t combined_result;
    char report_file[512];
    uint64_t analysis_time;
} analysis_report_t;

typedef struct {
    uint32_t tests_run;
    uint32_t tests_passed;
    uint32_t tests_failed;
    uint32_t tests_skipped;
    float coverage_percentage;
    uint64_t execution_time;
    char* failure_details;
} test_result_t;

typedef struct {
    build_engine_t engines[MAX_BUILD_ENGINES];
    uint32_t build_engine_count;
    bool continuous_integration;
    bool automated_testing;
} build_system_t;

typedef struct {
    vcs_system_t systems[MAX_VCS_SYSTEMS];
    uint32_t vcs_system_count;
    bool git_integration;
    char default_remote[256];
} version_control_t;

typedef struct {
    project_template_t templates[MAX_PROJECT_TEMPLATES];
    uint32_t template_count;
    char workspace_path[512];
} project_manager_t;

typedef struct {
    code_analyzer_tool_t analyzers[MAX_CODE_ANALYZERS];
    uint32_t analyzer_count;
    bool auto_analysis;
    bool real_time_checking;
} code_analyzer_t;

typedef struct {
    testing_framework_tool_t frameworks[MAX_TESTING_FRAMEWORKS];
    uint32_t framework_count;
    bool auto_testing;
    bool coverage_analysis;
} testing_framework_t;

typedef struct {
    char suite_name[128];
    uint8_t version_major;
    uint8_t version_minor;
    bool initialized;
    
    uint32_t active_ide_instances;
    uint32_t compiler_count;
    uint32_t debugger_count;
    
    uint32_t projects_created;
    uint32_t compilations_performed;
    uint32_t debug_sessions;
    uint32_t tests_executed;
    
    char development_root[512];
} development_environment_t;

void init_development_environment(void);
void cleanup_development_environment(void);

void setup_development_tools(void);
void initialize_compilers(void);
void initialize_debuggers(void);
void setup_build_system(void);
void initialize_version_control(void);
void setup_project_management(void);
void initialize_code_analysis(void);
void setup_testing_framework(void);
void create_development_workspace(void);

void install_development_tools(void);
void setup_environment_variables(void);
void create_development_shortcuts(void);
void setup_cross_compilers(void);
void configure_optimization_levels(void);
void setup_debugging_symbols(void);
void configure_breakpoint_system(void);
void setup_continuous_integration(void);
void configure_build_automation(void);
void setup_git_integration(void);
void configure_merge_tools(void);
void setup_repository_hosting(void);
void create_project_templates(void);
void setup_workspace_management(void);
void setup_linting_rules(void);
void configure_code_formatting(void);
void setup_test_automation(void);
void configure_coverage_analysis(void);

void register_compiler(const char* name, const char* path, const char* cpp_path, 
                      uint32_t languages, const char* version);
void register_debugger(const char* name, const char* path, uint32_t languages);
void register_build_engine(const char* name, const char* path, const char* build_file);
void register_vcs_system(const char* name, const char* path, const char* metadata_dir);
void register_project_template(const char* name, const char* path);
void register_code_analyzer(const char* name, const char* path, uint32_t languages);
void register_testing_framework(const char* name, uint32_t language, const char* path);

uint32_t create_ide_instance(const char* project_path);
void cleanup_ide_instance(ide_instance_t* ide);
int initialize_ide_ui(ide_instance_t* ide);
void setup_ide_workspace(ide_instance_t* ide);
void load_project_files(ide_instance_t* ide);
void initialize_language_server(ide_instance_t* ide);
void setup_syntax_highlighting(ide_instance_t* ide);
void configure_autocomplete(ide_instance_t* ide);

int compile_project(const char* project_path, compiler_options_t* options);
compilation_result_t execute_compilation(compiler_t* compiler, project_info_t* project, 
                                        compiler_options_t* options);
void display_compilation_errors(compilation_result_t* result);

int debug_application(const char* executable_path, debug_options_t* options);
debug_session_t* create_debug_session(debugger_t* debugger, const char* executable_path, 
                                     debug_options_t* options);
void cleanup_debug_session(debug_session_t* session);
int launch_debugger_ui(debug_session_t* session);

int create_new_project(const char* template_name, const char* project_name, const char* location);
int copy_template_files(project_template_t* template, const char* project_path);
int customize_project_files(const char* project_path, const char* project_name);
int initialize_project_vcs(const char* project_path);

void run_code_analysis(const char* project_path);
analysis_result_t run_analyzer(code_analyzer_tool_t* analyzer, project_info_t* project);
void merge_analysis_results(analysis_report_t* report, analysis_result_t* result);
void generate_analysis_report(analysis_report_t* report, const char* project_path);
void display_analysis_summary(analysis_report_t* report);

void run_project_tests(project_info_t* project);
test_result_t execute_tests(testing_framework_tool_t* framework, project_info_t* project);
void display_test_failures(test_result_t* result);

void run_static_analysis(project_info_t* project);
void show_development_status(void);
void list_project_templates(void);

project_info_t* analyze_project_structure(const char* project_path);
void cleanup_project_info(project_info_t* project);
compiler_t* select_appropriate_compiler(uint32_t language);
debugger_t* select_appropriate_debugger(const char* executable_path);
project_template_t* find_project_template(const char* name);
testing_framework_tool_t* find_testing_framework(uint32_t language);

const char* ide_state_to_string(ide_state_t state);
const char* optimization_level_to_string(optimization_level_t level);
const char* language_to_string(uint32_t language);

void cleanup_build_system(void);
void cleanup_version_control(void);
void cleanup_code_analysis(void);
void cleanup_testing_framework(void);

int create_directory(const char* path);
int create_directory_recursive(const char* path);
uint64_t get_current_timestamp(void);
void* kmalloc(size_t size);
void kfree(void* ptr);

#endif