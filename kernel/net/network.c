#include "network.h"
#include "kernel.h"
#include "memory.h"
#include "drivers.h"
#include "security.h"

static network_stack_t network_stack;
static interface_t interfaces[MAX_INTERFACES];
static socket_t sockets[MAX_SOCKETS];
static route_table_entry_t routing_table[MAX_ROUTES];

void init_network_stack(void) {
    network_stack.interfaces_count = 0;
    network_stack.sockets_count = 0;
    network_stack.routes_count = 0;
    network_stack.packet_filters_enabled = true;
    network_stack.firewall_enabled = true;
    network_stack.deep_packet_inspection = true;
    
    init_interfaces();
    init_routing_table();
    init_firewall();
    init_dns_resolver();
    init_dhcp_client();
    
    setup_network_protocols();
    start_network_services();
}

void init_interfaces(void) {
    for (int i = 0; i < MAX_INTERFACES; i++) {
        interfaces[i].active = false;
        interfaces[i].type = INTERFACE_UNKNOWN;
    }
    
    detect_network_hardware();
    configure_loopback_interface();
}

void detect_network_hardware(void) {
    for (uint32_t i = 0; i < MAX_DEVICES; i++) {
        device_t* device = get_device_by_id(i);
        if (device && device->type == DEVICE_NETWORK && device->active) {
            create_network_interface(device);
        }
    }
}

void create_network_interface(device_t* device) {
    if (network_stack.interfaces_count >= MAX_INTERFACES) return;
    
    interface_t* iface = &interfaces[network_stack.interfaces_count];
    iface->id = network_stack.interfaces_count;
    iface->device = device;
    iface->active = true;
    iface->type = classify_network_device(device);
    iface->mtu = 1500;
    iface->flags = IFF_UP | IFF_BROADCAST | IFF_MULTICAST;
    
    snprintf(iface->name, sizeof(iface->name), "eth%d", network_stack.interfaces_count);
    
    if (iface->type == INTERFACE_ETHERNET) {
        generate_mac_address(iface->mac_address);
        setup_ethernet_interface(iface);
    } else if (iface->type == INTERFACE_WIFI) {
        generate_mac_address(iface->mac_address);
        setup_wifi_interface(iface);
    }
    
    network_stack.interfaces_count++;
    
    printf("Network interface %s created\n", iface->name);
}

interface_type_t classify_network_device(device_t* device) {
    uint32_t class_code = device->pci_info.class_code;
    uint8_t sub_class = (class_code >> 8) & 0xFF;
    
    if (sub_class == 0x00) return INTERFACE_ETHERNET;
    if (sub_class == 0x80) return INTERFACE_WIFI;
    return INTERFACE_UNKNOWN;
}

void configure_loopback_interface(void) {
    interface_t* lo = &interfaces[network_stack.interfaces_count];
    lo->id = network_stack.interfaces_count;
    lo->active = true;
    lo->type = INTERFACE_LOOPBACK;
    lo->mtu = 65536;
    lo->flags = IFF_UP | IFF_LOOPBACK | IFF_RUNNING;
    
    strcpy(lo->name, "lo");
    
    lo->ipv4_address.addr = htonl(0x7F000001);
    lo->ipv4_netmask.addr = htonl(0xFF000000);
    lo->ipv4_gateway.addr = 0;
    
    network_stack.interfaces_count++;
    
    printf("Loopback interface configured\n");
}

void setup_ethernet_interface(interface_t* iface) {
    if (iface->device && iface->device->driver && iface->device->driver->init) {
        iface->device->driver->init(iface->device);
    }
    
    iface->flags |= IFF_RUNNING;
    
    start_dhcp_client(iface);
}

void setup_wifi_interface(interface_t* iface) {
    if (iface->device && iface->device->driver && iface->device->driver->init) {
        iface->device->driver->init(iface->device);
    }
    
    iface->wifi_info.connected = false;
    iface->wifi_info.signal_strength = 0;
    iface->wifi_info.security_type = WIFI_SECURITY_NONE;
    
    scan_wifi_networks(iface);
}

void generate_mac_address(uint8_t mac[6]) {
    mac[0] = 0x02;
    mac[1] = 0x00;
    
    for (int i = 2; i < 6; i++) {
        mac[i] = generate_random_byte() & 0xFF;
    }
}

int create_socket(int domain, int type, int protocol) {
    for (int i = 0; i < MAX_SOCKETS; i++) {
        if (!sockets[i].active) {
            socket_t* sock = &sockets[i];
            sock->id = i;
            sock->domain = domain;
            sock->type = type;
            sock->protocol = protocol;
            sock->active = true;
            sock->connected = false;
            sock->listening = false;
            sock->rx_buffer_size = 0;
            sock->tx_buffer_size = 0;
            
            network_stack.sockets_count++;
            return i;
        }
    }
    return -1;
}

