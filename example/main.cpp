#include <FlattenedArray2D.h>

#define STB_IMAGE_IMPLEMENTATION
#include "vendor/stb_image.h"

#include <iostream>
#include <filesystem>
#include <cstdint>

int main()
{
	int x, y, channels;
	std::filesystem::path imagePath{ std::filesystem::current_path() / "res/CPP.png" };

	stbi_set_flip_vertically_on_load(false);
	uint32_t* imageData = (uint32_t*)stbi_load(imagePath.string().c_str(), &x, &y, &channels, 4);

	FlattenedArray2D<uint32_t> intArr{ (size_t)x, (size_t)y, imageData };
	for (size_t y = 0; y < intArr.GetHeight(); y++)
	{
		for (size_t x = 0; x < intArr.GetWidth(); x++)
		{
			std::cout << intArr.Get(x, y) << " ";
		}
		std::cout << "\n";
	}
	std::cout << std::endl;

	stbi_image_free(imageData);
}