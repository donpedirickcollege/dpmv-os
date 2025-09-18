#ifndef SHELL_H
#define SHELL_H

#include <stdint.h>
#include <stdbool.h>

#define MAX_COMMAND_LENGTH 512
#define MAX_COMMAND_ARGS 32
#define MAX_HISTORY_ENTRIES 100
#define MAX_BUILTIN_COMMANDS 64
#define ACCESS_READ 4
#define ACCESS_WRITE 2
#define ACCESS_EXECUTE 1

typedef int (*command_handler_t)(uint32_t argc, char** args);

typedef struct {
    char name[32];
    char description[128];
    command_handler_t handler;
    bool enabled;
} command_t;

typedef struct {
    bool running;
    char current_command[MAX_COMMAND_LENGTH];
    char current_directory[256];
    char history[MAX_HISTORY_ENTRIES][MAX_COMMAND_LENGTH];
    uint32_t history_count;
    uint32_t history_index;
    color_t prompt_color;
    color_t text_color;
    color_t error_color;
    uint32_t user_id;
    uint32_t group_id;
    char hostname[64];
    char username[32];
} dpmv_shell_t;

extern dpmv_shell_t shell;

void init_shell(void);
void shell_main_loop(void);

void register_builtin_commands(void);
void register_command(const char* name, const char* description, command_handler_t handler);

void print_shell_banner(void);
void show_shell_prompt(void);
void read_command_line(void);
void execute_command(const char* command);
uint32_t parse_command(const char* command, char** args);
command_t* find_builtin_command(const char* name);
void execute_external_program(const char* program, uint32_t argc, char** args);

int cmd_help(uint32_t argc, char** args);
int cmd_ls(uint32_t argc, char** args);
int cmd_cd(uint32_t argc, char** args);
int cmd_pwd(uint32_t argc, char** args);
int cmd_mkdir(uint32_t argc, char** args);
int cmd_rmdir(uint32_t argc, char** args);
int cmd_rm(uint32_t argc, char** args);
int cmd_cp(uint32_t argc, char** args);
int cmd_mv(uint32_t argc, char** args);
int cmd_cat(uint32_t argc, char** args);
int cmd_echo(uint32_t argc, char** args);
int cmd_ps(uint32_t argc, char** args);
int cmd_kill(uint32_t argc, char** args);
int cmd_mount(uint32_t argc, char** args);
int cmd_umount(uint32_t argc, char** args);
int cmd_df(uint32_t argc, char** args);
int cmd_free(uint32_t argc, char** args);
int cmd_uname(uint32_t argc, char** args);
int cmd_clear(uint32_t argc, char** args);
int cmd_exit(uint32_t argc, char** args);
int cmd_shutdown(uint32_t argc, char** args);
int cmd_reboot(uint32_t argc, char** args);

int cmd_nmap(uint32_t argc, char** args);
int cmd_wireshark(uint32_t argc, char** args);
int cmd_metasploit(uint32_t argc, char** args);
int cmd_burpsuite(uint32_t argc, char** args);
int cmd_aircrack(uint32_t argc, char** args);
int cmd_sqlmap(uint32_t argc, char** args);
int cmd_john(uint32_t argc, char** args);
int cmd_hashcat(uint32_t argc, char** args);
int cmd_volatility(uint32_t argc, char** args);
int cmd_autopsy(uint32_t argc, char** args);

int cmd_security_scan(uint32_t argc, char** args);
int cmd_threat_monitor(uint32_t argc, char** args);
int cmd_encrypt_file(uint32_t argc, char** args);
int cmd_create_domain(uint32_t argc, char** args);
int cmd_switch_domain(uint32_t argc, char** args);
int cmd_security_tools(uint32_t argc, char** args);

char getchar(void);
void add_to_history(const char* command);

char* strtok(char* str, const char* delim);
char* strchr(const char* str, int c);
int strcmp(const char* s1, const char* s2);

void setup_environment_variables(void);
void load_shell_history(void);
void shutdown_system(void);
void load_and_execute_elf(const char* path);

int dpmvfs_access(const char* path, int mode);
int snprintf(char* str, size_t size, const char* format, ...);

#endif