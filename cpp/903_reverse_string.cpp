#include <vector>
#include <iostream>

class Solution{
public:
	void reverseString(std::vector<char>& s) {
		if (s.empty())
			return;

		int l = 0;
		int r = s.size()-1;
		while (l != r) {
			char t = s[l];
			s[l] = s[r];
			s[r] = t;
			++l;
			--r;
		}
	}

	void print(std::vector<char>& s) {
		for (const auto& c : s) {
			std::cout << c;
		}
		std::cout << '\n';
	}
};

int main() {
	Solution s;
	std::vector<char> v{ 'h', 'e', 'l', 'l', 'o' };
	s.print(v);
	s.reverseString(v);
	s.print(v);
}
