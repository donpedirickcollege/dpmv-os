#ifndef SECURITY_H
#define SECURITY_H

#include <stdint.h>
#include <stdbool.h>

#define MAX_SECURITY_DOMAINS 16
#define MAX_THREAT_LOG 1024
#define MAX_PENETRATION_TOOLS 600

typedef enum {
    PRIVILEGE_KERNEL = 0,
    PRIVILEGE_SYSTEM = 1,
    PRIVILEGE_USER = 2,
    PRIVILEGE_GUEST = 3
} privilege_level_t;

typedef enum {
    TOOL_NETWORK = 0,
    TOOL_EXPLOIT = 1,
    TOOL_ANALYSIS = 2,
    TOOL_WEB = 3,
    TOOL_WIRELESS = 4,
    TOOL_DATABASE = 5,
    TOOL_FORENSICS = 6,
    TOOL_CRYPTO = 7
} tool_type_t;

typedef enum {
    SECURITY_LOW = 0,
    SECURITY_MEDIUM = 1,
    SECURITY_HIGH = 2,
    SECURITY_CRITICAL = 3
} security_level_t;

typedef enum {
    ACCESS_READ = 1,
    ACCESS_WRITE = 2,
    ACCESS_EXECUTE = 4
} access_type_t;

typedef enum {
    SECURITY_INFO = 0,
    SECURITY_WARNING = 1,
    SECURITY_MEDIUM = 2,
    SECURITY_HIGH = 3,
    SECURITY_CRITICAL = 4
} security_event_type_t;

typedef enum {
    ENCRYPTION_AES128 = 0,
    ENCRYPTION_AES256 = 1,
    ENCRYPTION_CHACHA20 = 2,
    ENCRYPTION_RSA2048 = 3,
    ENCRYPTION_RSA4096 = 4
} encryption_algorithm_t;

typedef struct {
    uint32_t id;
    uint32_t isolation_level;
    bool active;
    privilege_level_t privilege_level;
    void* page_directory;
    uint32_t memory_base;
    uint32_t memory_limit;
    uint32_t cpu_time;
    security_level_t security_level;
} security_domain_t;

typedef struct {
    uint32_t id;
    char name[64];
    char description[256];
    tool_type_t type;
    bool active;
    security_level_t security_level;
    uint32_t usage_count;
} penetration_tool_t;

typedef struct {
    security_event_type_t type;
    uint32_t domain_id;
    uint64_t timestamp;
    char details[256];
} threat_log_entry_t;

typedef struct {
    bool active;
    bool real_time_scanning;
    bool behavioral_analysis;
    bool network_monitoring;
    uint32_t threat_count;
    threat_log_entry_t threat_log[MAX_THREAT_LOG];
} threat_monitor_t;

typedef struct {
    encryption_algorithm_t algorithm;
    uint32_t key_size;
    bool active;
    uint8_t master_key[32];
    bool hardware_acceleration;
} encryption_context_t;

void init_security_framework(void);
void init_security_domains(void);
void init_penetration_tools(void);
void init_threat_monitoring(void);
void init_encryption_system(void);
void init_zero_trust_network(void);
void init_hardware_security(void);

void load_penetration_tool(int index, const char* name, const char* description, tool_type_t type);
void load_advanced_tool(int index);

security_domain_t* create_security_domain(privilege_level_t privilege);
void switch_security_domain(uint32_t domain_id);
bool validate_access(uint32_t domain_id, void* address, access_type_t access);

void log_security_event(security_event_type_t type, uint32_t domain_id, const char* details);
void trigger_security_response(security_event_type_t type, uint32_t domain_id);

void start_threat_scanner(void);
void start_behavioral_analyzer(void);
void start_network_monitor(void);

bool check_tpm_available(void);
void init_tpm(void);
void enable_secure_boot(void);
void setup_hardware_attestation(void);

bool check_secure_enclaves(void);
void init_secure_enclaves(void);
void setup_enclave_communication(void);

void generate_master_key(void);
void setup_hardware_encryption(void);
void enable_storage_encryption(void);
void enable_hardware_encryption(void);
void setup_hardware_random_generator(void);

void configure_network_segmentation(void);
void setup_micro_segmentation(void);
void enable_continuous_verification(void);
void configure_least_privilege_access(void);

bool check_memory_permissions(void* address, access_type_t access, privilege_level_t privilege);
void isolate_security_domain(uint32_t domain_id);
void alert_security_team(void);
void increase_monitoring(uint32_t domain_id);
void log_detailed_activity(uint32_t domain_id);
void flag_for_review(uint32_t domain_id);

uint64_t get_system_time(void);

#endif