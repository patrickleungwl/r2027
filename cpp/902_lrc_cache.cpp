#include <iostream>
#include <list>
#include <unordered_map>

/*

Implement the LRUCache class:

LRUCache(int capacity) Initialize the LRU cache with positive size capacity.

int get(int key) 
    Return the value of the key if the key exists, otherwise return -1.

void put(int key, int value) 
    Update the value of the key if the key exists. Otherwise, add the key-value
    pair to the cache. If the number of keys exceeds the capacity from this
    operation, evict the least recently used key.

The functions get and put must each run in O(1) average time complexity.

Use a linked-list-
each time use a key, put that item in the front.


*/


class LRUCache {
    struct Item {
        int key;
        int value;
    };

    int maxsize_;
    int size_;
    std::list<Item> list_;
    std::unordered_map<int, std::list<Item>::iterator> pos_;  // idx location of item int
                                                              
                                                             
    void debug() {
        for (auto n : list_) {
            std::cout << n.key << ',' << n.value << " ";
        }
        std::cout << '\n';
    }

    void put_item_in_front_of_list(int key, value) {
        // put value to front again- most recently used
        list_.push_front(Item{key,value});
        pos_[key] = list_.begin();
    }


public:
    LRUCache(int capacity) :  maxsize_{capacity}, size_{0} {
    }

    int get(int key) {
        int value = -1;
        const auto& iter = pos_.find(key);
        if (iter != pos_.end()) {
            value = iter->second->value;

            list_.erase(iter->second); // remove old value
            put_item_in_front_of_list(key, value);
        }
        return value;
    }
    
    void put(int key, int value) {
        const auto& iter = pos_.find(key);
        if (iter == pos_.end()) {
            // do we have room?
            if (size_ == maxsize_) {
                // remove least recently used- the last one
                Item item = list_.back();
                list_.pop_back();
                pos_.erase(item.key);
                --size_;
            }
            put_item_in_front_of_list(key, value);
            ++size_;
        } else {
            // already exists
            list_.erase(iter->second); // remove old value
            put_item_in_front_of_list(key, value);
        }
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */

int main() {
    LRUCache c(3);
    c.put(100,101);
    c.put(200,201);
    c.put(300,301);
    c.debug();
    std::cout << c.get(100) << std::endl;
    c.debug();
    std::cout << c.get(300) << std::endl;
    // did not use 200, least used
    c.debug();
    c.put(400,401);     // should evict 200 at this point
    c.debug();
    std::cout << c.get(200) << std::endl;
    
}
