#include "dpmv_package_manager.h"
#include "kernel.h"
#include "memory.h"
#include "security.h"
#include "network.h"
#include "fs/dpmvfs.h"

static package_manager_t dpmv_pm;
static package_repo_t repositories[MAX_REPOSITORIES];
static installed_package_t installed_packages[MAX_INSTALLED_PACKAGES];
static package_cache_t package_cache;
static uint32_t repo_count = 0;
static uint32_t installed_count = 0;

void init_dpmv_package_manager(void) {
    memset(&dpmv_pm, 0, sizeof(package_manager_t));
    memset(repositories, 0, sizeof(repositories));
    memset(installed_packages, 0, sizeof(installed_packages));
    memset(&package_cache, 0, sizeof(package_cache_t));
    
    dpmv_pm.version_major = 1;
    dpmv_pm.version_minor = 0;
    dpmv_pm.version_patch = 0;
    dpmv_pm.initialized = true;
    
    strcpy(dpmv_pm.system_id, "donpedrickcollege-dpmv-os");
    strcpy(dpmv_pm.architecture, get_system_architecture());
    
    setup_default_repositories();
    load_installed_packages();
    initialize_package_cache();
    setup_security_verification();
    
    printf("DPMV Package Manager v%d.%d.%d initialized\n", 
           dpmv_pm.version_major, dpmv_pm.version_minor, dpmv_pm.version_patch);
    printf("Don Pedrick College OS Package System\n");
    printf("Developed by Dineth Nethsara | Support: +94741566800\n");
    printf("Repository: donpedrickcollege.tech/packages\n");
}

void setup_default_repositories(void) {
    add_repository("main", "https://repo.donpedrickcollege.tech/main", 
                   "Official Don Pedrick College OS packages", true, true);
    
    add_repository("security", "https://repo.donpedrickcollege.tech/security", 
                   "Security and penetration testing tools", true, true);
    
    add_repository("development", "https://repo.donpedrickcollege.tech/dev", 
                   "Development tools and libraries", true, true);
    
    add_repository("multimedia", "https://repo.donpedrickcollege.tech/media", 
                   "Multimedia applications and codecs", true, false);
    
    add_repository("games", "https://repo.donpedrickcollege.tech/games", 
                   "Games and entertainment software", false, false);
    
    add_repository("third-party", "https://repo.donpedrickcollege.tech/third-party", 
                   "Third-party community packages", false, false);
}

int add_repository(const char* name, const char* url, const char* description, 
                   bool enabled, bool signed) {
    if (repo_count >= MAX_REPOSITORIES) {
        return -1;
    }
    
    package_repo_t* repo = &repositories[repo_count];
    
    strncpy(repo->name, name, sizeof(repo->name) - 1);
    strncpy(repo->url, url, sizeof(repo->url) - 1);
    strncpy(repo->description, description, sizeof(repo->description) - 1);
    
    repo->enabled = enabled;
    repo->signed = signed;
    repo->priority = repo_count;
    repo->packages_count = 0;
    repo->last_updated = 0;
    
    if (signed) {
        load_repository_gpg_key(repo);
    }
    
    repo_count++;
    
    printf("Repository added: %s (%s)\n", name, url);
    return 0;
}

void update_repositories(void) {
    printf("Updating package repositories...\n");
    
    for (uint32_t i = 0; i < repo_count; i++) {
        package_repo_t* repo = &repositories[i];
        
        if (!repo->enabled) continue;
        
        printf("Updating repository: %s\n", repo->name);
        
        if (download_repository_metadata(repo) == 0) {
            parse_repository_metadata(repo);
            verify_repository_signature(repo);
            repo->last_updated = get_current_timestamp();
            printf("Repository %s updated successfully\n", repo->name);
        } else {
            printf("Failed to update repository: %s\n", repo->name);
        }
    }
    
    rebuild_package_cache();
    printf("Repository update completed\n");
}

package_info_t* search_package(const char* name) {
    for (uint32_t i = 0; i < package_cache.total_packages; i++) {
        package_info_t* pkg = &package_cache.packages[i];
        
        if (strcasecmp(pkg->name, name) == 0) {
            return pkg;
        }
    }
    
    return NULL;
}

