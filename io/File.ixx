// Copyright (c) 2026 Jonathan Belson
// Licensed under the MIT License — use freely, keep this notice.
// SPDX-License-Identifier: MIT
// Full terms: see LICENSE in the project root.

module;

#include <cassert>

export module io.file;

import std;

import io.reader;

namespace io::file
{
	export using Data = std::vector<std::byte>;

	export enum struct Status
	{
		Unknown, FileNotFound, FileReadError
	};

	export class FileReader;
	using FileReaderPtr = std::unique_ptr<FileReader>;

	export template<std::floating_point T, std::endian SourceEndian>
		bool Read(std::span<const std::byte> bytes, T& val)
	{
		if (bytes.size() != sizeof(T)) return false;

		using TempType = std::conditional<sizeof(T) == 4, std::uint32_t, std::uint64_t>::type;

		TempType temp{};

		std::memcpy(&temp, bytes.data(), sizeof(T));

		if constexpr (std::endian::native != SourceEndian)
		{
			temp = std::byteswap(temp);
		}

		val = std::bit_cast<T, TempType>(temp);

		return true;
	}

	export template<std::integral T, std::endian SourceEndian>
		bool Read(std::span<const std::byte> bytes, T& val)
	{
		if (bytes.size() != sizeof(T)) return false;

		std::memcpy(&val, bytes.data(), sizeof(T));

		if constexpr (std::endian::native != SourceEndian)
		{
			val = std::byteswap(val);
		}

		return true;
	}

	export template<typename T>
		bool ReadLE(std::span<const std::byte> bytes, T& val)
	{
		return Read<T, std::endian::little>(bytes, val);
	}

	export template<typename T>
		bool ReadBE(std::span<const std::byte> bytes, T& val)
	{
		return Read<T, std::endian::big>(bytes, val);
	}

	export bool Read(std::span<const std::byte> bytes, std::string& s)
	{
		s.resize(bytes.size());

		std::memcpy(s.data(), bytes.data(), bytes.size());

		return true;
	}

	//export bool ReadVarInt(std::span<const std::byte> bytes, std::uint64_t& val)
	//{
	//	if (bytes.size() != sizeof(T)) return false;

	//	std::memcpy(&val, bytes.data(), sizeof(T));

	//	return true;
	//}



	export class FileReader : public io::reader::Reader
	{
		std::ifstream mFile;

		std::size_t mFileSize{};

		FileReader()
		{
		}

		bool Open(std::string_view sv)
		{
			mFile.open(std::string(sv).c_str(), std::ios::binary);

			if (!mFile.is_open()) return false;

			mFile.seekg(0, std::ios::end);

			auto fileSize = mFile.tellg();
			mFileSize = static_cast<std::size_t>(fileSize);

			mFile.seekg(0, std::ios::beg);

			return true;
		}

	public:

		virtual Data Read(std::size_t start, std::size_t size) override
		{
			assert(mFile.is_open());

			if (!mFile) return {};
			if (start > mFileSize) return {};

			mFile.seekg(static_cast<std::streampos>(start));

			std::size_t bytesToRead = size;
			if (start + bytesToRead > mFileSize)
			{
				bytesToRead = mFileSize - start;
			}

			Data data(bytesToRead);

			mFile.read(reinterpret_cast<char*>(&data[0]), static_cast<std::streamsize>(bytesToRead));

			data.resize(mFile.gcount());

			return data;
		}

		static std::expected<FileReaderPtr, Status> Create(std::string_view sv)
		{
			std::error_code ec {};
			bool exists = std::filesystem::is_regular_file(sv, ec);

			if (!exists) return std::unexpected(Status::FileNotFound);

			FileReaderPtr fileReader = std::unique_ptr<FileReader>(new FileReader());

			if (fileReader->Open(sv))
			{
				return fileReader;
			}

			return std::unexpected(Status::FileReadError);
		}

	};


	// Parse values from structured data.
	export class DataParser
	{
		std::span<const std::byte> mSpan;

		std::int64_t mOffset{};

		//bool WouldOverflow(std::size_t size)
		//{
		//	return mOffset + size > mSpan.size();
		//}

		template<typename T>
		auto WouldOverflow(const T& val) -> bool
		{
			return mOffset + sizeof(T) > mSpan.size();
		}


	public:
		DataParser(const Data& data)
		{
			mSpan = std::span<const std::byte>(data);
		}

		DataParser(std::span<const std::byte> span)
		{
			mSpan = span;
		}

		void Rewind(void)
		{
			mOffset = 0;
		}

		template<std::integral T>
		auto ReadLE(T& val) -> bool
		{
			if (WouldOverflow(val)) return false;

			if (io::file::ReadLE(mSpan.subspan(mOffset, sizeof(T)), val))
			{
				mOffset += sizeof(T);
				return true;
			}

			return false;
		}

		template<std::integral T>
		auto ReadBE(T& val) -> bool
		{
			if (WouldOverflow(val)) return false;

			if (io::file::ReadBE(mSpan.subspan(mOffset, sizeof(T)), val))
			{
				mOffset += sizeof(T);
				return true;
			}

			return false;
		}

		bool Read(std::string& s, std::size_t length)
		{
			if (mOffset + length > mSpan.size()) return false;

			if (io::file::Read(mSpan.subspan(mOffset, length), s))
			{
				mOffset += s.length();
				return true;
			}

			return false;
		}

		bool ReadVarIntLE(std::uint64_t& val)
		{
			std::uint8_t byte{};
			std::uint64_t result{};

			int count{};
			int shift{};
			do
			{
				if (!ReadLE(byte)) return false;

				result |= static_cast<std::uint64_t>(byte&0x7f)<<shift;
				shift += 7;

			} while (byte&0x80 && ++count<10);

			val = result;

			return true;
		}

		//bool ReadVarIntBE(std:uint64_t& val)
		//{
		//	if (ReadVarIntLE(val))
		//	{
		//		if constexpr (std::endian::native != std::endian::)
		//		{
		//			val = std::byteswap(val);
		//		}
		//	}
		//}

	};

}
