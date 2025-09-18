#ifndef SYSCALLS_H
#define SYSCALLS_H

#include <stdint.h>
#include <stdbool.h>
#include "scheduler.h"
#include "interrupts.h"

#define MAX_SYSCALLS 512

#define SYS_EXIT 1
#define SYS_FORK 2
#define SYS_READ 3
#define SYS_WRITE 4
#define SYS_OPEN 5
#define SYS_CLOSE 6
#define SYS_WAITPID 7
#define SYS_CREAT 8
#define SYS_LINK 9
#define SYS_UNLINK 10
#define SYS_EXECVE 11
#define SYS_CHDIR 12
#define SYS_TIME 13
#define SYS_MKNOD 14
#define SYS_CHMOD 15
#define SYS_GETPID 20
#define SYS_MOUNT 21
#define SYS_UMOUNT 22
#define SYS_GETUID 24
#define SYS_STIME 25
#define SYS_ALARM 27
#define SYS_PAUSE 29
#define SYS_ACCESS 33
#define SYS_KILL 37
#define SYS_RENAME 38
#define SYS_MKDIR 39
#define SYS_RMDIR 40
#define SYS_DUP 41
#define SYS_TIMES 43
#define SYS_BRK 45
#define SYS_SIGNAL 48
#define SYS_IOCTL 54

#define SYS_DPMV_SECURITY_SCAN 400
#define SYS_DPMV_ENCRYPT_FILE 401
#define SYS_DPMV_THREAT_MONITOR 402
#define SYS_DPMV_CREATE_DOMAIN 403
#define SYS_DPMV_SWITCH_DOMAIN 404

#define SCAN_TYPE_VIRUS 1
#define SCAN_TYPE_MALWARE 2
#define SCAN_TYPE_ROOTKIT 3
#define SCAN_TYPE_NETWORK 4

#define THREAT_ACTION_START 1
#define THREAT_ACTION_STOP 2
#define THREAT_ACTION_SCAN 3
#define THREAT_ACTION_BLOCK 4
#define THREAT_ACTION_QUARANTINE 5

#define ENOSYS 38
#define EFAULT 14
#define EPERM 1
#define EINVAL 22
#define EIO 5

#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

typedef int (*syscall_handler_t)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

typedef struct {
    uint32_t files_scanned;
    uint32_t threats_found;
    uint64_t scan_time;
    bool scan_complete;
    char threat_details[1024];
} scan_result_t;

void init_syscalls(void);
void syscall_handler(registers_t regs);