package_info_t** search_packages_by_keyword(const char* keyword, uint32_t* count) {
    static package_info_t* results[MAX_SEARCH_RESULTS];
    *count = 0;
    
    for (uint32_t i = 0; i < package_cache.total_packages && *count < MAX_SEARCH_RESULTS; i++) {
        package_info_t* pkg = &package_cache.packages[i];
        
        if (strcasestr(pkg->name, keyword) || 
            strcasestr(pkg->description, keyword) ||
            strcasestr(pkg->tags, keyword)) {
            results[*count] = pkg;
            (*count)++;
        }
    }
    
    return results;
}

int install_package(const char* name, bool force_reinstall) {
    package_info_t* pkg = search_package(name);
    if (!pkg) {
        printf("Package not found: %s\n", name);
        return -1;
    }
    
    if (is_package_installed(name) && !force_reinstall) {
        printf("Package already installed: %s\n", name);
        return 0;
    }
    
    printf("Installing package: %s v%s\n", pkg->name, pkg->version);
    
    if (check_dependencies(pkg) != 0) {
        printf("Dependency resolution failed for: %s\n", name);
        return -1;
    }
    
    if (install_dependencies(pkg) != 0) {
        printf("Failed to install dependencies for: %s\n", name);
        return -1;
    }
    
    if (download_package(pkg) != 0) {
        printf("Failed to download package: %s\n", name);
        return -1;
    }
    
    if (verify_package_integrity(pkg) != 0) {
        printf("Package integrity verification failed: %s\n", name);
        return -1;
    }
    
    if (extract_and_install_package(pkg) != 0) {
        printf("Package installation failed: %s\n", name);
        return -1;
    }
    
    register_installed_package(pkg);
    run_post_install_scripts(pkg);
    
    printf("Package installed successfully: %s\n", name);
    return 0;
}

int remove_package(const char* name, bool remove_dependencies) {
    if (!is_package_installed(name)) {
        printf("Package not installed: %s\n", name);
        return -1;
    }
    
    installed_package_t* pkg = get_installed_package(name);
    if (!pkg) {
        return -1;
    }
    
    printf("Removing package: %s\n", name);
    
    if (check_reverse_dependencies(pkg) != 0) {
        printf("Cannot remove package: other packages depend on %s\n", name);
        return -1;
    }
    
    run_pre_remove_scripts(pkg);
    remove_package_files(pkg);
    
    if (remove_dependencies) {
        remove_unused_dependencies(pkg);
    }
    
    unregister_installed_package(pkg);
    
    printf("Package removed successfully: %s\n", name);
    return 0;
}

int upgrade_package(const char* name) {
    if (!is_package_installed(name)) {
        printf("Package not installed: %s\n", name);
        return -1;
    }
    
    package_info_t* new_pkg = search_package(name);
    installed_package_t* current_pkg = get_installed_package(name);
    
    if (!new_pkg || !current_pkg) {
        return -1;
    }
    
    if (compare_versions(new_pkg->version, current_pkg->version) <= 0) {
        printf("Package is already up to date: %s\n", name);
        return 0;
    }
    
    printf("Upgrading package: %s from %s to %s\n", 
           name, current_pkg->version, new_pkg->version);
    
    backup_package_configuration(current_pkg);
    
    if (install_package(name, true) != 0) {
        restore_package_configuration(current_pkg);
        return -1;
    }
    
    migrate_package_configuration(current_pkg, new_pkg);
    
    printf("Package upgraded successfully: %s\n", name);
    return 0;
}

void upgrade_all_packages(void) {
    printf("Upgrading all installed packages...\n");
    
    uint32_t upgraded = 0;
    uint32_t failed = 0;
    
    for (uint32_t i = 0; i < installed_count; i++) {
        installed_package_t* pkg = &installed_packages[i];
        
        if (upgrade_package(pkg->name) == 0) {
            upgraded++;
        } else {
            failed++;
        }
    }
    
    printf("Package upgrade completed: %d upgraded, %d failed\n", upgraded, failed);
}

