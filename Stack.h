#include <vector>
#include <cstddef>
#include <stdexcept>

template <typename T>
class stack {
private: 
	std::vector<T> data;

public:
	void push(const T& v) {
		data.push_back(v);
	}

	void pop() {
		if (data.empty())
			throw std::out_of_range("Stack empty");
		data.pop_back();
	}

	T& top() {
		return data.back();
	}

	const T& top() const{
		return data.back();
	}

	bool empty() const {
		return data.empty();
	}

	std::size_t size() const {
		return data.size();
	}

	void swap(s& other) noexcept {
		data.swap(other.data);
	}
};

