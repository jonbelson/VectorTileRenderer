export module formats.mvt.cache;

import std;

import core.bitmap;

namespace mvt::cache
{
	constexpr std::size_t DefaultMaxSize{ 30 };

	export template<typename Key, typename Value, typename Storage = std::shared_ptr<Value>, std::size_t MaxSize = DefaultMaxSize>
			requires std::copyable<Storage>
		class CacheT
	{
		constexpr static std::size_t MaxCacheSize = MaxSize;//30;

		std::vector< Key > mCache;

		std::unordered_map<Key, Storage > mCacheMap;

	public:
		CacheT() {}

		bool HasItem(const Key& key) const
		{
			return mCacheMap.find(key) != mCacheMap.end();
		}

		Storage GetItem(const Key& key)
		{
			Storage item {};

			auto it = mCacheMap.find(key);
			if (it != mCacheMap.end())
			{
				item = it->second;

				auto it = std::find(begin(mCache), end(mCache), key);
				if (it != end(mCache))
				{
					mCache.erase(it);
					mCache.push_back(key);
				}
			}

			return item;
		}

		void AddItem(const Key& key, Storage item)
		{
			mCache.emplace_back(key);
			mCacheMap[key] = std::move(item);

			if (mCache.size() > MaxCacheSize)
			{
				const auto& oldestKey = mCache.front();
				mCacheMap.erase(oldestKey);
				mCache.erase(mCache.begin());
			}
		}

		bool RemoveItem(const Key& key)
		{
			auto it = mCacheMap.find(key);
			if (it != mCacheMap.end())
			{
				Storage item = it->second;

				auto it2 = std::find(begin(mCache), end(mCache), key);
				if (it2 != end(mCache))
				{
					mCacheMap.erase(it);
					mCache.erase(it2);
				}
				return true;
			}
			return false;
		}
	};


	export template<typename Key, typename Value, typename std::shared_ptr<Value>> class Cache {};

	/*
	export template<typename Key, typename Value>
	class Cache
	{
		constexpr static std::size_t MaxCacheSize = 30;

		std::vector< Key > mCache;

		std::unordered_map<Key, std::shared_ptr<Value> > mCacheMap;

	public:
		Cache() {}

		bool HasItem(const Key& key) const
		{
			return mCacheMap.find(key) != mCacheMap.end();
		}

		std::shared_ptr<Value> GetItem(const Key& key)
		{
			std::shared_ptr<Value> item {};

			auto it = mCacheMap.find(key);
			if (it != mCacheMap.end())
			{
				item = it->second;

				auto it = std::find(begin(mCache), end(mCache), key);
				if (it != end(mCache))
				{
					mCache.erase(it);
					mCache.push_back(key);
				}
			}

			return item;
		}

		void AddItem(const Key& key, std::shared_ptr<Value> item)
		{
			mCache.emplace_back(key);
			mCacheMap[key] = std::move(item);

			if (mCache.size() > MaxCacheSize)
			{
				const auto& oldestKey = mCache.front();
				mCacheMap.erase(oldestKey);
				mCache.erase(mCache.begin());
			}
		}
	};
	*/


};