int sys_exit(uint32_t status, uint32_t unused1, uint32_t unused2, uint32_t unused3, uint32_t unused4);
int sys_fork(uint32_t unused1, uint32_t unused2, uint32_t unused3, uint32_t unused4, uint32_t unused5);
int sys_read(uint32_t fd, uint32_t buffer, uint32_t count, uint32_t unused1, uint32_t unused2);
int sys_write(uint32_t fd, uint32_t buffer, uint32_t count, uint32_t unused1, uint32_t unused2);
int sys_open(uint32_t pathname, uint32_t flags, uint32_t mode, uint32_t unused1, uint32_t unused2);
int sys_close(uint32_t fd, uint32_t unused1, uint32_t unused2, uint32_t unused3, uint32_t unused4);
int sys_waitpid(uint32_t pid, uint32_t status, uint32_t options, uint32_t unused1, uint32_t unused2);
int sys_creat(uint32_t pathname, uint32_t mode, uint32_t unused1, uint32_t unused2, uint32_t unused3);
int sys_link(uint32_t oldpath, uint32_t newpath, uint32_t unused1, uint32_t unused2, uint32_t unused3);
int sys_unlink(uint32_t pathname, uint32_t unused1, uint32_t unused2, uint32_t unused3, uint32_t unused4);
int sys_execve(uint32_t filename, uint32_t argv, uint32_t envp, uint32_t unused1, uint32_t unused2);
int sys_chdir(uint32_t path, uint32_t unused1, uint32_t unused2, uint32_t unused3, uint32_t unused4);
int sys_time(uint32_t tloc, uint32_t unused1, uint32_t unused2, uint32_t unused3, uint32_t unused4);
int sys_mknod(uint32_t pathname, uint32_t mode, uint32_t dev, uint32_t unused1, uint32_t unused2);
int sys_chmod(uint32_t path, uint32_t mode, uint32_t unused1, uint32_t unused2, uint32_t unused3);
int sys_getpid(uint32_t unused1, uint32_t unused2, uint32_t unused3, uint32_t unused4, uint32_t unused5);
int sys_mount(uint32_t source, uint32_t target, uint32_t filesystemtype, uint32_t mountflags, uint32_t data);
int sys_umount(uint32_t target, uint32_t unused1, uint32_t unused2, uint32_t unused3, uint32_t unused4);
int sys_getuid(uint32_t unused1, uint32_t unused2, uint32_t unused3, uint32_t unused4, uint32_t unused5);
int sys_stime(uint32_t t, uint32_t unused1, uint32_t unused2, uint32_t unused3, uint32_t unused4);
int sys_alarm(uint32_t seconds, uint32_t unused1, uint32_t unused2, uint32_t unused3, uint32_t unused4);
int sys_pause(uint32_t unused1, uint32_t unused2, uint32_t unused3, uint32_t unused4, uint32_t unused5);
int sys_access(uint32_t pathname, uint32_t mode, uint32_t unused1, uint32_t unused2, uint32_t unused3);
int sys_kill(uint32_t pid, uint32_t sig, uint32_t unused1, uint32_t unused2, uint32_t unused3);
int sys_rename(uint32_t oldpath, uint32_t newpath, uint32_t unused1, uint32_t unused2, uint32_t unused3);
int sys_mkdir(uint32_t pathname, uint32_t mode, uint32_t unused1, uint32_t unused2, uint32_t unused3);
int sys_rmdir(uint32_t pathname, uint32_t unused1, uint32_t unused2, uint32_t unused3, uint32_t unused4);
int sys_dup(uint32_t fd, uint32_t unused1, uint32_t unused2, uint32_t unused3, uint32_t unused4);
int sys_times(uint32_t buf, uint32_t unused1, uint32_t unused2, uint32_t unused3, uint32_t unused4);
int sys_brk(uint32_t addr, uint32_t unused1, uint32_t unused2, uint32_t unused3, uint32_t unused4);
int sys_signal(uint32_t signum, uint32_t handler, uint32_t unused1, uint32_t unused2, uint32_t unused3);
int sys_ioctl(uint32_t fd, uint32_t request, uint32_t argp, uint32_t unused1, uint32_t unused2);

int sys_dpmv_security_scan(uint32_t path, uint32_t scan_type, uint32_t results_buffer, uint32_t buffer_size, uint32_t unused);
int sys_dpmv_encrypt_file(uint32_t file_path, uint32_t key_path, uint32_t algorithm, uint32_t unused1, uint32_t unused2);
int sys_dpmv_threat_monitor(uint32_t action, uint32_t target, uint32_t params, uint32_t unused1, uint32_t unused2);
int sys_dpmv_create_domain(uint32_t privilege_level, uint32_t domain_name, uint32_t unused1, uint32_t unused2, uint32_t unused3);
int sys_dpmv_switch_domain(uint32_t domain_id, uint32_t unused1, uint32_t unused2, uint32_t unused3, uint32_t unused4);

bool validate_user_pointer(const void* ptr, uint32_t size);
bool validate_user_string(const char* str);

void copy_process_memory(process_t* parent, process_t* child);
void copy_process_context(process_t* parent, process_t* child);

int perform_security_scan(const char* path, uint32_t scan_type, void* results, uint32_t buffer_size);
int encrypt_file_with_key(const char* file_path, const char* key_path, uint32_t algorithm);
int control_threat_monitor(uint32_t action, uint32_t target, uint32_t params);

int perform_virus_scan(const char* path, void* results, uint32_t buffer_size);
int perform_malware_scan(const char* path, void* results, uint32_t buffer_size);
int perform_rootkit_scan(const char* path, void* results, uint32_t buffer_size);
int perform_network_scan(const char* path, void* results, uint32_t buffer_size);

int recursive_virus_scan(const char* path, scan_result_t* results);
bool check_virus_signatures(const uint8_t* data, uint32_t size);

void* memmem(const void* haystack, size_t haystacklen, const void* needle, size_t needlelen);
int memcmp(const void* s1, const void* s2, size_t n);

int start_threat_monitoring(void);
int stop_threat_monitoring(void);
int initiate_threat_scan(uint32_t target);
int block_threat(uint32_t target);
int quarantine_threat(uint32_t target);

#endif