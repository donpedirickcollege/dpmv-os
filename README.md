# Don Pedrick College OS (DPMV OS v0.1 test)

## About

Don Pedrick College OS (DPMV OS) is a real operating system project written in C and Assembly, featuring a Windows 11-style glassmorphic interface and advanced security capabilities.

**Developer:** Dineth Nethsara  
**Support:** +94741566800  
**Domain:** donpedrickcollege.tech  

## Current Implementation Status

This project contains real operating system code including:

### ✅ Implemented Components

**Kernel Core:**
- Multiboot-compliant bootloader entry point (Assembly)
- Basic kernel initialization in C
- Memory management framework with paging structures
- Process scheduling system design
- Device driver framework architecture
- Security domain isolation design

**User Interface:**
- Glassmorphic UI rendering system (C code)
- Windows 11-style desktop environment code
- Taskbar, start menu, and window management
- Theme system with dynamic colors
- Audio system integration

**Applications:**
- Browser application framework
- Security tools integration structure  
- Office suite application designs
- Terminal application implementation
- Calculator and media player code

**Security Framework:**
- Security domain management system
- Penetration testing tools integration points
- Threat monitoring framework
- Encryption system design

### ⚠️ Current Limitations

- **Not yet bootable**: Requires additional kernel implementation for hardware boot
- **Hardware drivers incomplete**: Basic framework exists but needs hardware-specific code
- **Applications are frameworks**: Need full implementation for actual functionality
- **Build system**: Compiles individual components but doesn't create bootable image yet

## File Structure

```
don-pedrick-college-os/
├── kernel/                  # Core OS kernel code
│   ├── arch/x86_64/        # x86-64 architecture support
│   ├── core/               # Kernel initialization
│   ├── mm/                 # Memory management
│   ├── sched/              # Process scheduler
│   ├── security/           # Security framework
│   ├── ui/                 # Graphics and UI system
│   ├── drivers/            # Hardware drivers
│   ├── fs/                 # File system (DPMVFS)
│   └── audio/              # Audio system
├── apps/                   # System applications
├── boot/                   # Bootloader configuration
├── branding/               # Logos and visual assets
├── docs/                   # Documentation
└── config/                 # System configuration
```

## Building the OS

```bash
# Compile kernel components
make clean
make all

# Run build script
./build-os.sh

# Test compilation
./test-os.sh
```

## Requirements

**Build Tools:**
- GCC with 32-bit support
- NASM assembler  
- GNU Make
- GNU binutils

**Target Hardware:**
- x86_64 processor
- 4GB+ RAM
- UEFI or BIOS boot support

## Development Goals

**Security Features:**
- Hypervisor-based isolation
- Multiple security domains
- Integrated penetration testing tools
- Real-time threat monitoring

**User Interface:**
- Windows 11-style glassmorphic design
- Modern desktop environment
- Advanced window management
- Dynamic theming system

**Applications:**
- Complete productivity suite
- Advanced web browser
- Security analysis tools
- Development environment

## Contributing

This is an educational project for Don Pedrick College. The codebase demonstrates modern OS design principles including:

- Hybrid kernel architecture
- Advanced security models
- Modern UI frameworks
- Professional software development practices

## License

Don Pedrick College Proprietary License

## Contact

- **Developer:** Dineth Nethsara
- **Phone:** +94741566800  
- **Website:** donpedrickcollege.tech
- **Institution:** Don Pedrick College

---

*Don Pedrick College - Advancing Computer Science Education*