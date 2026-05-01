#pragma once

#include <stdexcept>

template<typename T>
class FlattenedArray2D
{
public:
	FlattenedArray2D(size_t width, size_t height)
		: m_Width(width), m_Height(height), m_Buffer(new T[width * height]), m_OwnsBuffer(true)
	{
		for (int i = 0; i < width * height; i++)
			operator[](i) = T{};
	}

	FlattenedArray2D(size_t width, size_t height, T* buffer)
		: m_Width(width), m_Height(height), m_Buffer(buffer), m_OwnsBuffer(false)
	{
	}

	~FlattenedArray2D()
	{
		if (m_OwnsBuffer)
			delete[] m_Buffer;
	}

	T& Get(int x, int y) { return m_Buffer[y * m_Width + x]; }
	void Set(int x, int y, const T& val) { m_Buffer[y * m_Width + x] = val; }

	T& SafeGet(int x, int y)
	{
		if (x < 0 || x >= m_Width || y < 0 || y >= m_Height)
			throw std::out_of_range("Attempted to access value outside the FlattenedArray2D!");

		return m_Buffer[y * m_Width + x];
	}

	const T& SafeGet(int x, int y) const
	{
		if (x < 0 || x >= m_Width || y < 0 || y >= m_Height)
			throw std::out_of_range("Attempted to access value outside the FlattenedArray2D!");

		return m_Buffer[y * m_Width + x];
	}

	void SafeSet(int x, int y, const T& val)
	{
		if (x < 0 || x >= m_Width || y < 0 || y >= m_Height)
			throw std::out_of_range("Attempted to access value outside the FlattenedArray2D!");

		m_Buffer[y * m_Width + x] = val;
	}

	size_t GetWidth() const { return m_Width; }
	size_t GetHeight() const { return m_Height; }

	T* GetBuffer() { return m_Buffer; }
	const T* GetBuffer() const { return m_Buffer; }

	T& operator[](int i) { return m_Buffer[i]; }
	const T& operator[](int i) const { return m_Buffer[i]; }
private:
	size_t m_Width;
	size_t m_Height;

	T* m_Buffer;
	bool m_OwnsBuffer;
};