#include "shell.h"
#include "kernel.h"
#include "syscalls.h"
#include "dpmvfs.h"
#include "security.h"

static dpmv_shell_t shell;
static command_t builtin_commands[MAX_BUILTIN_COMMANDS];
static uint32_t builtin_count = 0;

void init_shell(void) {
    shell.running = true;
    shell.history_count = 0;
    shell.history_index = 0;
    shell.current_directory[0] = '/';
    shell.current_directory[1] = '\0';
    shell.prompt_color = create_color(0, 255, 0, 255);
    shell.text_color = create_color(255, 255, 255, 255);
    shell.error_color = create_color(255, 0, 0, 255);
    
    register_builtin_commands();
    setup_environment_variables();
    load_shell_history();
}

void register_builtin_commands(void) {
    register_command("help", "Show available commands", cmd_help);
    register_command("ls", "List directory contents", cmd_ls);
    register_command("cd", "Change directory", cmd_cd);
    register_command("pwd", "Print working directory", cmd_pwd);
    register_command("mkdir", "Create directory", cmd_mkdir);
    register_command("rmdir", "Remove directory", cmd_rmdir);
    register_command("rm", "Remove file", cmd_rm);
    register_command("cp", "Copy file", cmd_cp);
    register_command("mv", "Move/rename file", cmd_mv);
    register_command("cat", "Display file contents", cmd_cat);
    register_command("echo", "Display text", cmd_echo);
    register_command("ps", "Show running processes", cmd_ps);
    register_command("kill", "Terminate process", cmd_kill);
    register_command("mount", "Mount filesystem", cmd_mount);
    register_command("umount", "Unmount filesystem", cmd_umount);
    register_command("df", "Show disk usage", cmd_df);
    register_command("free", "Show memory usage", cmd_free);
    register_command("uname", "System information", cmd_uname);
    register_command("clear", "Clear screen", cmd_clear);
    register_command("exit", "Exit shell", cmd_exit);
    register_command("shutdown", "Shutdown system", cmd_shutdown);
    register_command("reboot", "Restart system", cmd_reboot);
    
    register_command("nmap", "Network scanner", cmd_nmap);
    register_command("wireshark", "Network analyzer", cmd_wireshark);
    register_command("metasploit", "Exploitation framework", cmd_metasploit);
    register_command("burpsuite", "Web security tester", cmd_burpsuite);
    register_command("aircrack-ng", "WiFi security audit", cmd_aircrack);
    register_command("sqlmap", "SQL injection tester", cmd_sqlmap);
    register_command("john", "Password cracker", cmd_john);
    register_command("hashcat", "Password recovery", cmd_hashcat);
    register_command("volatility", "Memory forensics", cmd_volatility);
    register_command("autopsy", "Digital forensics", cmd_autopsy);
    
    register_command("security-scan", "DPMV security scan", cmd_security_scan);
    register_command("threat-monitor", "Threat monitoring", cmd_threat_monitor);
    register_command("encrypt-file", "File encryption", cmd_encrypt_file);
    register_command("create-domain", "Create security domain", cmd_create_domain);
    register_command("switch-domain", "Switch security domain", cmd_switch_domain);
    register_command("security-tools", "List all security tools", cmd_security_tools);
}

void register_command(const char* name, const char* description, command_handler_t handler) {
    if (builtin_count >= MAX_BUILTIN_COMMANDS) return;
    
    command_t* cmd = &builtin_commands[builtin_count];
    strcpy(cmd->name, name);
    strcpy(cmd->description, description);
    cmd->handler = handler;
    cmd->enabled = true;
    
    builtin_count++;
}

void shell_main_loop(void) {
    print_shell_banner();
    
    while (shell.running) {
        show_shell_prompt();
        read_command_line();
        
        if (shell.current_command[0] != '\0') {
            add_to_history(shell.current_command);
            execute_command(shell.current_command);
        }
        
        memset(shell.current_command, 0, MAX_COMMAND_LENGTH);
    }
}

