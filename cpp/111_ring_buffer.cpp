#include <iostream>
#include <chrono>
#include <array>
#include <thread>

// how can I enforce N must be a power of 2?
// 16 bit unsigned int = 64K
// 2 bytes storage

struct alignas(64) Tick {
    std::uint16_t sym_id;
    std::uint16_t bid;
    std::uint16_t ask;

    Tick() : sym_id{0}, bid{0}, ask{0} {}

    Tick(std::uint16_t s, std::uint16_t b, std::uint16_t a) : 
        sym_id{s}, bid{b}, ask{a} {
    }
};

std::ostream& operator<<(std::ostream& o, const Tick& tk) {
    o << tk.sym_id;
    return o;
}

template<class T, std::size_t N>
class SPSCRingBuffer {
    std::array<T, N> buf_ {};       // N slots, continuous, local memory
    std::size_t head_ = 1;
    std::size_t tail_ = 0;
    std::size_t count_ = 0;
    std::size_t kmask_ = N-1;
public:
    bool empty() const { return count_ == 0; }
    std::size_t size() const { return count_; }

    // don't care if slow consumer, just overwrite
    void push(const T& value) {
        buf_[head_] = value;
        ++count_;
        head_ = (head_ + 1) & kmask_;
    }

    std::optional<T> pop() {
        if (empty()) {
            return std::nullopt;
        }
        std::size_t tail_idx = tail_;
        tail_ = (tail_ + 1) & kmask_;
        --count_;

        return buf_[tail_idx];
    }
};

// let's have a single thread as publisher
// another thread as consumer
//
int main() {
    SPSCRingBuffer<Tick, 256> buffer;

    std::jthread writer( [&buffer]() {
        std::cout << "starting push\n";
        for (int i=0; i<1000; ++i) {
            Tick tk(i, 99, 100);
            buffer.push(tk);
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        std::cout << "pushed\n";
    } );

    std::jthread reader( [&buffer](std::stop_token token) {
        std::cout << "starting read\n";
        while (!buffer.empty() && !token.stop_requested()) {
            auto tk = buffer.pop();
            if (tk.has_value()) {
                std::cout << "read: " << tk.value().sym_id << '\n';
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
        std::cout << "finished reading\n";
    } );


    std::this_thread::sleep_for(std::chrono::seconds(11));
    reader.request_stop();
    std::cout << "end\n";
}


