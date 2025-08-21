#pragma once

template<typename T>
class MyVector {
public:
	MyVector() :size(0), capacity(2) {
		data = new T[capacity];
	}
	~MyVector() {
		if (data) {
			delete[] data;
		}
	}
	void push_back(T& newData) {
		if (size == capacity) {
			ReAllocate(capacity * 2);
		}
		data[size++] = newData;
	}
	// rvalue 이동 지원
	void push_back(T&& newData) {
		if (size == capacity) ReAllocate(capacity * 2);
		data[size++] = std::move(newData);
	}

	int GetSize() {
		return size;
	}

	T& operator[](size_t index) {
		return data[index];
	}

	// 상수 객체용
	const T& operator[](size_t index) const {
		return data[index];
	}
private:
	void ReAllocate(int newCapacity) {
		T* newData = new T[newCapacity];

		for (int i = 0; i < size; ++i) {
			newData[i] = data[i]; // 복사 생성자 / 대입 연산자 호출
		}

		delete[] data;
		data = newData;
		capacity = newCapacity;
	}
private:
	T* data = nullptr;
	int size;
	int capacity;
};