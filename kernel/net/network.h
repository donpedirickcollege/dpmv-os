#ifndef NETWORK_H
#define NETWORK_H

#include <stdint.h>
#include <stdbool.h>
#include "drivers.h"

#define MAX_INTERFACES 16
#define MAX_SOCKETS 1024
#define MAX_ROUTES 256
#define MAX_FIREWALL_RULES 1000
#define MAX_DNS_SERVERS 8
#define MAX_DNS_CACHE 256

#define AF_INET 2
#define SOCK_STREAM 1
#define SOCK_DGRAM 2
#define PROTOCOL_TCP 6
#define PROTOCOL_UDP 17
#define PROTOCOL_ICMP 1
#define PROTOCOL_ARP 0x0806
#define PROTOCOL_ANY 0

#define IFF_UP 0x1
#define IFF_BROADCAST 0x2
#define IFF_LOOPBACK 0x8
#define IFF_RUNNING 0x40
#define IFF_MULTICAST 0x1000
#define IFF_CONFIGURED 0x2000

#define TCP_FLAG_FIN 0x01
#define TCP_FLAG_SYN 0x02
#define TCP_FLAG_RST 0x04
#define TCP_FLAG_PSH 0x08
#define TCP_FLAG_ACK 0x10
#define TCP_FLAG_URG 0x20

#define DHCP_DISCOVER 1
#define DHCP_OFFER 2
#define DHCP_REQUEST 3
#define DHCP_ACK 5

#define WIFI_SECURITY_NONE 0
#define WIFI_SECURITY_WEP 1
#define WIFI_SECURITY_WPA 2
#define WIFI_SECURITY_WPA2 3
#define WIFI_SECURITY_WPA3 4

typedef enum {
    INTERFACE_UNKNOWN = 0,
    INTERFACE_LOOPBACK = 1,
    INTERFACE_ETHERNET = 2,
    INTERFACE_WIFI = 3,
    INTERFACE_BLUETOOTH = 4
} interface_type_t;

typedef enum {
    FIREWALL_ALLOW = 0,
    FIREWALL_DROP = 1,
    FIREWALL_REJECT = 2
} firewall_action_t;

typedef uint32_t socklen_t;
typedef uint32_t in_addr_t;
typedef uint16_t in_port_t;
typedef uint8_t protocol_t;

struct in_addr {
    in_addr_t s_addr;
};

struct sockaddr {
    uint16_t sa_family;
    char sa_data[14];
};

struct sockaddr_in {
    uint16_t sin_family;
    in_port_t sin_port;
    struct in_addr sin_addr;
    char sin_zero[8];
};

typedef union {
    struct in_addr ipv4;
    uint8_t ipv6[16];
} ip_address_t;

typedef struct {
    char ssid[32];
    uint8_t bssid[6];
    int signal_strength;
    uint32_t security_type;
    bool connected;
} wifi_info_t;

typedef struct {
    uint32_t id;
    char name[16];
    interface_type_t type;
    device_t* device;
    bool active;
    uint32_t mtu;
    uint32_t flags;
    uint8_t mac_address[6];
    ip_address_t ipv4_address;
    ip_address_t ipv4_netmask;
    ip_address_t ipv4_gateway;
    wifi_info_t wifi_info;
    uint64_t bytes_sent;
    uint64_t bytes_received;
    uint64_t packets_sent;
    uint64_t packets_received;
} interface_t;

typedef struct {
    uint32_t id;
    int domain;
    int type;
    int protocol;
    bool active;
    bool connected;
    bool listening;
    ip_address_t local_addr;
    ip_address_t remote_addr;
    uint16_t local_port;
    uint16_t remote_port;
    uint32_t seq_num;
    uint32_t ack_num;
    uint8_t rx_buffer[8192];
    uint8_t tx_buffer[8192];
    uint32_t rx_buffer_size;
    uint32_t tx_buffer_size;
    int backlog;
} socket_t;

typedef struct {
    uint32_t dest_ip;
    uint32_t netmask;
    uint32_t gateway;
    uint32_t interface_id;
    uint32_t metric;
    bool active;
} route_table_entry_t;

typedef struct {
    firewall_action_t action;
    protocol_t protocol;
    uint32_t src_ip;
    uint32_t dst_ip;
    uint16_t src_port;
    uint16_t dst_port;
    bool enabled;
    char description[64];
} firewall_rule_t;

typedef struct {
    bool enabled;
    firewall_action_t default_policy;
    firewall_rule_t rules[MAX_FIREWALL_RULES];
    uint32_t rules_count;
    uint64_t packets_processed;
    uint64_t packets_allowed;
    uint64_t packets_dropped;
} firewall_t;

typedef struct {
    uint32_t src_ip;
    uint32_t dst_ip;
    uint16_t src_port;
    uint16_t dst_port;
    protocol_t protocol;
    uint8_t* data;
    uint32_t data_size;
    bool malicious;
    uint64_t timestamp;
} packet_t;

typedef struct {
    char hostname[256];
    uint32_t ip_address;
    uint64_t timestamp;
    uint32_t ttl;
} dns_cache_entry_t;

