.global _start
.text
_start:
    /* Uscita sicura (syscall generica) */
    mov $60, %rax   /* sys_exit per x86_64, adatta per altre architetture */
    xor %rdi, %rdi  /* status = 0 */
    syscall