int bind_socket(int sockfd, const struct sockaddr* addr, socklen_t addrlen) {
    if (sockfd < 0 || sockfd >= MAX_SOCKETS) return -1;
    if (!sockets[sockfd].active) return -1;
    
    socket_t* sock = &sockets[sockfd];
    
    if (addr->sa_family == AF_INET) {
        struct sockaddr_in* addr_in = (struct sockaddr_in*)addr;
        sock->local_addr.ipv4 = addr_in->sin_addr;
        sock->local_port = ntohs(addr_in->sin_port);
    }
    
    return 0;
}

int listen_socket(int sockfd, int backlog) {
    if (sockfd < 0 || sockfd >= MAX_SOCKETS) return -1;
    if (!sockets[sockfd].active) return -1;
    
    socket_t* sock = &sockets[sockfd];
    sock->listening = true;
    sock->backlog = backlog;
    
    return 0;
}

int connect_socket(int sockfd, const struct sockaddr* addr, socklen_t addrlen) {
    if (sockfd < 0 || sockfd >= MAX_SOCKETS) return -1;
    if (!sockets[sockfd].active) return -1;
    
    socket_t* sock = &sockets[sockfd];
    
    if (addr->sa_family == AF_INET) {
        struct sockaddr_in* addr_in = (struct sockaddr_in*)addr;
        sock->remote_addr.ipv4 = addr_in->sin_addr;
        sock->remote_port = ntohs(addr_in->sin_port);
    }
    
    if (establish_connection(sock) == 0) {
        sock->connected = true;
        return 0;
    }
    
    return -1;
}

int send_data(int sockfd, const void* buf, size_t len, int flags) {
    if (sockfd < 0 || sockfd >= MAX_SOCKETS) return -1;
    if (!sockets[sockfd].active || !sockets[sockfd].connected) return -1;
    
    socket_t* sock = &sockets[sockfd];
    
    if (sock->type == SOCK_STREAM) {
        return tcp_send(sock, buf, len);
    } else if (sock->type == SOCK_DGRAM) {
        return udp_send(sock, buf, len);
    }
    
    return -1;
}

int recv_data(int sockfd, void* buf, size_t len, int flags) {
    if (sockfd < 0 || sockfd >= MAX_SOCKETS) return -1;
    if (!sockets[sockfd].active) return -1;
    
    socket_t* sock = &sockets[sockfd];
    
    if (sock->type == SOCK_STREAM) {
        return tcp_recv(sock, buf, len);
    } else if (sock->type == SOCK_DGRAM) {
        return udp_recv(sock, buf, len);
    }
    
    return -1;
}

void init_firewall(void) {
    firewall_t* fw = &network_stack.firewall;
    fw->enabled = true;
    fw->default_policy = FIREWALL_DROP;
    fw->rules_count = 0;
    fw->packets_processed = 0;
    fw->packets_allowed = 0;
    fw->packets_dropped = 0;
    
    add_firewall_rule(FIREWALL_ALLOW, PROTOCOL_TCP, 0, 0, 22, 22, "SSH access");
    add_firewall_rule(FIREWALL_ALLOW, PROTOCOL_TCP, 0, 0, 80, 80, "HTTP access");
    add_firewall_rule(FIREWALL_ALLOW, PROTOCOL_TCP, 0, 0, 443, 443, "HTTPS access");
    add_firewall_rule(FIREWALL_ALLOW, PROTOCOL_UDP, 0, 0, 53, 53, "DNS queries");
    add_firewall_rule(FIREWALL_ALLOW, PROTOCOL_ICMP, 0, 0, 0, 0, "ICMP ping");
    
    add_firewall_rule(FIREWALL_DROP, PROTOCOL_TCP, 0, 0, 135, 139, "Block SMB");
    add_firewall_rule(FIREWALL_DROP, PROTOCOL_TCP, 0, 0, 445, 445, "Block SMB2");
    add_firewall_rule(FIREWALL_DROP, PROTOCOL_UDP, 0, 0, 137, 138, "Block NetBIOS");
}

