// Copyright (c) 2026 Jonathan Belson
// Licensed under the MIT License — use freely, keep this notice.
// SPDX-License-Identifier: MIT
// Full terms: see LICENSE in the project root.

export module core.stopwatch;

import std;

namespace core::stopwatch
{

	export class Stopwatch
	{
		using clock = std::chrono::steady_clock;

		clock::time_point mStart{};
		clock::duration mElapsed{};

		bool mRunning{ false };

		public:
			void Start(void)
			{
				mStart = clock::now();
				mRunning = true;
			}

			void Stop(void)
			{
				if (mRunning)
				{
					mElapsed += clock::now() - mStart;
					mRunning = false;
				}
			}

			void Reset(void)
			{
				mElapsed = clock::duration::zero();
				mRunning = false;
			}

			clock::duration Elapsed(void) const
			{
				if (mRunning)
				{
					return mElapsed + (clock::now() - mStart);
				}
				return mElapsed;
			}

			//auto ElapsedMilliseconds(void) const -> std::chrono::milliseconds
			//{
			//	return std::chrono::duration_cast<std::chrono::milliseconds>(Elapsed());
			//}

			auto ElapsedMilliseconds(void) const //-> std::chrono::duration<double, std::milli>
			{
				return std::chrono::duration<double, std::milli>(Elapsed());
			}

	};
};
