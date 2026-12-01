// Copyright (c) 2026 Jonathan Belson
// Licensed under the MIT License — use freely, keep this notice.
// SPDX-License-Identifier: MIT
// Full terms: see LICENSE in the project root.


module formats.mvt.tilefetcher;

import std;
import core.logger;

import formats.mvt.httptilefetcher;
import formats.mvt.mbtilesfetcher;
import formats.mvt.pmtilesfetcher;

namespace mvt::tilefetcher
{
	std::expected<std::unique_ptr<ITileFetcher>, Status> CreateTileFetcher(std::string_view uri)
	{
		enum struct Scheme { Unknown, File, Http };
		enum struct Format { Unknown, Mvt, MbTiles, PmTiles, TilePbf };

		Scheme scheme{ Scheme::Unknown };
		Format format{ Format::Unknown };

		std::string_view sv = uri;

		if (uri.starts_with("http://") || uri.starts_with("https://"))
		{
			sv = sv.substr(0, sv.find('?'));

			scheme = Scheme::Http;
		}
		else if (uri.starts_with("file://"))
		{
			sv = sv.substr(7, sv.length() - 7);

			scheme = Scheme::File;
		}
		else
		{
			std::error_code ec {};
			if (std::filesystem::is_regular_file(sv, ec))
			{
				scheme = Scheme::File;
			}
		}


		if (sv.ends_with(".mbtiles"))
		{
			format = Format::MbTiles;
		}
		else if (sv.ends_with(".pmtiles"))
		{
			format = Format::PmTiles;
		}
		else if (sv.ends_with(".tilepbf"))
		{
			format = Format::TilePbf;
		}
		else
		{
			format = Format::Mvt;
		}

		switch (scheme)
		{
			case Scheme::Http:
				{
					if (format == Format::Mvt)
					{
						auto result = HttpTileFetcher::Create(uri);
						if (result) return { std::unique_ptr<ITileFetcher>(std::move(result.value())) };
					}
					else if (format == Format::MbTiles)
					{
						//auto result = MbTilesFetcher::Create(uri);
						//if (result) return { std::unique_ptr<ITileFetcher>(std::move(result.value())) };
						return std::unexpected(Status::UnsupportedSourceUri);
					}
					else if (format == Format::PmTiles)
					{
						auto result = PmTilesFetcher::CreateHttp(uri);
						if (result) return { std::unique_ptr<ITileFetcher>(std::move(result.value())) };
					}
					else if (format == Format::TilePbf)
					{
						auto result = TestTileFetcher::Create(uri);
						if (result) return { std::unique_ptr<ITileFetcher>(std::move(result.value())) };
					}
					break;
				}

			case Scheme::File:
				{
					if (format == Format::MbTiles)
					{
						auto result = MbTilesFetcher::Create(uri);
						if (result) return { std::unique_ptr<ITileFetcher>(std::move(result.value())) };
					}
					else if (format == Format::PmTiles)
					{
						auto result = PmTilesFetcher::CreateFile(uri);
						if (result) return { std::unique_ptr<ITileFetcher>(std::move(result.value())) };
					}
					else if (format == Format::TilePbf)
					{
						auto result = TestTileFetcher::Create(uri);
						if (result) return { std::unique_ptr<ITileFetcher>(std::move(result.value())) };
					}
					break;
				}

		}

		return { std::unexpected(Status::UnknownSourceUri) };
	}

}