void add_firewall_rule(firewall_action_t action, protocol_t protocol, 
                      uint32_t src_ip, uint32_t dst_ip, 
                      uint16_t src_port, uint16_t dst_port, 
                      const char* description) {
    if (network_stack.firewall.rules_count >= MAX_FIREWALL_RULES) return;
    
    firewall_rule_t* rule = &network_stack.firewall.rules[network_stack.firewall.rules_count];
    rule->action = action;
    rule->protocol = protocol;
    rule->src_ip = src_ip;
    rule->dst_ip = dst_ip;
    rule->src_port = src_port;
    rule->dst_port = dst_port;
    rule->enabled = true;
    
    strcpy(rule->description, description);
    
    network_stack.firewall.rules_count++;
}

firewall_action_t check_firewall_rules(packet_t* packet) {
    firewall_t* fw = &network_stack.firewall;
    
    if (!fw->enabled) return FIREWALL_ALLOW;
    
    for (uint32_t i = 0; i < fw->rules_count; i++) {
        firewall_rule_t* rule = &fw->rules[i];
        if (!rule->enabled) continue;
        
        if (rule->protocol != PROTOCOL_ANY && rule->protocol != packet->protocol) continue;
        if (rule->src_ip != 0 && rule->src_ip != packet->src_ip) continue;
        if (rule->dst_ip != 0 && rule->dst_ip != packet->dst_ip) continue;
        if (rule->src_port != 0 && rule->src_port != packet->src_port) continue;
        if (rule->dst_port != 0 && rule->dst_port != packet->dst_port) continue;
        
        if (rule->action == FIREWALL_DROP) {
            fw->packets_dropped++;
            log_security_event(SECURITY_INFO, 0, "Packet dropped by firewall");
        } else {
            fw->packets_allowed++;
        }
        
        return rule->action;
    }
    
    if (fw->default_policy == FIREWALL_DROP) {
        fw->packets_dropped++;
        log_security_event(SECURITY_WARNING, 0, "Packet dropped by default policy");
    } else {
        fw->packets_allowed++;
    }
    
    return fw->default_policy;
}

void process_incoming_packet(packet_t* packet) {
    network_stack.firewall.packets_processed++;
    
    if (network_stack.deep_packet_inspection) {
        analyze_packet_content(packet);
    }
    
    firewall_action_t action = check_firewall_rules(packet);
    if (action == FIREWALL_DROP) {
        drop_packet(packet);
        return;
    }
    
    switch (packet->protocol) {
        case PROTOCOL_TCP:
            process_tcp_packet(packet);
            break;
        case PROTOCOL_UDP:
            process_udp_packet(packet);
            break;
        case PROTOCOL_ICMP:
            process_icmp_packet(packet);
            break;
        case PROTOCOL_ARP:
            process_arp_packet(packet);
            break;
        default:
            drop_packet(packet);
            break;
    }
}

void analyze_packet_content(packet_t* packet) {
    if (packet->data_size < 20) return;
    
    const uint8_t* data = packet->data;
    
    if (detect_malicious_patterns(data, packet->data_size)) {
        log_security_event(SECURITY_HIGH, 0, "Malicious packet detected");
        packet->malicious = true;
    }
    
    if (detect_port_scan(packet)) {
        log_security_event(SECURITY_MEDIUM, 0, "Port scan detected");
        block_source_ip(packet->src_ip, 300);
    }
    
    if (detect_ddos_pattern(packet)) {
        log_security_event(SECURITY_HIGH, 0, "DDoS attack detected");
        block_source_ip(packet->src_ip, 3600);
    }
}

bool detect_malicious_patterns(const uint8_t* data, uint32_t size) {
    const char* malicious_signatures[] = {
        "/../",
        "%2e%2e%2f",
        "<script>",
        "javascript:",
        "eval(",
        "document.cookie"
    };
    
    for (int i = 0; i < 6; i++) {
        if (memmem(data, size, malicious_signatures[i], strlen(malicious_signatures[i]))) {
            return true;
        }
    }
    
    return false;
}

bool detect_port_scan(packet_t* packet) {
    static uint32_t scan_tracker[256];
    static uint32_t tracker_count = 0;
    
    uint32_t src_hash = packet->src_ip % 256;
    scan_tracker[src_hash]++;
    
    if (scan_tracker[src_hash] > 50) {
        return true;
    }
    
    return false;
}

bool detect_ddos_pattern(packet_t* packet) {
    static uint32_t packet_count = 0;
    static uint64_t last_check = 0;
    
    packet_count++;
    uint64_t current_time = get_system_time();
    
    if (current_time - last_check > 1000) {
        if (packet_count > 10000) {
            return true;
        }
        packet_count = 0;
        last_check = current_time;
    }
    
    return false;
}

