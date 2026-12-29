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

struct Slot {
    std::uint64_t payload; // or fixed-size POD message
};

struct alignas(64) SharedRing {
    static constexpr std::size_t Capacity = 16; // power of two
    static constexpr std::size_t Mask = Capacity - 1;

    std::atomic<std::uint32_t> init_state{0}; // 0=uninit, 1=initing, 2=ready
    alignas(64) std::atomic<std::uint64_t> head{0}; // written by writer
    alignas(64) std::atomic<std::uint64_t> tail{0}; // written by reader
    alignas(64) Slot slots[Capacity];
};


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

    SharedRing *ring = static_cast<SharedRing *>(ptr);
    std::cout << ring->slots[0].payload << '\n';
    
    std::this_thread::sleep_for(std::chrono::seconds(5));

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
    close(shm_fd);

    if (ptr == MAP_FAILED) {
        std::cerr << "mmap failed" << std::endl;
        return 1;
    }

    memset(ptr, 0x00, sizeof(SharedRing));
    SharedRing *ring = new (ptr) SharedRing{};
    ring->slots[0].payload = 88;
    ring->init_state.store(2, std::memory_order_release);

    std::this_thread::sleep_for(std::chrono::seconds(10));

    munmap(ptr, SHM_SIZE);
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
