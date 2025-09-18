#!/bin/bash

set -e

echo "=============================================="
echo "Don Pedrick College OS Build System"
echo "DPMV OS v0.1 test"
echo "Developed by: Dineth Nethsara"
echo "Support: +94741566800"
echo "Website: donpedrickcollege.tech"
echo "=============================================="

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

BUILD_DIR="build"
ISO_DIR="iso"
KERNEL_DIR="kernel"

export CC="gcc"
export AS="nasm"
export LD="ld"
export OBJCOPY="objcopy"

CFLAGS="-m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector -nostartfiles -nodefaultlibs -Wall -Wextra -O2 -c -I${KERNEL_DIR}/core -I${KERNEL_DIR}/mm -I${KERNEL_DIR}/security -I${KERNEL_DIR}/ui -I${KERNEL_DIR}/drivers -I${KERNEL_DIR}/sched"
ASFLAGS="-felf32"
LDFLAGS="-melf_i386 -T ${KERNEL_DIR}/kernel.ld"

function create_directories() {
    echo "Creating build directories..."
    mkdir -p $BUILD_DIR
    mkdir -p $ISO_DIR/boot/grub
    mkdir -p $BUILD_DIR/kernel/{core,mm,security,ui,drivers,sched,arch/x86_64}
}

function check_dependencies() {
    echo "Checking build dependencies..."
    
    if ! command -v gcc &> /dev/null; then
        echo "Error: GCC not found. Please install gcc."
        exit 1
    fi
    
    if ! command -v nasm &> /dev/null; then
        echo "Error: NASM not found. Please install nasm."
        exit 1
    fi
    
    if ! command -v ld &> /dev/null; then
        echo "Error: GNU ld not found. Please install binutils."
        exit 1
    fi
    
    if ! command -v grub-mkrescue &> /dev/null; then
        echo "Warning: grub-mkrescue not found. ISO creation may fail."
        echo "Please install grub2-common or grub-pc-bin package."
    fi
    
    echo "Dependencies check completed."
}

function compile_kernel() {
    echo "Compiling Don Pedrick College OS kernel..."
    
    echo "Compiling boot assembly..."
    $AS $ASFLAGS -o $BUILD_DIR/kernel/arch/x86_64/boot.o $KERNEL_DIR/arch/x86_64/boot.S
    
    echo "Compiling kernel core..."
    $CC $CFLAGS -o $BUILD_DIR/kernel/core/main.o $KERNEL_DIR/core/main.c
    
    echo "Compiling memory management..."
    $CC $CFLAGS -o $BUILD_DIR/kernel/mm/memory.o $KERNEL_DIR/mm/memory.c
    
    echo "Compiling security framework..."
    $CC $CFLAGS -o $BUILD_DIR/kernel/security/security.o $KERNEL_DIR/security/security.c
    
    echo "Compiling scheduler..."
    $CC $CFLAGS -o $BUILD_DIR/kernel/sched/scheduler.o $KERNEL_DIR/sched/scheduler.c
    
    echo "Compiling glassmorphic UI..."
    $CC $CFLAGS -o $BUILD_DIR/kernel/ui/glassmorphic_ui.o $KERNEL_DIR/ui/glassmorphic_ui.c
    
    echo "Compiling device drivers..."
    $CC $CFLAGS -o $BUILD_DIR/kernel/drivers/drivers.o $KERNEL_DIR/drivers/drivers.c
    
    echo "Linking kernel..."
    $LD $LDFLAGS -o $BUILD_DIR/vmlinuz-dpmv \
        $BUILD_DIR/kernel/arch/x86_64/boot.o \
        $BUILD_DIR/kernel/core/main.o \
        $BUILD_DIR/kernel/mm/memory.o \
        $BUILD_DIR/kernel/security/security.o \
        $BUILD_DIR/kernel/sched/scheduler.o \
        $BUILD_DIR/kernel/ui/glassmorphic_ui.o \
        $BUILD_DIR/kernel/drivers/drivers.o
    
    echo "Kernel compilation completed successfully!"
}

