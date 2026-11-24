#!/usr/bin/env zsh

# Parametri Architetturali
VM_RAM="1024"
VM_CORES="2"
ISO_FILE="alpine-virt-3.20.0-x86_64.iso"

echo "[SYS] Innesco Hypervisor Bare-Metal..."
echo "[SYS] CPU: $VM_CORES Core | RAM: ${VM_RAM}MB"
echo "[SYS] Per uscire dalla console seriale: premi 'Ctrl+a' seguito da 'x'"
echo "------------------------------------------------------------------"

qemu-system-x86_64 \
    -nographic \
    -machine type=q35,accel=kvm \
    -cpu host \
    -smp "$VM_CORES" \
    -m "$VM_RAM" \
    -cdrom "$ISO_FILE" \
    -boot d \
    -netdev user,id=net0,hostfwd=tcp::2222-:22 \
    -device virtio-net-pci,netdev=net0
