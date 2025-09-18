#ifndef SYSTEM_H
#define SYSTEM_H

#include <stdint.h>
#include <stdbool.h>

#define SYSTEM_VERSION "0.1-test"
#define SYSTEM_NAME "Don Pedrick College OS (DPMV OS)"
#define SYSTEM_CODENAME "Academy"
#define DEVELOPER_NAME "Dineth Nethsara"
#define SUPPORT_CONTACT "+94741566800"
#define OFFICIAL_DOMAIN "donpedrickcollege.tech"

#define COPYRIGHT_NOTICE "Copyright (c) 2024 Don Pedrick College. All rights reserved."
#define LICENSE_TYPE "Don Pedrick College Proprietary License"

typedef struct {
    char name[64];
    char version[16];
    char codename[32];
    char developer[64];
    char support_contact[32];
    char domain[64];
    uint64_t build_timestamp;
    uint32_t build_number;
    bool debug_build;
} system_info_t;

extern system_info_t system_info;

void init_system_info(void);
void print_system_banner(void);
void print_copyright_notice(void);
const char* get_system_name(void);
const char* get_system_version(void);
const char* get_developer_name(void);
const char* get_support_contact(void);
const char* get_official_domain(void);

#endif