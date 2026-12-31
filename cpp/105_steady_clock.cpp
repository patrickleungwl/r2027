#include <chrono>
#include <iostream>
#include <thread>

int main() {
	const auto t0 = std::chrono::steady_clock::now();
	// do some work
	std::this_thread::sleep_for(std::chrono::milliseconds(200));
	const auto t1 = std::chrono::steady_clock::now();
	const auto diff = t1 - t0;

	const auto d1_us = std::chrono::duration_cast<std::chrono::microseconds>(diff);
	const auto d1_ms = std::chrono::duration_cast<std::chrono::milliseconds>(diff);

	const auto d2_us = std::chrono::duration<double, std::micro>(diff);
	const auto d2_ms = std::chrono::duration<double, std::milli>(diff);

	const std::chrono::duration<double, std::micro> d3_us = diff;
	const std::chrono::duration<double, std::milli> d3_ms = diff;

	std::cout << d1_us.count() << " us\n";
	std::cout << d1_ms.count() << " ms\n";

	std::cout << d2_us.count() << " us\n";
	std::cout << d2_ms.count() << " ms\n";

	std::cout << d3_us.count() << " us\n";
	std::cout << d3_ms.count() << " ms\n";
}
