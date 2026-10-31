#pragma once

#include <glm/glm.hpp>
#include <vector>
#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Extra acceleration applied to cloth. Speaks `x.rigkit.sim.wind`.
 * @details Multiple winds sum. Units per second squared.
 */
struct CSimWind {
	glm::vec3 direction{1.f, 0.f, 0.f};
	float strength = 2.f;

	std::vector<sProp> GetProperties() {
		return {{0, "Direction", EPT_VEC3, &direction}, {1, "Strength", EPT_FLOAT, &strength}};
	}
};

} // namespace ecs
} // namespace rigkit
