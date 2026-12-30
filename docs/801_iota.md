# iota

std::iota in numeric is a std algo that fills a range with sequentially 
increasing values, starting from a given value.

    #include <numeric>
    #include <vector>

    int main() {
        std::vector<int> v(5);
        std::iota(v.begin(), v.end(), 10);  // fills with 10,11,12..
    }
