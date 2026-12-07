#pragma once

#include <cstdint>
#include <cstdlib>
#include "glm/glm.hpp"

namespace HBE {
	class Random {
	public:

		static float floatRange(float min, float max) {
			return min + static_cast <float> (rand()) / (static_cast <float> (RAND_MAX / (max - min)));
		}

		static glm::vec3 vec3Range(glm::vec3 min, glm::vec3 max) {
			return glm::vec3(floatRange(min.x, max.x), floatRange(min.y, max.y), floatRange(min.z, max.z));
		}

		static int intRange(int min, int max) {
			return min + (rand() % (max - min));
		}

		static uint32_t uintRange(uint32_t min, uint32_t max) {
			return min + (rand() % (max - min));
		}
	};
}