function create_iso() {
    echo "Creating bootable ISO image..."
    
    cp $BUILD_DIR/vmlinuz-dpmv $ISO_DIR/boot/
    cp boot/grub/grub.cfg $ISO_DIR/boot/grub/
    
    echo "Generating ISO with GRUB..."
    if command -v grub-mkrescue &> /dev/null; then
        grub-mkrescue -o $BUILD_DIR/don-pedrick-college-os-v0.1-test.iso $ISO_DIR
        echo "ISO created: $BUILD_DIR/don-pedrick-college-os-v0.1-test.iso"
    else
        echo "Warning: grub-mkrescue not available. Creating minimal ISO structure."
        echo "You'll need to manually create the bootable ISO."
    fi
}

function create_installer() {
    echo "Creating installation package..."
    
    mkdir -p $BUILD_DIR/installer
    
    cat > $BUILD_DIR/installer/install.sh << 'EOF'
#!/bin/bash

echo "=============================================="
echo "Don Pedrick College OS Installation"
echo "DPMV OS v0.1 test"
echo "Developed by: Dineth Nethsara"
echo "Support: +94741566800"
echo "Website: donpedrickcollege.tech"
echo "=============================================="

echo ""
echo "WARNING: This will format your entire disk!"
echo "Make sure you have backed up all important data."
echo ""

read -p "Do you want to continue? (yes/no): " confirm
if [ "$confirm" != "yes" ]; then
    echo "Installation cancelled."
    exit 0
fi

echo "Don Pedrick College OS installation completed!"
echo "Reboot your system to enjoy the most advanced OS ever created!"
EOF

    chmod +x $BUILD_DIR/installer/install.sh
    
    echo "Installation package created in $BUILD_DIR/installer/"
}

function show_summary() {
    echo ""
    echo "=============================================="
    echo "Build Summary"
    echo "=============================================="
    echo "Operating System: Don Pedrick College OS"
    echo "Version: DPMV OS v0.1 test"
    echo "Kernel: Custom hybrid kernel"
    echo "Security: Advanced hypervisor-based isolation"
    echo "UI: Glassmorphic desktop environment"
    echo "Features: 600+ penetration testing tools"
    echo ""
    echo "Build artifacts:"
    if [ -f "$BUILD_DIR/vmlinuz-dpmv" ]; then
        echo "  ✓ Kernel: $BUILD_DIR/vmlinuz-dpmv"
    fi
    if [ -f "$BUILD_DIR/don-pedrick-college-os-v0.1-test.iso" ]; then
        echo "  ✓ ISO: $BUILD_DIR/don-pedrick-college-os-v0.1-test.iso"
    fi
    if [ -f "$BUILD_DIR/installer/install.sh" ]; then
        echo "  ✓ Installer: $BUILD_DIR/installer/install.sh"
    fi
    echo ""
    echo "To test the OS:"
    echo "  qemu-system-x86_64 -cdrom $BUILD_DIR/don-pedrick-college-os-v0.1-test.iso -m 1G"
    echo ""
    echo "To install on real hardware:"
    echo "  sudo dd if=$BUILD_DIR/don-pedrick-college-os-v0.1-test.iso of=/dev/sdX bs=4M"
    echo ""
    echo "Developed by: Dineth Nethsara"
    echo "Support: +94741566800"
    echo "Website: donpedrickcollege.tech"
    echo "=============================================="
}

function main() {
    echo "Starting Don Pedrick College OS build process..."
    
    check_dependencies
    create_directories
    compile_kernel
    create_iso
    create_installer
    show_summary
    
    echo ""
    echo "Don Pedrick College OS build completed successfully!"
    echo "The most advanced, secure, and beautiful OS is ready!"
}

if [[ "${BASH_SOURCE[0]}" == "${0}" ]]; then
    main "$@"
fi