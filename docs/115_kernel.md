# kernel

## what's wrong with system calls

What happens on a system call like read(fd, buf, n);

- privilege change
- copying
- cache pollution
- scheduling

## privilege change

User code runs in user mode (ring 3).  Code in user mode cannot touch hardware
directly.  The syscall switches the CPU to kernel mode (ring 0) and jumps to 
a fixed kernel entry point.

Where this is slow- the cpu switches to a kernel stack and saves your user 
stacks' registers.  This step is already slower than normal function calls.

## copying

The kernel checks the file descriptor is valid- and copies the data into the
user's buffer.  

Returning a pointer would have been faster but that would allow the user direct
access to the hardware.  And this enforces user-kernel isolation.

## kernel page tables

Now user and kernel modes have separate memory page tables.  

## cache pollution

The kernel code and data are now in L1/L2 cache.  To re-enter user code space,
the CPU mustreload code/data into L1/L2 cache. 

## scheduling

Your user code will most likely be pre-empted by another process. 

A function call is a few cycles.  
A getpid() is 300-1000 cycles.
A read() could be a few thousand cycles.

---
## user cheats

There are *some* syscalls that run in user space.  These are low-risk read-only
functions like clock_gettime, gettimeofday, time, getcpu. 

There is a small shared library loaded into each user process- called the
vDSO, the *virtual Dynamic Shared Object*.  

This vDSO library contains user-space implementations of those handy less-risky
syscalls.



