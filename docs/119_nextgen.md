# nextgen 

nextgen machines are beasts. 

128 cores
Intel Xeon 
32 cores per socket
2 sockets

Okay so only 64 real cores.  The 128 are logical cores, made up with
hyperthreading.

When 1 thread stalls on a memory cache miss or fetch, a second thread
runs on the same physical core's ALU, FPUs.  The hyperthreading cores
share the same L1/L2 caches.

This is dangerous - two threads can thrash the L1/L2 caches.

