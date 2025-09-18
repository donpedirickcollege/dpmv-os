#ifndef DPMV_PACKAGE_MANAGER_H
#define DPMV_PACKAGE_MANAGER_H

#include <stdint.h>
#include <stdbool.h>

#define MAX_REPOSITORIES 32
#define MAX_INSTALLED_PACKAGES 10000
#define MAX_CACHED_PACKAGES 50000
#define MAX_DEPENDENCIES 64
#define MAX_SEARCH_RESULTS 1000

#define PACKAGE_NAME_MAX 128
#define VERSION_STRING_MAX 32
#define DESCRIPTION_MAX 512
#define URL_MAX 512
#define HASH_MAX 128
#define PATH_MAX 512

typedef enum {
    DEPENDENCY_REQUIRED,
    DEPENDENCY_OPTIONAL,
    DEPENDENCY_CONFLICTS,
    DEPENDENCY_SUGGESTS,
    DEPENDENCY_RECOMMENDS
} dependency_type_t;

typedef enum {
    VERSION_EQUAL,
    VERSION_GREATER,
    VERSION_GREATER_EQUAL,
    VERSION_LESS,
    VERSION_LESS_EQUAL,
    VERSION_NOT_EQUAL
} version_constraint_t;

typedef struct {
    char package_name[PACKAGE_NAME_MAX];
    char version[VERSION_STRING_MAX];
    dependency_type_t type;
    version_constraint_t constraint;
    bool satisfied;
} dependency_t;

typedef struct {
    char name[PACKAGE_NAME_MAX];
    char version[VERSION_STRING_MAX];
    char description[DESCRIPTION_MAX];
    char maintainer[128];
    char category[64];
    char license[64];
    char homepage[URL_MAX];
    char tags[256];
    char architecture[32];
    
    uint64_t size;
    uint64_t installed_size;
    uint32_t download_count;
    uint32_t rating;
    
    char download_url[URL_MAX];
    char sha256_hash[HASH_MAX];
    char local_path[PATH_MAX];
    
    dependency_t dependencies[MAX_DEPENDENCIES];
    uint32_t dependency_count;
    
    bool essential;
    bool signed;
    uint32_t repository_id;
    uint64_t last_updated;
} package_info_t;

typedef struct {
    char name[PACKAGE_NAME_MAX];
    char version[VERSION_STRING_MAX];
    char description[DESCRIPTION_MAX];
    
    uint64_t size;
    uint64_t install_time;
    
    dependency_t dependencies[MAX_DEPENDENCIES];
    uint32_t dependency_count;
    
    char install_path[PATH_MAX];
    char config_files[32][PATH_MAX];
    uint32_t config_file_count;
    
    bool auto_installed;
    bool manually_installed;
} installed_package_t;

typedef struct {
    char name[64];
    char url[URL_MAX];
    char description[DESCRIPTION_MAX];
    char gpg_key_path[PATH_MAX];
    
    bool enabled;
    bool signed;
    uint32_t priority;
    uint32_t packages_count;
    uint64_t last_updated;
    
    package_info_t* packages;
} package_repo_t;

typedef struct {
    package_info_t packages[MAX_CACHED_PACKAGES];
    uint32_t total_packages;
    uint64_t last_cache_update;
    bool cache_valid;
} package_cache_t;

typedef struct {
    uint8_t version_major;
    uint8_t version_minor;
    uint8_t version_patch;
    
    char system_id[64];
    char architecture[32];
    
    bool initialized;
    bool security_enabled;
    bool auto_update_enabled;
    
    uint32_t total_repositories;
    uint32_t total_packages;
    uint32_t installed_packages;
    
    uint64_t cache_size;
    uint64_t total_downloads;
} package_manager_t;

typedef struct {
    char name[PACKAGE_NAME_MAX];
    char old_version[VERSION_STRING_MAX];
    char new_version[VERSION_STRING_MAX];
    uint64_t size_change;
    bool security_update;
} upgrade_info_t;

void init_dpmv_package_manager(void);
void cleanup_dpmv_package_manager(void);

void setup_default_repositories(void);
int add_repository(const char* name, const char* url, const char* description, 
                   bool enabled, bool signed);
