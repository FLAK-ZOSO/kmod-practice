# Linux kernel modules practice

Just me practicing writing Linux kernel modules from scratch, initially following [The Linux Kernel Module Programming Guide](https://sysprog21.github.io/lkmpg).

## `proc-6`

This practice aims at creating a `/proc/` pseudofile that userspace can write a message to and read its hash from.

- https://www.kernel.org/doc/html/latest/crypto/

There is absolutely no claim of this module working with concurrent read and/or writes.