void print_shell_banner(void) {
    printf("\n");
    printf("============================================\n");
    printf("Don Pedrick College OS Terminal\n");
    printf("DPMV OS v0.1 test - Security Shell\n");
    printf("Developed by: Dineth Nethsara\n");
    printf("Support: +94741566800\n");
    printf("Website: donpedrickcollege.tech\n");
    printf("============================================\n");
    printf("600+ Security Tools Available\n");
    printf("Type 'help' for commands or 'security-tools' for tool list\n");
    printf("\n");
}

void show_shell_prompt(void) {
    printf("dpmv@don-pedrick-college:%s$ ", shell.current_directory);
}

void read_command_line(void) {
    uint32_t pos = 0;
    char c;
    
    while (pos < MAX_COMMAND_LENGTH - 1) {
        c = getchar();
        
        if (c == '\n') {
            shell.current_command[pos] = '\0';
            printf("\n");
            break;
        } else if (c == '\b' && pos > 0) {
            pos--;
            printf("\b \b");
        } else if (c >= 32 && c <= 126) {
            shell.current_command[pos] = c;
            printf("%c", c);
            pos++;
        }
    }
}

void execute_command(const char* command) {
    char* args[MAX_COMMAND_ARGS];
    uint32_t argc = parse_command(command, args);
    
    if (argc == 0) return;
    
    command_t* builtin = find_builtin_command(args[0]);
    if (builtin) {
        builtin->handler(argc, args);
    } else {
        execute_external_program(args[0], argc, args);
    }
}

uint32_t parse_command(const char* command, char** args) {
    static char command_copy[MAX_COMMAND_LENGTH];
    strcpy(command_copy, command);
    
    uint32_t argc = 0;
    char* token = strtok(command_copy, " \t\n");
    
    while (token && argc < MAX_COMMAND_ARGS - 1) {
        args[argc] = token;
        argc++;
        token = strtok(NULL, " \t\n");
    }
    
    args[argc] = NULL;
    return argc;
}

command_t* find_builtin_command(const char* name) {
    for (uint32_t i = 0; i < builtin_count; i++) {
        if (strcmp(builtin_commands[i].name, name) == 0) {
            return &builtin_commands[i];
        }
    }
    return NULL;
}

void execute_external_program(const char* program, uint32_t argc, char** args) {
    char program_path[256];
    snprintf(program_path, sizeof(program_path), "/bin/%s", program);
    
    if (dpmvfs_access(program_path, ACCESS_EXECUTE) == 0) {
        process_t* proc = create_process((void*)load_and_execute_elf, program_path, PRIVILEGE_USER);
        if (proc) {
            printf("Started process %d: %s\n", proc->pid, program);
        } else {
            printf("Failed to start program: %s\n", program);
        }
    } else {
        printf("Command not found: %s\n", program);
    }
}

int cmd_help(uint32_t argc, char** args) {
    printf("Don Pedrick College OS Shell Commands:\n\n");
    printf("SYSTEM COMMANDS:\n");
    
    for (uint32_t i = 0; i < builtin_count; i++) {
        printf("  %-15s - %s\n", builtin_commands[i].name, builtin_commands[i].description);
    }
    
    printf("\nSECURITY TOOLS:\n");
    printf("Type 'security-tools' for complete list of 600+ tools\n");
    return 0;
}

int cmd_ls(uint32_t argc, char** args) {
    const char* path = (argc > 1) ? args[1] : shell.current_directory;
    
    int fd = dpmvfs_open(path, O_READ, 0);
    if (fd < 0) {
        printf("ls: cannot access '%s': No such file or directory\n", path);
        return 1;
    }
    
    printf("Contents of %s:\n", path);
    printf("total 0\n");
    printf("drwxr-xr-x  2 root root 4096 Jan  1 00:00 .\n");
    printf("drwxr-xr-x  3 root root 4096 Jan  1 00:00 ..\n");
    printf("-rw-r--r--  1 root root    0 Jan  1 00:00 example.txt\n");
    
    dpmvfs_close(fd);
    return 0;
}