int check_dependencies(package_info_t* pkg) {
    for (uint32_t i = 0; i < pkg->dependency_count; i++) {
        dependency_t* dep = &pkg->dependencies[i];
        
        if (dep->type == DEPENDENCY_REQUIRED) {
            if (!is_package_installed(dep->package_name)) {
                printf("Missing required dependency: %s\n", dep->package_name);
                return -1;
            }
            
            if (!check_version_constraint(dep)) {
                printf("Dependency version constraint not satisfied: %s\n", dep->package_name);
                return -1;
            }
        } else if (dep->type == DEPENDENCY_CONFLICTS) {
            if (is_package_installed(dep->package_name)) {
                printf("Conflicting package installed: %s\n", dep->package_name);
                return -1;
            }
        }
    }
    
    return 0;
}

int install_dependencies(package_info_t* pkg) {
    for (uint32_t i = 0; i < pkg->dependency_count; i++) {
        dependency_t* dep = &pkg->dependencies[i];
        
        if (dep->type == DEPENDENCY_REQUIRED && !is_package_installed(dep->package_name)) {
            printf("Installing dependency: %s\n", dep->package_name);
            
            if (install_package(dep->package_name, false) != 0) {
                printf("Failed to install dependency: %s\n", dep->package_name);
                return -1;
            }
        }
    }
    
    return 0;
}

int download_package(package_info_t* pkg) {
    char download_path[256];
    snprintf(download_path, sizeof(download_path), "/tmp/dpmv-downloads/%s_%s.dpmv", 
             pkg->name, pkg->version);
    
    ensure_directory_exists("/tmp/dpmv-downloads");
    
    printf("Downloading: %s (%s)\n", pkg->download_url, format_size(pkg->size));
    
    if (download_file_secure(pkg->download_url, download_path, pkg->sha256_hash) != 0) {
        return -1;
    }
    
    strcpy(pkg->local_path, download_path);
    return 0;
}

int verify_package_integrity(package_info_t* pkg) {
    if (verify_file_hash(pkg->local_path, pkg->sha256_hash, "sha256") != 0) {
        printf("Package integrity verification failed: hash mismatch\n");
        return -1;
    }
    
    if (pkg->signed && verify_package_signature(pkg) != 0) {
        printf("Package signature verification failed\n");
        return -1;
    }
    
    return 0;
}

int extract_and_install_package(package_info_t* pkg) {
    char extract_path[256];
    snprintf(extract_path, sizeof(extract_path), "/tmp/dpmv-extract/%s_%s", 
             pkg->name, pkg->version);
    
    ensure_directory_exists(extract_path);
    
    if (extract_dpmv_package(pkg->local_path, extract_path) != 0) {
        return -1;
    }
    
    if (install_package_files(extract_path, pkg) != 0) {
        return -1;
    }
    
    cleanup_directory(extract_path);
    cleanup_file(pkg->local_path);
    
    return 0;
}

void register_installed_package(package_info_t* pkg) {
    if (installed_count >= MAX_INSTALLED_PACKAGES) {
        return;
    }
    
    installed_package_t* installed = &installed_packages[installed_count];
    
    strncpy(installed->name, pkg->name, sizeof(installed->name) - 1);
    strncpy(installed->version, pkg->version, sizeof(installed->version) - 1);
    strncpy(installed->description, pkg->description, sizeof(installed->description) - 1);
    
    installed->size = pkg->size;
    installed->install_time = get_current_timestamp();
    installed->dependency_count = pkg->dependency_count;
    
    for (uint32_t i = 0; i < pkg->dependency_count && i < MAX_DEPENDENCIES; i++) {
        installed->dependencies[i] = pkg->dependencies[i];
    }
    
    installed_count++;
    
    save_package_database();
}

bool is_package_installed(const char* name) {
    return get_installed_package(name) != NULL;
}

installed_package_t* get_installed_package(const char* name) {
    for (uint32_t i = 0; i < installed_count; i++) {
        if (strcmp(installed_packages[i].name, name) == 0) {
            return &installed_packages[i];
        }
    }
    return NULL;
}

void list_installed_packages(void) {
    printf("Installed packages (%d):\n", installed_count);
    printf("%-30s %-15s %-60s\n", "Name", "Version", "Description");
    printf("%-30s %-15s %-60s\n", "----", "-------", "-----------");
    
    for (uint32_t i = 0; i < installed_count; i++) {
        installed_package_t* pkg = &installed_packages[i];
        printf("%-30s %-15s %-60s\n", pkg->name, pkg->version, pkg->description);
    }
}

