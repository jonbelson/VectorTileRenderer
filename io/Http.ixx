// Copyright (c) 2026 Jonathan Belson
// Licensed under the MIT License — use freely, keep this notice.
// SPDX-License-Identifier: MIT
// Full terms: see LICENSE in the project root.

module;

#include "curl/curl.h"

export module io.http;

import std;

import core.logger;
import io.file;
import io.reader;
import io.resource;

namespace io::http
{
	export using Data = std::vector<std::byte>;

	export class HttpReader;
	using HttpReaderPtr = std::unique_ptr<HttpReader>;

	export class HttpReader : public io::reader::Reader
	{
		std::string mUrl;

		CURL* mCurlHandle{};

		struct Request
		{
			std::size_t mNumBytes{};
			Data mChunk;
		};

		HttpReader()
		{
		}

		static size_t CurlCallback(void* contents, size_t size, size_t nmemb, void* userData)
		{
			Request* request = reinterpret_cast<Request*>(userData);

			size_t blockSize = size*nmemb;

			if (request->mNumBytes > 0 && blockSize + request->mChunk.size() > request->mNumBytes)
			{
				core::logger::Debug("HTTP server appears not to support ranges\n");
				return 0; // Stop the transfer if requested range appears to be exceeded - server may not support ranges.
			}

			//if (blockSize > memoryStruct->data.size())
			{
				size_t currSize = request->mChunk.size();
				request->mChunk.resize(currSize + blockSize /*+ 1*/);
				std::memcpy(request->mChunk.data() + currSize, contents, blockSize);

				//request->mChunk.back() = (std::byte)0;
			}

			return blockSize;
		}

		bool Open(std::string_view url)
		{
			mUrl = std::string(url);

			curl_global_init(CURL_GLOBAL_ALL);

			mCurlHandle = curl_easy_init();

			if (!mCurlHandle)
			{
				curl_global_cleanup();
				return false;
				//return std::unexpected(io::resource::Status::HttpError);
			}


			curl_easy_setopt(mCurlHandle, CURLOPT_URL, std::string(url).c_str());
			curl_easy_setopt(mCurlHandle, CURLOPT_WRITEFUNCTION, CurlCallback);
			curl_easy_setopt(mCurlHandle, CURLOPT_USERAGENT, "libcurl-agent/1.0");
			//curl_easy_setopt(mCurlHandle, CURLOPT_RANGE, rangeHeader.c_str());

			return true;
		}

	public:
		virtual ~HttpReader()
		{
			if (mCurlHandle)
			{
				curl_easy_cleanup(mCurlHandle);
				curl_global_cleanup();
			}
		}

		virtual Data Read(std::uint64_t offset, std::size_t length) override
		{
			const std::string rangeHeader = std::format("{}-{}", offset, offset + length - 1);

			curl_easy_setopt(mCurlHandle, CURLOPT_RANGE, rangeHeader.c_str());

			Request request{ .mNumBytes = length };
			curl_easy_setopt(mCurlHandle, CURLOPT_WRITEDATA, (void*) &request);

			CURLcode result = curl_easy_perform(mCurlHandle);

			if (result != CURLE_OK)
			{
				curl_easy_cleanup(mCurlHandle);
				curl_global_cleanup();

				//return std::unexpected(Status::HttpError);

				return {};
			}

			long status{};
			curl_easy_getinfo(mCurlHandle, CURLINFO_RESPONSE_CODE, &status);

			return request.mChunk;
		}

		static std::expected<HttpReaderPtr, io::resource::Status> Create(std::string_view url)
		{
			if (!url.starts_with("http://") && !url.starts_with("https://"))
			{
				return std::unexpected(io::resource::Status::InvalidUri);
			}

			HttpReaderPtr httpReader = std::unique_ptr<HttpReader>(new HttpReader());
			if (httpReader->Open(url))
			{
				return httpReader;
			}

			return std::unexpected(io::resource::Status::InvalidUri);
		}

	};


};
