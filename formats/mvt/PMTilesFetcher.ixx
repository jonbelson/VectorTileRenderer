// Copyright (c) 2026 Jonathan Belson
// Licensed under the MIT License — use freely, keep this notice.
// SPDX-License-Identifier: MIT
// Full terms: see LICENSE in the project root.

export module formats.mvt.pmtilesfetcher;

import std;

import formats.mvt.tile;
import formats.mvt.tilefetcher;
import io.file;

import io.reader;

export import :internal;

namespace mvt::tilefetcher
{
	export class PmTilesFetcher;
	using PmTilesFetcherPtr = std::unique_ptr<PmTilesFetcher>;

	export struct PmTiles;

	export class PmTilesFetcher : public ITileFetcher
	{
		std::string mFilePath;

		std::unique_ptr<io::reader::Reader> mFileReader;
		std::unique_ptr<PmTiles> mPmTiles;

		PmTilesFetcher(std::unique_ptr<io::reader::Reader> reader);

		bool Parse(std::string_view filePath);

	public:
		virtual ~PmTilesFetcher();

		enum Error
		{
			//FileNotFound, CouldNotOpenFile, IncorrectFormat
			Unknown, FileNotFound, CouldNotOpenFile, FileReadError, HttpError, InvalidUri, UnknownScheme
		};

		virtual std::size_t GetHash(void) const override;

		virtual std::vector<std::byte> FetchTile(const mvt::tile::TileSpec& tileSpec) override;
		virtual std::vector<std::byte> FetchTile(int zoom, int x, int y) override;
		virtual std::vector<TileData> FetchTiles(const std::vector<mvt::tile::TileSpec>& tileSpecs) override;

		static std::expected<PmTilesFetcherPtr, Error> CreateFile(std::string_view filePath);
		static std::expected<PmTilesFetcherPtr, Error> CreateHttp(std::string_view url);
	};

};
