#pragma once

#include <glm/glm.hpp>
#include <vector>
#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Static plane collider. Speaks `x.rigkit.sim.plane`.
 * @details `normal · x = offset`. Friction and restitution are engine numbers
 * and do not travel as `rig.sim.*`.
 */
struct CSimPlane {
	glm::vec3 normal{0.f, 1.f, 0.f};
	float offset = 0.f;
	float friction = 0.4f;
	float restitution = 0.1f;

	std::vector<sProp> GetProperties() {
		return {{0, "Normal", EPT_VEC3, &normal},
				{1, "Offset", EPT_FLOAT, &offset},
				{2, "Friction", EPT_FLOAT, &friction},
				{3, "Restitution", EPT_FLOAT, &restitution}};
	}
};

} // namespace ecs
} // namespace rigkit
