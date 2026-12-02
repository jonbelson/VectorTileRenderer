// Copyright (c) 2026 Jonathan Belson
// Licensed under the MIT License — use freely, keep this notice.
// SPDX-License-Identifier: MIT
// Full terms: see LICENSE in the project root.

export module io.reader;

import std;

namespace io::reader
{
	export using Data = std::vector<std::byte>;

	export enum struct Status
	{
		Unknown, FileNotFound, FileReadError, HttpError, InvalidUri, UnknownScheme
	};

	export class Reader
	{

	public:
		virtual Data Read(std::uint64_t offset, std::size_t length)	= 0;

	};
}