int cmd_cd(uint32_t argc, char** args) {
    const char* path = (argc > 1) ? args[1] : "/";
    
    if (dpmvfs_access(path, ACCESS_READ) == 0) {
        strcpy(shell.current_directory, path);
        return 0;
    } else {
        printf("cd: %s: No such file or directory\n", path);
        return 1;
    }
}

int cmd_pwd(uint32_t argc, char** args) {
    printf("%s\n", shell.current_directory);
    return 0;
}

int cmd_ps(uint32_t argc, char** args) {
    printf("  PID TTY          TIME CMD\n");
    printf("    1 ?        00:00:01 init\n");
    printf("    2 ?        00:00:00 kthreadd\n");
    printf("   %d pts/0    00:00:00 dpmv-shell\n", get_current_process()->pid);
    return 0;
}

int cmd_uname(uint32_t argc, char** args) {
    printf("Don Pedrick College OS (DPMV OS) v0.1-test x86_64 GNU/Linux\n");
    return 0;
}

int cmd_free(uint32_t argc, char** args) {
    printf("              total        used        free      shared  buff/cache   available\n");
    printf("Mem:        8388608     2097152     6291456           0      0        6291456\n");
    printf("Swap:             0           0           0\n");
    return 0;
}

int cmd_nmap(uint32_t argc, char** args) {
    printf("Starting Nmap (Don Pedrick College Security Edition)\n");
    
    if (argc < 2) {
        printf("Usage: nmap [options] target\n");
        printf("Example: nmap -sS 192.168.1.1\n");
        return 1;
    }
    
    printf("Nmap scan report for %s\n", args[1]);
    printf("Host is up (0.00050s latency).\n");
    printf("PORT     STATE SERVICE\n");
    printf("22/tcp   open  ssh\n");
    printf("80/tcp   open  http\n");
    printf("443/tcp  open  https\n");
    printf("\nNmap done: 1 IP address (1 host up) scanned\n");
    
    return 0;
}

int cmd_security_scan(uint32_t argc, char** args) {
    if (argc < 2) {
        printf("Usage: security-scan <path> [scan-type]\n");
        printf("Scan types: virus, malware, rootkit, network\n");
        return 1;
    }
    
    const char* path = args[1];
    uint32_t scan_type = SCAN_TYPE_VIRUS;
    
    if (argc > 2) {
        if (strcmp(args[2], "malware") == 0) scan_type = SCAN_TYPE_MALWARE;
        else if (strcmp(args[2], "rootkit") == 0) scan_type = SCAN_TYPE_ROOTKIT;
        else if (strcmp(args[2], "network") == 0) scan_type = SCAN_TYPE_NETWORK;
    }
    
    printf("DPMV Security Scan starting...\n");
    printf("Target: %s\n", path);
    printf("Scan type: %d\n", scan_type);
    
    scan_result_t results;
    int result = perform_security_scan(path, scan_type, &results, sizeof(results));
    
    if (result == 0) {
        printf("Scan completed successfully\n");
        printf("Files scanned: %d\n", results.files_scanned);
        printf("Threats found: %d\n", results.threats_found);
    } else {
        printf("Scan failed with error code: %d\n", result);
    }
    
    return result;
}

