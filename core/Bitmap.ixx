// Copyright (c) 2026 Jonathan Belson
// Licensed under the MIT License — use freely, keep this notice.
// SPDX-License-Identifier: MIT
// Full terms: see LICENSE in the project root.

export module core.bitmap;

import std;

import core.geometry;
import io.resource;


namespace core::bitmap
{
//	export using BitmapData = std::vector<std::byte>;
	export using BitmapData = std::vector<std::uint32_t>;

	// Assume all use 32bits per pixel.
	export enum struct Format
	{
		Unknown,
		RGBA
	};

	export enum struct Status
	{
		Unknown,
		UnsupportedFormat,
		InvalidData
	};

	export const int BytesPerPixel = 4;

	export constexpr std::uint32_t MakeRGBA(std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a)
	{
//		return (std::uint32_t(r) << 24) | (std::uint32_t(g) << 16) | (std::uint32_t(b) << 8) | std::uint32_t(a);
		return (std::uint32_t(a) << 24) | (std::uint32_t(b) << 16) | (std::uint32_t(g) << 8) | std::uint32_t(r);
	}

	// Simple wrapper class for 32-bit bitmap data.
	export class Bitmap
	{
		int mWidth{};
		int mHeight{};

		BitmapData mData;

		Format mFormat{ Format::Unknown };

		void UpdateBitmapFormat(Format format)
		{
			switch (format)
			{
				case Format::RGBA:
					mData.resize(mWidth*mHeight*4);
					break;
				default:
					break;
			}
		}

	public:
		Bitmap() = default;
		Bitmap(int width, int height, Format format) : mWidth(width), mHeight(height), mFormat(format)
		{
			mData.resize(width*height);
		}
		Bitmap(int width, int height, Format format, std::span<const std::uint32_t> bitmapData) : mWidth(width), mHeight(height), mFormat(format)
		{
			if (bitmapData.size() == width*height)
			{
				mWidth = width;
				mHeight = height;
				mFormat = format;
			
				mData.resize(width*height);

				std::memcpy(mData.data(), bitmapData.data(), bitmapData.size()*BytesPerPixel);
			}

		}

		void Fill(std::uint32_t rgba)
		{
			auto it = mData.data();
			for (std::size_t i = 0; i < mWidth * mHeight; i++)
			{
				*it++ = rgba;
			}
		}

		int GetWidth(void) const { return mWidth; }
		int GetHeight(void) const { return mHeight; }
		Format GetFormat(void) const { return mFormat; }

		const std::vector<std::uint32_t>& GetBitmapData(void) const { return mData; }
		std::vector<std::uint32_t>& GetBitmapData(void) { return mData; }

		//static Bitmap Create()
		//{
		//}

		bool ConvertToFormat(Format format)
		{
			if (format == mFormat) return true;

			switch (format)
			{
				case Format::RGBA:
					break;

				default:
					break;
			};

			return false;
		}

	};

	export std::expected<Bitmap, Status> LoadBitmapFromResource(const io::resource::Data& data);


	export using AlphaData = std::vector<std::uint8_t>;

	export class AlphaMask
	{
		int mWidth{};
		int mHeight{};

		AlphaData mData;

	public:
		AlphaMask() = default;
		AlphaMask(int width, int height) : mWidth(width), mHeight(height)
		{
			mData.resize(width*height);
		}
		AlphaMask(int width, int height, std::span<const std::uint8_t> maskData)
		{
			if (maskData.size() == width*height)
			{
				mWidth = width;
				mHeight = height;

				mData.resize(width*height);

				std::memcpy(mData.data(), maskData.data(), maskData.size());
			}
		}

		void Fill(std::uint8_t alpha)
		{
			std::memset(mData.data(), alpha, mData.size());
		}

		int GetWidth(void) const { return mWidth; }
		int GetHeight(void) const { return mHeight; }
		core::geometry::Rect GetRect(void) const { return geometry::Rect(0.0f, 0.0f, static_cast<float>(mWidth), static_cast<float>(mHeight)); }

		void Resize(int width, int height)
		{
			if (width != mWidth || height != mHeight)
			{
				AlphaData newData(width*height);

				for (int y = 0; y<height; y++)
				{
					std::memcpy(&newData[y*width], &mData[y*mWidth], std::min(mWidth, width));

				}

				mWidth = width;
				mHeight = height;

				mData = newData;
			}
		}

		//const std::vector<const std::uint8_t>& GetBitmapData(void) const { return mData; }
		//std::vector<std::uint8_t>& GetBitmapData(void) { return mData; }

		std::span<const std::uint8_t> GetAlphaMaskData(void) const { return mData; }
		std::span<std::uint8_t> GetAlphaMaskData(void) { return mData; }

	};

};