int remove_repository(const char* name);
void enable_repository(const char* name);
void disable_repository(const char* name);
void list_repositories(void);

void update_repositories(void);
int download_repository_metadata(package_repo_t* repo);
int parse_repository_metadata(package_repo_t* repo);
int verify_repository_signature(package_repo_t* repo);
void load_repository_gpg_key(package_repo_t* repo);

package_info_t* search_package(const char* name);
package_info_t** search_packages_by_keyword(const char* keyword, uint32_t* count);
package_info_t** search_packages_by_category(const char* category, uint32_t* count);
package_info_t** get_available_updates(uint32_t* count);

int install_package(const char* name, bool force_reinstall);
int remove_package(const char* name, bool remove_dependencies);
int upgrade_package(const char* name);
void upgrade_all_packages(void);
int reinstall_package(const char* name);

int check_dependencies(package_info_t* pkg);
int install_dependencies(package_info_t* pkg);
int check_reverse_dependencies(installed_package_t* pkg);
void remove_unused_dependencies(installed_package_t* pkg);
bool check_version_constraint(dependency_t* dep);

int download_package(package_info_t* pkg);
int verify_package_integrity(package_info_t* pkg);
int verify_package_signature(package_info_t* pkg);
int extract_and_install_package(package_info_t* pkg);

int extract_dpmv_package(const char* package_path, const char* extract_path);
int install_package_files(const char* extract_path, package_info_t* pkg);
void run_pre_install_scripts(package_info_t* pkg);
void run_post_install_scripts(package_info_t* pkg);
void run_pre_remove_scripts(installed_package_t* pkg);
void run_post_remove_scripts(installed_package_t* pkg);

void register_installed_package(package_info_t* pkg);
void unregister_installed_package(installed_package_t* pkg);
bool is_package_installed(const char* name);
installed_package_t* get_installed_package(const char* name);

void list_installed_packages(void);
void list_available_packages(void);
void show_package_info(const char* name);
void show_package_dependencies(const char* name);
void show_package_reverse_dependencies(const char* name);

void backup_package_configuration(installed_package_t* pkg);
void restore_package_configuration(installed_package_t* pkg);
void migrate_package_configuration(installed_package_t* old_pkg, package_info_t* new_pkg);

void initialize_package_cache(void);
void rebuild_package_cache(void);
void cleanup_package_cache(void);
void update_package_cache(void);

void save_package_database(void);
void load_installed_packages(void);
void export_package_list(const char* filename);
int import_package_list(const char* filename);

void check_system_integrity(void);
bool verify_installed_package_files(installed_package_t* pkg);
bool check_package_files_exist(installed_package_t* pkg);
void repair_package(const char* name);

void setup_security_verification(void);
int verify_file_hash(const char* filepath, const char* expected_hash, const char* algorithm);
int download_file_secure(const char* url, const char* local_path, const char* expected_hash);

void remove_package_files(installed_package_t* pkg);
void cleanup_directory(const char* path);
void cleanup_file(const char* path);
void ensure_directory_exists(const char* path);

int compare_versions(const char* version1, const char* version2);
const char* dependency_type_to_string(dependency_type_t type);
const char* format_size(uint64_t bytes);
const char* format_timestamp(uint64_t timestamp);
char* get_system_architecture(void);
uint64_t get_current_timestamp(void);

void show_upgrade_summary(upgrade_info_t* upgrades, uint32_t count);
void show_installation_progress(const char* package_name, uint32_t progress);
void show_download_progress(const char* filename, uint64_t downloaded, uint64_t total);

void enable_auto_updates(void);
void disable_auto_updates(void);
void configure_update_schedule(uint32_t hour, uint32_t minute);
void check_for_security_updates(void);

void create_package_snapshot(const char* snapshot_name);
void restore_package_snapshot(const char* snapshot_name);
void list_package_snapshots(void);
void delete_package_snapshot(const char* snapshot_name);

void generate_package_report(const char* output_file);
void audit_package_security(void);
void check_package_licenses(void);

int create_dpmv_package(const char* package_dir, const char* output_file);
int sign_package(const char* package_file, const char* key_file);
void validate_package_metadata(package_info_t* pkg);

#endif