#pragma once

#include <memory>
#include "StableVector.h"
#include "HandleProvider.h"

namespace HBE {
	template<typename T, size_t PAGE_SIZE>
	class StableHandleContainer {
		StableVector<T, PAGE_SIZE> m_stable_data;
		HandleProvider handle_provider;

	public:
		StableHandleContainer() = default;

		~StableHandleContainer() = default;

		Handle create() {
			Handle handle = handle_provider.create();
			m_stable_data.resize(handle_provider.size());
			return handle;
		}

		T &get(const Handle &handle) {
			return m_stable_data[HandleProvider::index(handle)];
		}

		void clear(){
			m_stable_data.clear();
			handle_provider.clear();
		}

		void release(const Handle &handle) {
			if (!handle_provider.valid(handle)) return;
			T *slot = &get(handle);
			std::destroy_at(slot);
			std::construct_at(slot);
			handle_provider.release(handle);
		}

		T &operator[](Handle handle) {
			return get(handle);
		}

		bool valid(const Handle &handle) {
			return handle_provider.valid(handle);
		}

		// function(Handle, T&) on each live entry; it may release entries (they stay in place)
		template<typename Function>
		void forEach(Function function) {
			for (uint32_t index = 0; index < handle_provider.size(); ++index) {
				const Handle handle = handle_provider.liveHandle(index);
				if (handle != HBE_NULL_HANDLE) function(handle, m_stable_data[index]);
			}
		}
	};
}
