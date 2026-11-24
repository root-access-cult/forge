.global _start
.text
_start:
    /* sys_exit per aarch64 */
    mov x8, 93
    mov x0, 0
    svc 0
