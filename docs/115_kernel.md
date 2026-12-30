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

The scheduler can also run thread on another core- with cold L1/L2 caches. 
This is called thread migration.
On another NUMA socket- which means it'd need to fetch data across NUMA nodes. 

## cpu pinning

    cpu_set_t set;          // bit mask of cpus the thread can use
    CPU_ZERO(&set);         // clear out the mask
    CPU_SET(2, &set);       // allow logical cpu 2 only
    int err = sched_setaffinity(0, sizeof(set), &set); // 0=self

On hyperthreading chips, logical cpus are virtual cpus. 
On 8 core Xeon with HT on, logical cpu 0 and logical cpu 8 share 
physical core 0 and its L1/L2 caches. 

With HT off, there is only logical cpus 0-7.  

Can also use taskset command to pin a process from the command line

    taskset -c 2 command
    taskset --cpu-list 0-3 command


## turn off cpu 

to turn off cpu21

    echo 0 > /sys/devices/system/cpu/cpu21/online

to turn off all virtual (hyperthreading) cpu

    echo off > /sys/devices/system/cpu/smt/control 


## optimally

pin, allocate, touch





---
## user cheats

There are *some* syscalls that run in user space.  These are low-risk read-only
functions like clock_gettime, gettimeofday, time, getcpu. 

There is a small shared library loaded into each user process- called the
vDSO, the *virtual Dynamic Shared Object*.  

This vDSO library contains user-space implementations of those handy less-risky
syscalls.

At process startup, the kernel maps a read-only data page (known as the vvar page)
into the process' own memory- and keeps it updated with a base time, a base TSC
(timestamp counter), and a scale factor.  The rdtsc (read-timestamp counter)
function calcs base-time + (tsc_now - base_tsc) x scale. 

This vvar page is really a read-only shared-memory into the kernel's page. 

There is also a sequence lock (a flag) to make the function fallback to a real
system-call if the kernel is in the middle of an update. 


### std::chrono::steady_clock::now()

steady_clock makes the same call via clock_gettime into TSC- and handles the 
calc scale/time conversions.  This call is also fat at around 20ns. 