void block_source_ip(uint32_t ip_address, uint32_t duration_seconds) {
    add_firewall_rule(FIREWALL_DROP, PROTOCOL_ANY, ip_address, 0, 0, 0, "Temporary IP block");
    
    create_timer(duration_seconds * 1000, unblock_ip_timer_callback, (void*)ip_address);
}

void start_dhcp_client(interface_t* iface) {
    if (iface->type == INTERFACE_LOOPBACK) return;
    
    dhcp_request_t dhcp_request;
    dhcp_request.message_type = DHCP_DISCOVER;
    dhcp_request.client_mac = *(uint64_t*)iface->mac_address;
    dhcp_request.transaction_id = generate_transaction_id();
    
    send_dhcp_packet(iface, &dhcp_request);
    
    printf("DHCP request sent on %s\n", iface->name);
}

void process_dhcp_response(interface_t* iface, dhcp_response_t* response) {
    if (response->message_type == DHCP_OFFER) {
        iface->ipv4_address.addr = response->offered_ip;
        iface->ipv4_netmask.addr = response->subnet_mask;
        iface->ipv4_gateway.addr = response->gateway_ip;
        
        configure_dns_servers(response->dns_servers, response->dns_count);
        
        iface->flags |= IFF_CONFIGURED;
        
        printf("Interface %s configured:\n", iface->name);
        printf("  IP: %d.%d.%d.%d\n", 
               (iface->ipv4_address.addr >> 24) & 0xFF,
               (iface->ipv4_address.addr >> 16) & 0xFF,
               (iface->ipv4_address.addr >> 8) & 0xFF,
               iface->ipv4_address.addr & 0xFF);
    }
}

void init_dns_resolver(void) {
    dns_resolver_t* dns = &network_stack.dns_resolver;
    dns->enabled = true;
    dns->cache_size = 0;
    dns->default_ttl = 3600;
    
    add_dns_server(htonl(0x08080808));
    add_dns_server(htonl(0x08080404));
    
    dns->servers_count = 2;
}

void add_dns_server(uint32_t server_ip) {
    dns_resolver_t* dns = &network_stack.dns_resolver;
    if (dns->servers_count >= MAX_DNS_SERVERS) return;
    
    dns->servers[dns->servers_count] = server_ip;
    dns->servers_count++;
}

int resolve_hostname(const char* hostname, uint32_t* ip_address) {
    dns_resolver_t* dns = &network_stack.dns_resolver;
    
    dns_cache_entry_t* cached = find_dns_cache_entry(hostname);
    if (cached && !is_dns_entry_expired(cached)) {
        *ip_address = cached->ip_address;
        return 0;
    }
    
    for (uint32_t i = 0; i < dns->servers_count; i++) {
        if (send_dns_query(hostname, dns->servers[i], ip_address) == 0) {
            cache_dns_entry(hostname, *ip_address, dns->default_ttl);
            return 0;
        }
    }
    
    return -1;
}

int tcp_send(socket_t* sock, const void* data, size_t len) {
    if (!sock->connected) return -1;
    
    tcp_packet_t tcp_packet;
    tcp_packet.src_port = sock->local_port;
    tcp_packet.dst_port = sock->remote_port;
    tcp_packet.seq_num = sock->seq_num;
    tcp_packet.ack_num = sock->ack_num;
    tcp_packet.flags = TCP_FLAG_PSH | TCP_FLAG_ACK;
    tcp_packet.window_size = 65535;
    tcp_packet.data_len = len;
    tcp_packet.data = (uint8_t*)data;
    
    int result = send_tcp_packet(sock, &tcp_packet);
    if (result == 0) {
        sock->seq_num += len;
    }
    
    return result;
}

int udp_send(socket_t* sock, const void* data, size_t len) {
    udp_packet_t udp_packet;
    udp_packet.src_port = sock->local_port;
    udp_packet.dst_port = sock->remote_port;
    udp_packet.length = len + sizeof(udp_header_t);
    udp_packet.data_len = len;
    udp_packet.data = (uint8_t*)data;
    
    return send_udp_packet(sock, &udp_packet);
}

uint32_t htonl(uint32_t hostlong) {
    return ((hostlong & 0xFF) << 24) |
           (((hostlong >> 8) & 0xFF) << 16) |
           (((hostlong >> 16) & 0xFF) << 8) |
           ((hostlong >> 24) & 0xFF);
}

uint16_t htons(uint16_t hostshort) {
    return ((hostshort & 0xFF) << 8) | ((hostshort >> 8) & 0xFF);
}

uint32_t ntohl(uint32_t netlong) {
    return htonl(netlong);
}

uint16_t ntohs(uint16_t netshort) {
    return htons(netshort);
}