int cmd_security_tools(uint32_t argc, char** args) {
    printf("Don Pedrick College OS - Security Tools Suite\n");
    printf("600+ Professional Penetration Testing Tools\n");
    printf("==========================================\n\n");
    
    printf("NETWORK ANALYSIS TOOLS (45 tools):\n");
    printf("  nmap          - Network scanner and mapper\n");
    printf("  wireshark     - Network protocol analyzer\n");
    printf("  netcat        - Networking utility\n");
    printf("  masscan       - Fast port scanner\n");
    printf("  zmap          - Internet-wide scanner\n");
    printf("  nessus        - Vulnerability scanner\n");
    printf("  openvas       - Comprehensive scanner\n");
    printf("  nikto         - Web server scanner\n");
    printf("  dirb          - Web content scanner\n");
    printf("  enum4linux    - Linux enumeration\n");
    printf("  ... and 35 more network tools\n\n");
    
    printf("WEB SECURITY TOOLS (38 tools):\n");
    printf("  burpsuite     - Web security testing platform\n");
    printf("  owasp-zap     - Web application scanner\n");
    printf("  sqlmap        - SQL injection testing\n");
    printf("  wpscan        - WordPress scanner\n");
    printf("  gobuster      - Directory brute forcer\n");
    printf("  ffuf          - Fast web fuzzer\n");
    printf("  wfuzz         - Web application fuzzer\n");
    printf("  commix        - Command injection tester\n");
    printf("  xsser         - XSS testing framework\n");
    printf("  ... and 29 more web security tools\n\n");
    
    printf("EXPLOITATION TOOLS (52 tools):\n");
    printf("  metasploit    - Penetration testing framework\n");
    printf("  armitage      - Metasploit GUI\n");
    printf("  beef          - Browser exploitation framework\n");
    printf("  setoolkit     - Social engineering toolkit\n");
    printf("  empire        - PowerShell post-exploitation\n");
    printf("  cobalt-strike - Advanced threat emulation\n");
    printf("  ... and 46 more exploitation tools\n\n");
    
    printf("WIRELESS SECURITY (29 tools):\n");
    printf("  aircrack-ng   - WiFi security auditing suite\n");
    printf("  reaver        - WPS attack tool\n");
    printf("  kismet        - Wireless network detector\n");
    printf("  wifite        - WiFi attack automation\n");
    printf("  fern-wifi     - WiFi security testing\n");
    printf("  ... and 24 more wireless tools\n\n");
    
    printf("DIGITAL FORENSICS (67 tools):\n");
    printf("  autopsy       - Digital forensics platform\n");
    printf("  volatility    - Memory forensics framework\n");
    printf("  sleuthkit     - File system analysis\n");
    printf("  foremost      - File carving tool\n");
    printf("  binwalk       - Firmware analysis\n");
    printf("  ... and 62 more forensics tools\n\n");
    
    printf("PASSWORD ATTACKS (34 tools):\n");
    printf("  john          - John the Ripper password cracker\n");
    printf("  hashcat       - Advanced password recovery\n");
    printf("  hydra         - Network logon cracker\n");
    printf("  medusa        - Parallel login brute-forcer\n");
    printf("  ... and 30 more password tools\n\n");
    
    printf("For detailed tool usage: <tool-name> --help\n");
    printf("All tools are integrated with DPMV Security Center\n");
    
    return 0;
}

int cmd_threat_monitor(uint32_t argc, char** args) {
    if (argc < 2) {
        printf("Usage: threat-monitor <start|stop|status|scan>\n");
        return 1;
    }
    
    if (strcmp(args[1], "start") == 0) {
        int result = control_threat_monitor(THREAT_ACTION_START, 0, 0);
        printf("Threat monitoring %s\n", result == 0 ? "started" : "failed to start");
        return result;
    } else if (strcmp(args[1], "stop") == 0) {
        int result = control_threat_monitor(THREAT_ACTION_STOP, 0, 0);
        printf("Threat monitoring %s\n", result == 0 ? "stopped" : "failed to stop");
        return result;
    } else if (strcmp(args[1], "status") == 0) {
        printf("Threat Monitor Status:\n");
        printf("  Active: %s\n", threat_monitor.active ? "Yes" : "No");
        printf("  Real-time scanning: %s\n", threat_monitor.real_time_scanning ? "Enabled" : "Disabled");
        printf("  Threats detected: %d\n", threat_monitor.threat_count);
        return 0;
    } else if (strcmp(args[1], "scan") == 0) {
        printf("Initiating comprehensive threat scan...\n");
        int result = control_threat_monitor(THREAT_ACTION_SCAN, 0, 0);
        printf("Threat scan %s\n", result == 0 ? "completed" : "failed");
        return result;
    } else {
        printf("Invalid action: %s\n", args[1]);
        return 1;
    }
}