typedef struct {
    bool enabled;
    uint32_t servers[MAX_DNS_SERVERS];
    uint32_t servers_count;
    dns_cache_entry_t cache[MAX_DNS_CACHE];
    uint32_t cache_size;
    uint32_t default_ttl;
} dns_resolver_t;

typedef struct {
    uint8_t message_type;
    uint64_t client_mac;
    uint32_t transaction_id;
} dhcp_request_t;

typedef struct {
    uint8_t message_type;
    uint32_t offered_ip;
    uint32_t subnet_mask;
    uint32_t gateway_ip;
    uint32_t dns_servers[4];
    uint32_t dns_count;
    uint32_t lease_time;
} dhcp_response_t;

typedef struct {
    uint16_t src_port;
    uint16_t dst_port;
    uint32_t seq_num;
    uint32_t ack_num;
    uint8_t flags;
    uint16_t window_size;
    uint32_t data_len;
    uint8_t* data;
} tcp_packet_t;

typedef struct {
    uint16_t src_port;
    uint16_t dst_port;
    uint16_t length;
    uint32_t data_len;
    uint8_t* data;
} udp_packet_t;

typedef struct {
    uint16_t src_port;
    uint16_t dst_port;
    uint16_t length;
    uint16_t checksum;
} udp_header_t;

typedef struct {
    interface_t interfaces[MAX_INTERFACES];
    uint32_t interfaces_count;
    socket_t sockets[MAX_SOCKETS];
    uint32_t sockets_count;
    route_table_entry_t routing_table[MAX_ROUTES];
    uint32_t routes_count;
    firewall_t firewall;
    dns_resolver_t dns_resolver;
    bool packet_filters_enabled;
    bool firewall_enabled;
    bool deep_packet_inspection;
} network_stack_t;

extern network_stack_t network_stack;

void init_network_stack(void);
void init_interfaces(void);
void init_routing_table(void);
void init_firewall(void);
void init_dns_resolver(void);
void init_dhcp_client(void);

void detect_network_hardware(void);
void create_network_interface(device_t* device);
interface_type_t classify_network_device(device_t* device);
void configure_loopback_interface(void);
void setup_ethernet_interface(interface_t* iface);
void setup_wifi_interface(interface_t* iface);
void generate_mac_address(uint8_t mac[6]);

int create_socket(int domain, int type, int protocol);
int bind_socket(int sockfd, const struct sockaddr* addr, socklen_t addrlen);
int listen_socket(int sockfd, int backlog);
int connect_socket(int sockfd, const struct sockaddr* addr, socklen_t addrlen);
int send_data(int sockfd, const void* buf, size_t len, int flags);
int recv_data(int sockfd, void* buf, size_t len, int flags);

void add_firewall_rule(firewall_action_t action, protocol_t protocol, 
                      uint32_t src_ip, uint32_t dst_ip, 
                      uint16_t src_port, uint16_t dst_port, 
                      const char* description);
firewall_action_t check_firewall_rules(packet_t* packet);

void process_incoming_packet(packet_t* packet);
void analyze_packet_content(packet_t* packet);
bool detect_malicious_patterns(const uint8_t* data, uint32_t size);
bool detect_port_scan(packet_t* packet);
bool detect_ddos_pattern(packet_t* packet);
void block_source_ip(uint32_t ip_address, uint32_t duration_seconds);

void start_dhcp_client(interface_t* iface);
void process_dhcp_response(interface_t* iface, dhcp_response_t* response);
void send_dhcp_packet(interface_t* iface, dhcp_request_t* request);

void add_dns_server(uint32_t server_ip);
int resolve_hostname(const char* hostname, uint32_t* ip_address);
dns_cache_entry_t* find_dns_cache_entry(const char* hostname);
bool is_dns_entry_expired(dns_cache_entry_t* entry);
int send_dns_query(const char* hostname, uint32_t dns_server, uint32_t* result_ip);
void cache_dns_entry(const char* hostname, uint32_t ip_address, uint32_t ttl);
void configure_dns_servers(uint32_t* servers, uint32_t count);

int tcp_send(socket_t* sock, const void* data, size_t len);
int tcp_recv(socket_t* sock, void* data, size_t len);
int udp_send(socket_t* sock, const void* data, size_t len);
int udp_recv(socket_t* sock, void* data, size_t len);

int send_tcp_packet(socket_t* sock, tcp_packet_t* packet);
int send_udp_packet(socket_t* sock, udp_packet_t* packet);

void process_tcp_packet(packet_t* packet);
void process_udp_packet(packet_t* packet);
void process_icmp_packet(packet_t* packet);
void process_arp_packet(packet_t* packet);

void drop_packet(packet_t* packet);
int establish_connection(socket_t* sock);

void scan_wifi_networks(interface_t* iface);
uint32_t generate_transaction_id(void);

void setup_network_protocols(void);
void start_network_services(void);

void create_timer(uint32_t duration_ms, void (*callback)(void*), void* data);
void unblock_ip_timer_callback(void* ip_address);

uint32_t htonl(uint32_t hostlong);
uint16_t htons(uint16_t hostshort);
uint32_t ntohl(uint32_t netlong);
uint16_t ntohs(uint16_t netshort);

#endif