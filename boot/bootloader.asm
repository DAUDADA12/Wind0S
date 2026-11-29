[bits 16]
[org 0x7C00]

%ifndef KERNEL_SECTORS
%define KERNEL_SECTORS 128
%endif

start:
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00
    mov [boot_drive], dl

    mov si, 1
    mov word [sectors_left], KERNEL_SECTORS
read_loop:
    cmp word [sectors_left], 0
    je read_done

    mov ax, si
    dec ax
    mov bx, 32
    mul bx
    add ax, 0x1000
    mov es, ax
    xor bx, bx

    mov ax, si
    xor dx, dx
    mov di, 36
    div di
    mov ch, al
    mov ax, dx
    xor dx, dx
    mov di, 18
    div di
    mov dh, al
    mov al, dl
    inc al
    mov cl, al

    mov ah, 0x02
    mov al, 1
    mov dl, [boot_drive]
    int 0x13
    jc disk_error

    inc si
    dec word [sectors_left]
    jmp read_loop

read_done:
    cli
    lgdt [gdt_descriptor]
    mov eax, cr0
    or eax, 1
    mov cr0, eax
    jmp 0x08:protected_mode

[bits 32]
protected_mode:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, 0x90000
    call 0x10000
    cli
    hlt
    jmp $

disk_error:
    mov ah, 0x0E
    mov al, 'E'
    int 0x10
.hang:
    jmp .hang

gdt_start:
    dq 0x0000000000000000
    dq 0x00CF9A000000FFFF
    dq 0x00CF92000000FFFF
gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

sectors_left: dw 0
boot_drive: db 0

times 510-($-$$) db 0
dw 0xAA55