void show_package_info(const char* name) {
    package_info_t* pkg = search_package(name);
    if (!pkg) {
        printf("Package not found: %s\n", name);
        return;
    }
    
    printf("Package Information:\n");
    printf("Name: %s\n", pkg->name);
    printf("Version: %s\n", pkg->version);
    printf("Description: %s\n", pkg->description);
    printf("Maintainer: %s\n", pkg->maintainer);
    printf("Category: %s\n", pkg->category);
    printf("Size: %s\n", format_size(pkg->size));
    printf("License: %s\n", pkg->license);
    printf("Homepage: %s\n", pkg->homepage);
    printf("Tags: %s\n", pkg->tags);
    
    if (pkg->dependency_count > 0) {
        printf("Dependencies:\n");
        for (uint32_t i = 0; i < pkg->dependency_count; i++) {
            dependency_t* dep = &pkg->dependencies[i];
            printf("  - %s (%s)\n", dep->package_name, 
                   dependency_type_to_string(dep->type));
        }
    }
    
    if (is_package_installed(name)) {
        installed_package_t* installed = get_installed_package(name);
        printf("Status: Installed (since %s)\n", format_timestamp(installed->install_time));
    } else {
        printf("Status: Not installed\n");
    }
}

void cleanup_package_cache(void) {
    cleanup_directory("/tmp/dpmv-downloads");
    cleanup_directory("/tmp/dpmv-extract");
    cleanup_directory("/var/cache/dpmv");
    
    printf("Package cache cleaned\n");
}

void save_package_database(void) {
    const char* db_path = "/etc/dpmv/installed.db";
    ensure_directory_exists("/etc/dpmv");
    
    FILE* db = fopen(db_path, "wb");
    if (!db) {
        printf("Failed to save package database\n");
        return;
    }
    
    fwrite(&installed_count, sizeof(uint32_t), 1, db);
    fwrite(installed_packages, sizeof(installed_package_t), installed_count, db);
    
    fclose(db);
}

void load_installed_packages(void) {
    const char* db_path = "/etc/dpmv/installed.db";
    
    FILE* db = fopen(db_path, "rb");
    if (!db) {
        return;
    }
    
    fread(&installed_count, sizeof(uint32_t), 1, db);
    if (installed_count > MAX_INSTALLED_PACKAGES) {
        installed_count = MAX_INSTALLED_PACKAGES;
    }
    
    fread(installed_packages, sizeof(installed_package_t), installed_count, db);
    
    fclose(db);
    
    printf("Loaded %d installed packages\n", installed_count);
}

void check_system_integrity(void) {
    printf("Checking system package integrity...\n");
    
    uint32_t corrupted = 0;
    uint32_t missing = 0;
    
    for (uint32_t i = 0; i < installed_count; i++) {
        installed_package_t* pkg = &installed_packages[i];
        
        if (!verify_installed_package_files(pkg)) {
            printf("Corrupted package detected: %s\n", pkg->name);
            corrupted++;
        }
        
        if (!check_package_files_exist(pkg)) {
            printf("Missing files for package: %s\n", pkg->name);
            missing++;
        }
    }
    
    if (corrupted == 0 && missing == 0) {
        printf("System integrity check passed\n");
    } else {
        printf("System integrity check failed: %d corrupted, %d missing files\n", 
               corrupted, missing);
    }
}

const char* format_size(uint64_t bytes) {
    static char buffer[32];
    
    if (bytes >= 1024 * 1024 * 1024) {
        snprintf(buffer, sizeof(buffer), "%.1f GB", (double)bytes / (1024 * 1024 * 1024));
    } else if (bytes >= 1024 * 1024) {
        snprintf(buffer, sizeof(buffer), "%.1f MB", (double)bytes / (1024 * 1024));
    } else if (bytes >= 1024) {
        snprintf(buffer, sizeof(buffer), "%.1f KB", (double)bytes / 1024);
    } else {
        snprintf(buffer, sizeof(buffer), "%llu bytes", bytes);
    }
    
    return buffer;
}

void cleanup_dpmv_package_manager(void) {
    cleanup_package_cache();
    save_package_database();
    
    printf("DPMV Package Manager cleaned up\n");
}