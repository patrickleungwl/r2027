#include <sys/mman.h>
#include <sys/eventfd.h>
#include <sys/stat.h>        /* For mode constants */
#include <fcntl.h>           /* For O_* constants */
#include <unistd.h>
#include <iostream>
#include <cstring>
#include <chrono>
#include <string>
#include <thread>

static constexpr int SHM_SIZE = 4096; // size of shared memory object
static const char* name = "/my_shm";


static int shm_cleaner() {
    shm_unlink(name);
    return 0;
}

static int shm_reader() {
    int shm_fd = shm_open(name, O_RDONLY, 0);
    if (shm_fd == -1) {
        std::cerr << "shm_open failed" << std::endl;
        return 1;
    }

    // Map the shared memory object into the process's address space
    void* ptr = mmap(0, SHM_SIZE, PROT_READ, MAP_SHARED, shm_fd, 0);
    if (ptr == MAP_FAILED) {
        std::cerr << "mmap failed" << std::endl;
        return 1;
    }

    int i=0;
    while (i++<10) {
        std::cout << "read:" << (char *)ptr << '\n';
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    munmap(ptr, SHM_SIZE);
    close(shm_fd);
    
    return 0;
}

static int shm_writer() {
    int shm_fd = shm_open(name, O_CREAT | O_RDWR | O_EXCL, S_IRUSR | S_IWUSR);
    if (shm_fd == -1) {
        std::cerr << "shm_open failed" << std::endl;
        return 1;
    }

    // Set the size of the shared memory object
    if (ftruncate(shm_fd, SHM_SIZE) == -1) {
        std::cerr << "ftruncate failed" << std::endl;
        return 1;
    }

    // Map the shared memory object into the process's address space
    void* ptr = mmap(0, SHM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (ptr == MAP_FAILED) {
        std::cerr << "mmap failed" << std::endl;
        return 1;
    }

    int i=0;
    while (i++<10) {
        std::string s;
        s = std::to_string(i);
        strcpy((char *)ptr, s.data() );
        std::cout << "published " << s << '\n';
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    munmap(ptr, 4096);
    close(shm_fd);
    return 0;
}


int main(int argc, char* argv[]) {

    if (argc == 0) {
        std::cerr << "Usage: r|w|c" << std::endl;
        return 1;
    }

    if (argv[1][0] == 'r') {
        return shm_reader();
    }

    if (argv[1][0] == 'w') {
        return shm_writer();
    }
    
    if (argv[1][0] == 'c') {
        return shm_cleaner();
    }

    return 0;
}