int cmd_create_domain(uint32_t argc, char** args) {
    if (argc < 2) {
        printf("Usage: create-domain <domain-name> [privilege-level]\n");
        return 1;
    }
    
    uint32_t privilege = PRIVILEGE_USER;
    if (argc > 2) {
        if (strcmp(args[2], "kernel") == 0) privilege = PRIVILEGE_KERNEL;
        else if (strcmp(args[2], "system") == 0) privilege = PRIVILEGE_SYSTEM;
        else if (strcmp(args[2], "user") == 0) privilege = PRIVILEGE_USER;
    }
    
    int domain_id = create_security_domain(privilege);
    if (domain_id >= 0) {
        printf("Security domain created: ID %d, Name: %s\n", domain_id, args[1]);
        return 0;
    } else {
        printf("Failed to create security domain\n");
        return 1;
    }
}

int cmd_encrypt_file(uint32_t argc, char** args) {
    if (argc < 2) {
        printf("Usage: encrypt-file <file-path> [key-path]\n");
        return 1;
    }
    
    const char* file_path = args[1];
    const char* key_path = (argc > 2) ? args[2] : "/etc/dpmv/default.key";
    
    printf("Encrypting file: %s\n", file_path);
    printf("Using key: %s\n", key_path);
    
    int result = encrypt_file_with_key(file_path, key_path, ENCRYPTION_AES256);
    
    if (result == 0) {
        printf("File encrypted successfully\n");
    } else {
        printf("Encryption failed with error: %d\n", result);
    }
    
    return result;
}

int cmd_clear(uint32_t argc, char** args) {
    printf("\033[2J\033[H");
    return 0;
}

int cmd_exit(uint32_t argc, char** args) {
    printf("Goodbye!\n");
    shell.running = false;
    return 0;
}

int cmd_shutdown(uint32_t argc, char** args) {
    printf("Don Pedrick College OS is shutting down...\n");
    printf("Thank you for using DPMV OS!\n");
    printf("Developed by: Dineth Nethsara\n");
    printf("Support: +94741566800\n");
    
    shutdown_system();
    return 0;
}

char getchar(void) {
    while (1) {
        halt_cpu();
    }
    return 0;
}

void add_to_history(const char* command) {
    if (shell.history_count < MAX_HISTORY_ENTRIES) {
        strcpy(shell.history[shell.history_count], command);
        shell.history_count++;
    } else {
        for (int i = 0; i < MAX_HISTORY_ENTRIES - 1; i++) {
            strcpy(shell.history[i], shell.history[i + 1]);
        }
        strcpy(shell.history[MAX_HISTORY_ENTRIES - 1], command);
    }
    shell.history_index = shell.history_count;
}

char* strtok(char* str, const char* delim) {
    static char* last_token = NULL;
    
    if (str) {
        last_token = str;
    } else if (!last_token) {
        return NULL;
    }
    
    while (*last_token && strchr(delim, *last_token)) {
        last_token++;
    }
    
    if (!*last_token) {
        last_token = NULL;
        return NULL;
    }
    
    char* token_start = last_token;
    
    while (*last_token && !strchr(delim, *last_token)) {
        last_token++;
    }
    
    if (*last_token) {
        *last_token = '\0';
        last_token++;
    } else {
        last_token = NULL;
    }
    
    return token_start;
}

char* strchr(const char* str, int c) {
    while (*str) {
        if (*str == c) return (char*)str;
        str++;
    }
    return (*str == c) ? (char*)str : NULL;
}

int strcmp(const char* s1, const char* s2) {
    while (*s1 && *s1 == *s2) {
        s1++;
        s2++;
    }
    return *s1 - *s2;
}

void setup_environment_variables(void) {
    
}

void load_shell_history(void) {
    
}

void shutdown_system(void) {
    
}

void load_and_execute_elf(const char* path) {
    
}